#include "GameBridge.h"
#include <QDir>
#include <Qt>
#include <cmath>
#include "WorldMap.h"

namespace
{
    const char* const backgrounds[] =
    {
        "outskirts",
        "cathedral",
        "forest",
        "citadel"
    };

    const char* const sprites[] =
    {
        "wanderer",
        "soldier",
        "hound",
        "priest",
        "faceless_monk",
        "drowned_knight",
        "weeping_maiden",
        "altar_fanatic",
        "blood_hunter",
        "root_eater",
        "scarlet_spider",
        "forest_apostate",
        "fallen_king"
    };
}

GameBridge::GameBridge(QObject* parent)
    : QObject(parent)
{
    settings.Load("data/settings.txt");

    float x = 100;

    session = battle.LoadProgress(
        "data/savegame.txt", x
    );

    if (session)
    {
        Reset(x);
        ending = battle.IsFinished();
    }

    music.setAudioOutput(&output);
    effect.setAudioOutput(&effectOutput);

    music.setLoops(QMediaPlayer::Infinite);

    timer.setTimerType(Qt::PreciseTimer);

    connect(
        &timer,
        &QTimer::timeout,
        this,
        &GameBridge::Tick
    );

    clock.start();
    timer.start(8);

    Music();
}

GameBridge::~GameBridge()
{
    Save();
}

QUrl GameBridge::Assets() const
{
    return QUrl::fromLocalFile(
        QDir::currentPath() + "/assets/"
    );
}

void GameBridge::ClearKeys()
{
    left = false;
    right = false;
    jump = false;
}

void GameBridge::Reset(float x)
{
    movement = PlayerMovement(x, 500, 40, 60);

    movement.SetLevel(
        battle.GetLevelNumber()
    );

    camera = GameCamera(
        WorldMap::Width(battle.GetLevelNumber()),
        1000
    );

    camera.Follow(x, 40);

    ClearKeys();

    facing = true;
    inventory = false;
    selection = 0;
    accumulator = 0;
    hitStop = 0;
}

void GameBridge::Save()
{
    if (session &&
        battle.GetPlayer() &&
        battle.GetPlayer()->IsAlive())
    {
        notice = battle.SaveProgress(
            "data/savegame.txt",
            movement.GetX()
        ) ? "Progress saved" : "Save failed";
    }

    emit changed();
}

void GameBridge::NewGame()
{
    battle.SetDifficulty(
        settings.GetDifficulty()
    );

    session = battle.Load(
        "data/mystheaven.txt"
    );

    if (session)
    {
        Reset();

        ending = false;
        page = -1;
        scene = 1;

        Save();
    }
    else
    {
        notice = "Cannot load game data";
    }

    emit changed();
}

void GameBridge::Continue()
{
    if (!session)
        return;

    page = -1;

    if (battle.IsFinished())
        scene = 5;

    ClearKeys();

    emit changed();
}

void GameBridge::Menu(int p)
{
    if (p == 0)
        Save();

    page = p;
    inventory = false;

    ClearKeys();

    emit changed();
}

void GameBridge::Cycle(int row, int direction)
{
    settings.Cycle(row, direction);

    settings.Save(
        "data/settings.txt"
    );

    emit changed();
}

void GameBridge::Dismiss()
{
    if (scene == 5)
    {
        page = 0;
        ending = true;
    }

    scene = 0;

    ClearKeys();

    emit changed();
}

void GameBridge::Scroll(int d)
{
    int n = battle.GetInventory().GetCount();

    if (inventory && n > 0)
    {
        selection = (selection + d + n) % n;
    }

    emit changed();
}

void GameBridge::Attack()
{
    if (page < 0 &&
        !scene &&
        !inventory &&
        session &&
        battle.GetPlayer() &&
        battle.GetPlayer()->IsAlive())
    {
        bool was = battle.IsAttacking();

        battle.Attack(movement, facing);

        if (!was && battle.IsAttacking())
            Play("swing");
    }
}

