#include "GameBridge.h"
#include <QDir>
#include <Qt>
#include <cmath>
#include "WorldMap.h"
namespace {const char* const backgrounds[]={"outskirts","cathedral","forest","citadel"};const char* const sprites[]={"wanderer","soldier","hound","priest","faceless_monk","drowned_knight","weeping_maiden","altar_fanatic","blood_hunter","root_eater","scarlet_spider","forest_apostate","fallen_king"};}

namespace {
float FollowVertical(float current, float feet, bool grounded, float dt)
{
    float target = current;
    // Ordinary and double jumps from the floor do not scroll the camera.
    if (grounded && feet >= 499.0f) target = 0;
    else if (feet-current < 175.0f) target = feet-175.0f;
    else if (feet-current > 435.0f) target = feet-435.0f;
    if (target > 0) target = 0;
    if (target < -420.0f) target = -420.0f;
    float delta = (target-current)*0.13f;
    const float limit = (delta < 0 ? 480.0f : 720.0f)*dt;
    if (delta > limit) delta = limit;
    if (delta < -limit) delta = -limit;
    if (delta > -0.05f && delta < 0.05f) return target;
    return current+delta;
}
}
GameBridge::GameBridge(QObject* parent):QObject(parent){settings.Load("data/settings.txt");float x=100;session=battle.LoadProgress("data/savegame.txt",x);if(session){Reset(x);ending=battle.IsFinished();}music.setAudioOutput(&output);effect.setAudioOutput(&effectOutput);music.setLoops(QMediaPlayer::Infinite);timer.setTimerType(Qt::PreciseTimer);connect(&timer,&QTimer::timeout,this,&GameBridge::Tick);clock.start();timer.start(8);Music();}
GameBridge::~GameBridge(){Save();}
QUrl GameBridge::Assets()const{return QUrl::fromLocalFile(QDir::currentPath()+"/assets/");}
void GameBridge::ClearKeys(){left=right=jump=false;}
void GameBridge::Reset(float x){movement=PlayerMovement(x,500,40,60);movement.SetLevel(battle.GetLevelNumber());camera=GameCamera(WorldMap::Width(battle.GetLevelNumber()),1000);camera.Follow(x,40);cameraY=0;ClearKeys();facing=true;inventory=false;selection=0;accumulator=hitStop=0;}
void GameBridge::Save(){if(session&&battle.GetPlayer()&&battle.GetPlayer()->IsAlive())notice=battle.SaveProgress("data/savegame.txt",movement.GetX())?"Progress saved":"Save failed";emit changed();}
void GameBridge::NewGame(){battle.SetDifficulty(settings.GetDifficulty());session=battle.Load("data/mystheaven.txt");if(session){Reset();ending=false;page=-1;scene=1;Save();}else notice="Cannot load game data";emit changed();}
void GameBridge::Continue(){if(!session)return;page=-1;if(battle.IsFinished())scene=5;ClearKeys();emit changed();}
void GameBridge::Menu(int p){if(p==0)Save();page=p;inventory=false;ClearKeys();emit changed();}
void GameBridge::Cycle(int row,int direction){settings.Cycle(row,direction);settings.Save("data/settings.txt");emit changed();}
void GameBridge::Dismiss(){if(travelTarget){travelTime=travelSwitched?3.60:3.00;ClearKeys();emit changed();return;}if(scene==5){page=0;ending=true;}scene=0;ClearKeys();emit changed();}
void GameBridge::Scroll(int d){int n=battle.GetInventory().GetCount();if(inventory&&n>0)selection=(selection+d+n)%n;emit changed();}
void GameBridge::Attack(){if(!travelTarget&&page<0&&!scene&&!inventory&&session&&battle.GetPlayer()&&battle.GetPlayer()->IsAlive()){bool was=battle.IsAttacking();battle.Attack(movement,facing);if(!was&&battle.IsAttacking())Play("swing");}}
void GameBridge::Key(int key,bool down,bool repeat)
{
    switch(key){
    case 0x0424: case 0x0444: key=Qt::Key_A; break;
    case 0x0412: case 0x0432: key=Qt::Key_D; break;
    case 0x041A: case 0x043A: key=Qt::Key_R; break;
    case 0x041E: case 0x043E: key=Qt::Key_J; break;
    case 0x0419: case 0x0439: key=Qt::Key_Q; break;
    case 0x0423: case 0x0443: key=Qt::Key_E; break;
    case 0x0420: case 0x0440: key=Qt::Key_H; break;
    case 0x0428: case 0x0448: key=Qt::Key_I; break;
    case 0x0410: case 0x0430: key=Qt::Key_F; break;
    case 0x0415: case 0x0435: key=Qt::Key_T; break;
    case 0x041D: case 0x043D: key=Qt::Key_Y; break;
    case 0x0413: case 0x0433: key=Qt::Key_U; break;
    case 0x041F: case 0x043F: key=Qt::Key_G; break;
    }
    if(!down){if(repeat)return;if(key==Qt::Key_A)left=false;if(key==Qt::Key_D)right=false;if(key==Qt::Key_Space)jump=false;emit changed();return;}
    if(travelTarget){ClearKeys();if(!repeat&&key==Qt::Key_Escape)Dismiss();return;}
    if(scene){ClearKeys();if(!repeat && key==Qt::Key_Escape)Dismiss();return;}
    if(page>=0){if(!repeat&&key==Qt::Key_Escape&&page==2)Menu(-1);return;}
    if(!session||!battle.GetPlayer())return;
    if(key==Qt::Key_Escape&&!repeat){if(inventory)inventory=false;else Menu(2);ClearKeys();emit changed();return;}
    if(!battle.GetPlayer()->IsAlive()){
        ClearKeys();if(key==Qt::Key_R&&!repeat){if(battle.Respawn()){Reset(battle.GetCheckpointX()-20);Save();}else NewGame();emit changed();}return;
    }
    if(key==Qt::Key_I&&!repeat){inventory=!inventory;selection=0;ClearKeys();emit changed();return;}
    if(inventory){if(key==Qt::Key_Up)Scroll(-1);if(key==Qt::Key_Down)Scroll(1);if((key==Qt::Key_Return||key==Qt::Key_Enter)&&!repeat&&battle.GetInventory().GetCount()>0){battle.UseItem(selection);int n=battle.GetInventory().GetCount();if(selection>=n)selection=n>0?n-1:0;}emit changed();return;}
    if(key==Qt::Key_A){left=true;if(!movement.IsAirDashing())facing=false;emit changed();return;}
    if(key==Qt::Key_D){right=true;if(!movement.IsAirDashing())facing=true;emit changed();return;}
    if(key==Qt::Key_Space){if(!repeat&&!jump){if(!movement.IsGrounded()&&!battle.IsDodging())movement.AirJump();}jump=true;return;}
    if(repeat)return;
    switch(key){
    case Qt::Key_T: case Qt::Key_Y: { const int kind=key==Qt::Key_T?1:2; if(!movement.IsAirDashing() && battle.Skill(movement,facing,kind)){Play("swing");notice=kind==1?"Crescent Slash":"Phantom Pierce";}else notice="Skill unavailable: stamina or cooldown"; break; }
    case Qt::Key_U: if(battle.Launch(movement,facing))Play("swing");break;
    case Qt::Key_G: battle.Parry();break;
    case Qt::Key_J: Attack();break;
    case Qt::Key_Q: battle.Spin(movement,facing);if(battle.IsSpinning())Play("spin");break;
    case Qt::Key_E: battle.Charge();break;
    case Qt::Key_Shift: if(movement.IsGrounded()){if(battle.StartDodge(facing))Play("dodge");}else if(!battle.IsAttacking()&&!battle.IsDodging()&&movement.StartAirDash(facing))Play("dodge");break;
    case Qt::Key_H: if(battle.UseElixir())Play("heal");break;
    case Qt::Key_F:
        { const int before=battle.GetSecretsFound(); if(battle.Interact(movement.GetX()+20,movement.GetY()+60)){Save();if(battle.GetSecretsFound()>before){notice="Secret discovered: +2 elixirs";Play("heal");}}
        else if(std::abs(movement.GetX()+20-Story::NoteX(battle.GetLevelNumber()))<75&&movement.GetY()+60>410){scene=battle.GetLevelNumber()+5;ClearKeys();}}break;

    }
    emit changed();
}
void GameBridge::Music(){QString next=page==0||!session?"menu":scene==5?"ending":battle.GetLevelNumber()==4?"boss":QString::fromLatin1(*(backgrounds+battle.GetLevelNumber()-1));output.setVolume(settings.GetMusicVolume()/100.0f);if(next!=track){track=next;music.setSource(QUrl::fromLocalFile(QDir::currentPath()+"/assets/audio/"+track+".mp3"));music.play();}}
void GameBridge::Tick(){double dt=clock.restart()/1000.0;Music();if(travelTarget){
    travelTime+=dt>0.05?0.05:dt;
    if(!travelSwitched&&travelTime>=3.00){
        const int to=travelTarget;
        const bool first=!battle.HasVisited(to);
        if(battle.TravelTo(to)){Reset(100);scene=first?to:0;Save();}
        travelSwitched=true;
    }
    if(travelTime>=3.60){travelTarget=0;travelTime=0;travelSwitched=false;ClearKeys();}
    accumulator=0;emit changed();return;
}if(page>=0||scene||inventory||!session||!battle.GetPlayer()||!battle.GetPlayer()->IsAlive()){accumulator=0;return;}if(battle.IsFinished()){if(!ending){ending=true;scene=5;Save();emit changed();}return;}if(hitStop>0){hitStop-=dt;return;}accumulator+=dt;if(accumulator>0.1)accumulator=0.1;bool updated=false;while(accumulator>=1.0/60){constexpr float step=1.f/60;accumulator-=1.0/60;updated=true;if(jump&&!battle.IsDodging())movement.Jump();if(left!=right&&!movement.IsAirDashing())facing=right;if(battle.IsDodging()){movement.Dash((battle.IsDodgeRight()?1:-1)*520*step,camera.GetWorldWidth());movement.Update(step,false,false,camera.GetWorldWidth());}else movement.Update(step,left,right,camera.GetWorldWidth());if(movement.HasFallen()){battle.Fall();ClearKeys();break;}camera.Follow(movement.GetX(),40);cameraY=FollowVertical(cameraY,movement.GetY()+60,movement.IsGrounded(),step);battle.Update(step,movement);if(battle.ConsumeImpact()){Play("hurt");hitStop=.035;accumulator=0;break;}if(!battle.GetPlayer()->IsAlive()){ClearKeys();break;}if(battle.IsFinished())break;
    // Only the far right boundary advances the story. No intermediate gates.
    if(movement.GetX()+movement.GetWidth() >= camera.GetWorldWidth()-2 && battle.GetAliveCount()==0 && !battle.IsAttacking() && !battle.IsDodging()){
        const int from=battle.GetLevelNumber();
        // Older saves may have reached the forest before the cathedral.
        const int to=from==3 && !battle.IsRegionCleared(2)?2:from+1;
        if(from<4 && battle.CanTravelTo(to)){travelTarget=to;travelTime=0;travelSwitched=false;ClearKeys();accumulator=0;}
        if(travelTarget)break;
    }
}if(updated)emit changed();}
QVariantMap GameBridge::State()const{int l=session?battle.GetLevelNumber():1;QVariantMap s{{"traveling",travelTarget!=0},{"travelTime",travelTime},{"travelDestination",travelTarget},{"travelSwitched",travelSwitched},{"travelFade",travelTarget?(travelTime<0.40?travelTime/0.40:travelTime<3.00?1.0:1.0-(travelTime-3.00)/0.60):0.0},{"page",page},{"scene",scene},{"session",session},{"inventory",inventory},{"selected",selection},{"level",l},{"background",QString::fromLatin1(*(backgrounds+l-1))},{"camera",camera.GetX()},{"cameraY",cameraY},{"airDash",movement.IsAirDashing()},{"airDashProgress",movement.GetAirDashProgress()},{"airJumpReady",movement.CanAirJump()},{"airDashReady",movement.CanAirDash()},{"worldWidth",camera.GetWorldWidth()},{"moving",left!=right},{"grounded",movement.IsGrounded()},{"effects",settings.ShowsEffects()},{"px",movement.GetX()+20},{"feet",movement.GetY()+60},{"right",facing},{"attackRight",battle.IsAttackRight()},{"dodgeRight",battle.IsDodgeRight()},{"difficulty",settings.GetDifficulty()},{"width",settings.GetWidth()},{"height",settings.GetHeight()},{"mode",settings.GetMode()},{"fpsCounter",settings.ShowsFps()},{"music",settings.GetMusicVolume()},{"effectsVolume",settings.GetEffectsVolume()},{"notice",notice},{"title",QString::fromUtf8(Story::Title(scene))},{"body",QString::fromUtf8(Story::Text(scene))}};QVariantList enemies,objects,gaps,platforms,items,shots,gates,regions;
    for(int n=1;n<=4;++n)regions.append(QVariantMap{{"level",n},{"visited",session&&battle.HasVisited(n)},{"cleared",session&&battle.IsRegionCleared(n)}});
    s.insert("gates",gates);s.insert("regions",regions); if(session&&battle.GetPlayer()){auto p=battle.GetPlayer();s.insert("secretsFound",battle.GetSecretsFound());s.insert("secretsTotal",WorldMap::SecretCount(l));s.insert("hp",p->GetHealth());s.insert("maxHp",p->GetMaxHealth());s.insert("stamina",p->GetStamina());s.insert("maxStamina",p->GetMaxStamina());s.insert("exceed",p->GetExceed());s.insert("alive",p->IsAlive());s.insert("remaining",battle.GetAliveCount());s.insert("parrying",battle.IsParrying());s.insert("counterReady",battle.CounterReady());s.insert("skill",battle.GetSkill());s.insert("attacking",battle.IsAttacking());s.insert("spin",battle.IsSpinning());s.insert("dodging",battle.IsDodging());s.insert("dodgeProgress",battle.GetDodgeProgress());s.insert("combo",battle.GetCombo());s.insert("attackProgress",battle.GetAttackProgress());s.insert("bossPhase",battle.GetBossPhase());s.insert("bossEffect",battle.GetBossEffectTime());s.insert("bossRadius",battle.GetBossRadius());s.insert("bossAttack",battle.GetBossAttack());s.insert("poison",battle.IsPoisoned());for(int i=0;i<battle.GetEnemyCount();++i){auto e=battle.GetEnemy(i);if(e->IsAlive()||battle.GetEnemyDeathTime(i)>0)enemies.append(QVariantMap{{"x",battle.GetEnemyX(i)+20},{"lift",battle.GetEnemyLift(i)},{"hp",e->GetHealth()},{"maxHp",battle.GetEnemyMaxHealth(i)},{"sprite",QString::fromLatin1(*(sprites+(l==4?12:(l-1)*4+i%4)))},{"windup",battle.GetEnemyWindup(i)>0},{"moving",battle.IsEnemyMoving(i)},{"strike",battle.GetEnemyStrikeTime(i)>0},{"damage",battle.GetLastDamage(i)},{"death",battle.GetEnemyDeathTime(i)},{"hit",battle.GetHitTime(i)>0},{"boss",l==4}});if(battle.HasProjectile(i))shots.append(QVariantMap{{"x",battle.GetProjectileX(i)},{"y",battle.GetProjectileY(i)}});}for(int i=0;i<2;++i){if(l==4&&battle.GetShadowHealth(i)>0)enemies.append(QVariantMap{{"x",battle.GetShadowX(i)},{"hp",battle.GetShadowHealth(i)},{"maxHp",30},{"sprite","soldier"},{"windup",false},{"moving",false},{"strike",false},{"damage",0},{"death",0},{"hit",false},{"boss",false}});float x=WorldMap::CheckpointX(l,i);objects.append(QVariantMap{{"x",x},{"sprite",battle.HasCheckpoint()&&battle.GetCheckpointX()==x?"checkpoint_active":"checkpoint"},{"hint","F - Rest"}});}for(int i=0;i<battle.GetLootCount();++i){int k=battle.GetLootKind(i);if(k>=0)objects.append(QVariantMap{{"x",battle.GetLootX(i)},{"feet",battle.GetLootFeet(i)},{"secret",k==3},{"sprite",k==3?"secret_chest":k==2?"chest":k==1?"potion":"loot"},{"hint",k==3?"F - Open hidden cache":"F - Pick up"}});}objects.append(QVariantMap{{"x",Story::NoteX(l)},{"sprite","note"},{"hint","F - Read"}});for(int i=0;i<WorldMap::GapCount(l);++i)gaps.append(WorldMap::GapX(l,i));for(int i=0;i<WorldMap::PlatformCount(l);++i)platforms.append(QVariantMap{{"x",WorldMap::PlatformX(l,i)},{"y",WorldMap::PlatformY(i)}});for(int i=0;i<battle.GetInventory().GetCount();++i){char buf[1024]{};battle.GetInventory().Describe(i,buf,sizeof buf);items.append(QString::fromUtf8(buf));}}s.insert("enemies",enemies);s.insert("objects",objects);s.insert("gaps",gaps);s.insert("platforms",platforms);s.insert("items",items);s.insert("shots",shots);return s;}

void GameBridge::Play(const char* name){effectOutput.setVolume(settings.GetEffectsVolume()/100.0f);effect.stop();effect.setSource(QUrl::fromLocalFile(QDir::currentPath()+"/assets/audio/"+QString::fromLatin1(name)+".mp3"));effect.play();}