void GameBridge::Key(int key, bool down, bool repeat)
{
    // English, Russian and Ukrainian layouts
    switch (key)
    {
    case 0x0424:
    case 0x0444:
        key = Qt::Key_A;
        break;

    case 0x0412:
    case 0x0432:
        key = Qt::Key_D;
        break;

    case 0x041A:
    case 0x043A:
        key = Qt::Key_R;
        break;

    case 0x041E:
    case 0x043E:
        key = Qt::Key_J;
        break;

    case 0x0419:
    case 0x0439:
        key = Qt::Key_Q;
        break;

    case 0x0423:
    case 0x0443:
        key = Qt::Key_E;
        break;

    case 0x0420:
    case 0x0440:
        key = Qt::Key_H;
        break;

    case 0x0428:
    case 0x0448:
        key = Qt::Key_I;
        break;

    case 0x0410:
    case 0x0430:
        key = Qt::Key_F;
        break;
    }

    // Key release
    if (!down)
    {
        if (repeat)
            return;

        if (key == Qt::Key_A)
            left = false;

        if (key == Qt::Key_D)
            right = false;

        if (key == Qt::Key_Space)
            jump = false;

        emit changed();
        return;
    }

    // Story scenes
    if (scene)
    {
        if (!repeat &&
            (key == Qt::Key_Return ||
                key == Qt::Key_Enter ||
                key == Qt::Key_Escape))
        {
            Dismiss();
        }

        return;
    }

    // Main menu and pause menu
    if (page >= 0)
    {
        if (!repeat &&
            key == Qt::Key_Escape &&
            page == 2)
        {
            Menu(-1);
        }

        return;
    }

    if (!session || !battle.GetPlayer())
        return;

    // Respawn after death
    if (!battle.GetPlayer()->IsAlive())
    {
        ClearKeys();

        if (key == Qt::Key_R && !repeat)
        {
            if (battle.Respawn())
            {
                Reset(
                    battle.GetCheckpointX() - 20
                );

                Save();
            }
            else
            {
                NewGame();
            }

            emit changed();
        }

        return;
    }

    // Pause or close inventory
    if (key == Qt::Key_Escape && !repeat)
    {
        if (inventory)
        {
            inventory = false;
        }
        else
        {
            Menu(2);
        }

        ClearKeys();

        emit changed();
        return;
    }

    // Open or close inventory
    if (key == Qt::Key_I && !repeat)
    {
        inventory = !inventory;
        selection = 0;

        ClearKeys();

        emit changed();
        return;
    }

    // Inventory controls
    if (inventory)
    {
        if (key == Qt::Key_Up)
            Scroll(-1);

        if (key == Qt::Key_Down)
            Scroll(1);

        if ((key == Qt::Key_Return ||
            key == Qt::Key_Enter) &&
            !repeat)
        {
            if (battle.GetInventory().GetCount() > 0)
            {
                battle.UseItem(selection);
            }

            int n = battle.GetInventory().GetCount();

            if (selection >= n)
            {
                selection = n > 0 ? n - 1 : 0;
            }
        }

        emit changed();
        return;
    }

    // Continuous movement
    if (key == Qt::Key_A)
    {
        left = true;
        facing = false;

        emit changed();
        return;
    }

    if (key == Qt::Key_D)
    {
        right = true;
        facing = true;

        emit changed();
        return;
    }

    // Continuous jumping
    if (key == Qt::Key_Space)
    {
        jump = true;
        return;
    }

    // Other actions activate once per press
    if (repeat)
        return;

    switch (key)
    {
    case Qt::Key_J:
    {
        Attack();
        break;
    }

    case Qt::Key_Q:
    {
        battle.Spin(movement, facing);

        if (battle.IsSpinning())
            Play("spin");

        break;
    }

    case Qt::Key_E:
    {
        battle.Charge();
        break;
    }

    case Qt::Key_Shift:
    {
        if (movement.IsGrounded() &&
            battle.StartDodge(facing))
        {
            Play("dodge");
        }

        break;
    }

    case Qt::Key_H:
    {
        if (battle.UseElixir())
            Play("heal");

        break;
    }

    case Qt::Key_F:
    {
        if (battle.Interact(
            movement.GetX() + 20,
            movement.GetY() + 60))
        {
            Save();
        }
        else if (
            std::abs(
                movement.GetX() + 20 -
                Story::NoteX(
                    battle.GetLevelNumber()
                )
            ) < 75 &&
            movement.GetY() + 60 > 410)
        {
            scene = battle.GetLevelNumber() + 5;

            ClearKeys();
        }

        break;
    }

    case Qt::Key_Return:
    case Qt::Key_Enter:
    {
        if (battle.CanExit(movement.GetX()) &&
            battle.NextLevel())
        {
            Reset();

            scene = battle.GetLevelNumber();

            Save();
        }

        break;
    }
    }

    emit changed();
}

void GameBridge::Music()
{
    QString next =
        page == 0 || !session
        ? "menu"
        : scene == 5
        ? "ending"
        : battle.GetLevelNumber() == 4
        ? "boss"
        : QString::fromLatin1(
            *(backgrounds +
                battle.GetLevelNumber() - 1)
        );

    output.setVolume(
        settings.GetMusicVolume() / 100.0f
    );

    if (next != track)
    {
        track = next;

        music.setSource(
            QUrl::fromLocalFile(
                QDir::currentPath() +
                "/assets/audio/" +
                track +
                ".mp3"
            )
        );

        music.play();
    }
}

void GameBridge::Tick()
{
    double dt = clock.restart() / 1000.0;

    Music();

    if (page >= 0 ||
        scene ||
        inventory ||
        !session ||
        !battle.GetPlayer() ||
        !battle.GetPlayer()->IsAlive())
    {
        accumulator = 0;
        return;
    }

    if (battle.IsFinished())
    {
        if (!ending)
        {
            ending = true;
            scene = 5;

            Save();

            emit changed();
        }

        return;
    }

    if (hitStop > 0)
    {
        hitStop -= dt;
        return;
    }

    accumulator += dt;

    if (accumulator > 0.1)
        accumulator = 0.1;

    bool updated = false;

    while (accumulator >= 1.0 / 60)
    {
        constexpr float step = 1.0f / 60.0f;

        accumulator -= 1.0 / 60;

        updated = true;

        // Jump while holding Space
        if (jump && !battle.IsDodging())
        {
            movement.Jump();
        }

        // Character direction
        if (left != right)
        {
            facing = right;
        }

        // Dodge movement
        if (battle.IsDodging())
        {
            movement.Dash(
                (battle.IsDodgeRight() ? 1 : -1)
                * 520
                * step,
                camera.GetWorldWidth()
            );

            movement.Update(
                step,
                false,
                false,
                camera.GetWorldWidth()
            );
        }
        else
        {
            // Normal continuous movement
            movement.Update(
                step,
                left,
                right,
                camera.GetWorldWidth()
            );
        }

        // Falling into a pit
        if (movement.HasFallen())
        {
            battle.Fall();

            ClearKeys();

            break;
        }

        // Update camera
        camera.Follow(
            movement.GetX(),
            40
        );

        // Update combat
        battle.Update(step, movement);

        // Hit stop
        if (battle.ConsumeImpact())
        {
            Play("hurt");

            hitStop = 0.035;
            accumulator = 0;

            break;
        }

        if (!battle.GetPlayer()->IsAlive())
        {
            ClearKeys();
            break;
        }

        if (battle.IsFinished())
            break;
    }

    if (updated)
        emit changed();
}

QVariantMap GameBridge::State() const
{
    int l = session
        ? battle.GetLevelNumber()
        : 1;

    QVariantMap s
    {
        { "page", page },
        { "scene", scene },
        { "session", session },
        { "inventory", inventory },
        { "selected", selection },
        { "level", l },

        {
            "background",
            QString::fromLatin1(
                *(backgrounds + l - 1)
            )
        },

        { "camera", camera.GetX() },
        { "worldWidth", camera.GetWorldWidth() },
        { "moving", left != right },
        { "grounded", movement.IsGrounded() },
        { "effects", settings.ShowsEffects() },

        { "px", movement.GetX() + 20 },
        { "feet", movement.GetY() + 60 },

        { "right", facing },
        { "attackRight", battle.IsAttackRight() },
        { "dodgeRight", battle.IsDodgeRight() },

        { "difficulty", settings.GetDifficulty() },
        { "width", settings.GetWidth() },
        { "height", settings.GetHeight() },
        { "mode", settings.GetMode() },

        { "fpsCounter", settings.ShowsFps() },
        { "music", settings.GetMusicVolume() },
        { "effectsVolume", settings.GetEffectsVolume() },

        { "notice", notice },

        {
            "title",
            QString::fromUtf8(
                Story::Title(scene)
            )
        },

        {
            "body",
            QString::fromUtf8(
                Story::Text(scene)
            )
        }
    };

    QVariantList enemies;
    QVariantList objects;
    QVariantList gaps;
    QVariantList platforms;
    QVariantList items;
    QVariantList shots;

    if (session && battle.GetPlayer())
    {
        auto p = battle.GetPlayer();

        // Player statistics
        s.insert("hp", p->GetHealth());
        s.insert("maxHp", p->GetMaxHealth());

        s.insert("stamina", p->GetStamina());
        s.insert("maxStamina", p->GetMaxStamina());

        s.insert("exceed", p->GetExceed());
        s.insert("alive", p->IsAlive());

        s.insert("remaining", battle.GetAliveCount());

        s.insert("attacking", battle.IsAttacking());
        s.insert("spin", battle.IsSpinning());
        s.insert("dodging", battle.IsDodging());

        s.insert(
            "dodgeProgress",
            battle.GetDodgeProgress()
        );

        s.insert(
            "combo",
            battle.GetCombo()
        );

        s.insert(
            "attackProgress",
            battle.GetAttackProgress()
        );

        s.insert(
            "bossPhase",
            battle.GetBossPhase()
        );

        s.insert(
            "bossEffect",
            battle.GetBossEffectTime()
        );

        s.insert(
            "bossRadius",
            battle.GetBossRadius()
        );

        s.insert(
            "bossAttack",
            battle.GetBossAttack()
        );

        s.insert(
            "poison",
            battle.IsPoisoned()
        );

        // Enemies and projectiles
        for (int i = 0;
            i < battle.GetEnemyCount();
            ++i)
        {
            auto e = battle.GetEnemy(i);

            if (e->IsAlive() ||
                battle.GetEnemyDeathTime(i) > 0)
            {
                enemies.append(
                    QVariantMap
                    {
                        {
                            "x",
                            battle.GetEnemyX(i) + 20
                        },

                        {
                            "hp",
                            e->GetHealth()
                        },

                        {
                            "maxHp",
                            battle.GetEnemyMaxHealth(i)
                        },

                        {
                            "sprite",
                            QString::fromLatin1(
                                *(sprites +
                                  (l == 4
                                   ? 12
                                   : (l - 1) * 4 + i % 4))
                            )
                        },

                        {
                            "windup",
                            battle.GetEnemyWindup(i) > 0
                        },

                        {
                            "moving",
                            battle.IsEnemyMoving(i)
                        },

                        {
                            "strike",
                            battle.GetEnemyStrikeTime(i) > 0
                        },

                        {
                            "damage",
                            battle.GetLastDamage(i)
                        },

                        {
                            "death",
                            battle.GetEnemyDeathTime(i)
                        },

                        {
                            "hit",
                            battle.GetHitTime(i) > 0
                        },

                        {
                            "boss",
                            l == 4
                        }
                    }
                );
            }

            if (battle.HasProjectile(i))
            {
                shots.append(
                    QVariantMap
                    {
                        {
                            "x",
                            battle.GetProjectileX(i)
                        },

                        {
                            "y",
                            battle.GetProjectileY(i)
                        }
                    }
                );
            }
        }

        // Boss shadows and checkpoints
        for (int i = 0; i < 2; ++i)
        {
            if (l == 4 &&
                battle.GetShadowHealth(i) > 0)
            {
                enemies.append(
                    QVariantMap
                    {
                        {
                            "x",
                            battle.GetShadowX(i)
                        },

                        {
                            "hp",
                            battle.GetShadowHealth(i)
                        },

                        { "maxHp", 30 },
                        { "sprite", "soldier" },
                        { "windup", false },
                        { "moving", false },
                        { "strike", false },
                        { "damage", 0 },
                        { "death", 0 },
                        { "hit", false },
                        { "boss", false }
                    }
                );
            }

            float x = WorldMap::CheckpointX(l, i);

            objects.append(
                QVariantMap
                {
                    { "x", x },

                    {
                        "sprite",
                        battle.HasCheckpoint() &&
                        battle.GetCheckpointX() == x
                        ? "checkpoint_active"
                        : "checkpoint"
                    },

                    { "hint", "F - Rest" }
                }
            );
        }

        // Loot and chests
        for (int i = 0;
            i < battle.GetLootCount();
            ++i)
        {
            int k = battle.GetLootKind(i);

            if (k >= 0)
            {
                objects.append(
                    QVariantMap
                    {
                        {
                            "x",
                            battle.GetLootX(i)
                        },

                        {
                            "sprite",
                            k == 2
                            ? "chest"
                            : k == 1
                              ? "potion"
                              : "loot"
                        },

                        { "hint", "F - Pick up" }
                    }
                );
            }
        }

        // Story note
        objects.append(
            QVariantMap
            {
                {
                    "x",
                    Story::NoteX(l)
                },

                { "sprite", "note" },
                { "hint", "F - Read" }
            }
        );

        // Level exit
        if (l != 4)
        {
            objects.append(
                QVariantMap
                {
                    {
                        "x",
                        WorldMap::Width(l) - 100
                    },

                    { "sprite", "" },

                    {
                        "hint",
                        battle.GetAliveCount()
                        ? "Exit locked"
                        : "Enter - Next"
                    }
                }
            );
        }

        // Gaps
        for (int i = 0;
            i < WorldMap::GapCount(l);
            ++i)
        {
            gaps.append(
                WorldMap::GapX(l, i)
            );
        }

        // Platforms
        for (int i = 0;
            i < WorldMap::PlatformCount(l);
            ++i)
        {
            platforms.append(
                QVariantMap
                {
                    {
                        "x",
                        WorldMap::PlatformX(l, i)
                    },

                    {
                        "y",
                        WorldMap::PlatformY(i)
                    }
                }
            );
        }

        // Inventory
        for (int i = 0;
            i < battle.GetInventory().GetCount();
            ++i)
        {
            char buf[1024]{};

            battle.GetInventory().Describe(
                i,
                buf,
                sizeof buf
            );

            items.append(
                QString::fromUtf8(buf)
            );
        }
    }

    s.insert("enemies", enemies);
    s.insert("objects", objects);
    s.insert("gaps", gaps);
    s.insert("platforms", platforms);
    s.insert("items", items);
    s.insert("shots", shots);

    return s;
}

void GameBridge::Play(const char* name)
{
    effectOutput.setVolume(
        settings.GetEffectsVolume() / 100.0f
    );

    effect.stop();

    effect.setSource(
        QUrl::fromLocalFile(
            QDir::currentPath() +
            "/assets/audio/" +
            QString::fromLatin1(name) +
            ".mp3"
        )
    );

    effect.play();
}