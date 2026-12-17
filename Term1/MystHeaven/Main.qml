import MystHeaven.GameMath
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Window
ApplicationWindow {
 id: win; visible: true; width: 1280; height: 768; title: win.translate("MystHeaven — Ascension"); color: "black"
 readonly property var s: game.state
 readonly property bool ukrainian: game.currentLanguage === "uk"
 readonly property var ukrainianStrings: ({
  "MystHeaven — Ascension": "MystHeaven — Вознесіння",
  "COMMON": "ЗВИЧАЙНИЙ",
  "UNCOMMON": "НЕЗВИЧАЙНИЙ",
  "RARE": "РІДКІСНИЙ",
  "EPIC": "ЕПІЧНИЙ",
  "LEGENDARY": "ЛЕГЕНДАРНИЙ",
  "None": "Немає",
  "Base damage: ": "Базова шкода: ",
  "  /  THE JOURNEY CONTINUES": "  /  ПОДОРОЖ ТРИВАЄ",
  "Physical resistance: ": "Фізичний опір: ",
  "Max HP +": "Макс. ОЗ +",
  "Magic / Psychic: ": "Магія / психіка: ",
  "Psychic: ": "Психіка: ",
  "Restores ": "Відновлює ",
  " HP": " ОЗ",
  "ASHEN OUTSKIRTS": "ПОПЕЛЯСТІ ОКОЛИЦІ",
  "SUNKEN CATHEDRAL": "ЗАТОПЛЕНИЙ СОБОР",
  "BLOODTHORN FOREST": "КРИВАВИЙ ЛІС",
  "CITADEL OF THE FALLEN": "ЦИТАДЕЛЬ ПОЛЕГЛИХ",
  "EMBER SWEEP": "ВОГНЯНИЙ ЗМАХ",
  "ABYSSAL LUNGE": "ВИПАД БЕЗОДНІ",
  "THORNBURST": "ВИБУХ ШИПІВ",
  "CLEAVE": "РОЗСІЧЕННЯ",
  "THE CROWN HAS FALLEN": "КОРОНА ВПАЛА",
  "PHASE II — ABYSS UNBOUND": "ФАЗА II — БЕЗОДНЯ НА ВОЛІ",
  "COUNTER READY — J": "КОНТРАТАКА ГОТОВА — J",
  "PARRY": "ПАРИРУВАННЯ",
  "ASSASSIN  /  LV. ": "АСАСИН  /  РІВ. ",
  " ST": " ВИТР.",
  "XP ": "ДОСВІД ",
  "/100   •   L  Skills: ": "/100   •   L  Навички: ",
  "EXCEED": "EXCEED",
  "CHAPTER 0": "РОЗДІЛ 0",
  "Defeat the Fallen King": "Здолайте Полеглого Короля",
  "Enemies remaining: ": "Залишилося ворогів: ",
  "Reach the right edge": "Дійдіть до правого краю",
  "Secrets ": "Таємниці ",
  "AIR JUMP ": "СТРИБОК У ПОВІТРІ ",
  "AIR DASH ": "РИВОК У ПОВІТРІ ",
  "POISONED": "ОТРУЄНО",
  "Basic combo": "Базова комбінація",
  "Spin": "Круговий удар",
  "Crescent Slash": "Удар півмісяця",
  "Phantom Pierce": "Примарний випад",
  "Launcher": "Підкидання",
  "Parry": "Парирування",
  "Heal": "Лікування",
  " — queued": " — у черзі",
  " — use elixir": " — використати еліксир",
  "THE FALLEN KING  ·  ": "ПОЛЕГЛИЙ КОРОЛЬ  ·  ",
  "II — ABYSS UNBOUND": "II — БЕЗОДНЯ НА ВОЛІ",
  "I — THE BROKEN CROWN": "I — ЗЛАМАНА КОРОНА",
  "ROYAL CLEAVE — PARRY / DODGE": "КОРОЛІВСЬКИЙ УДАР — ПАРИРУЙ / УХИЛИСЬ",
  "WAVE OF MADNESS — JUMP": "ХВИЛЯ БОЖЕВІЛЛЯ — СТРИБАЙ",
  "SUMMON SHADOWS": "ПРИЗОВ ТІНЕЙ",
  "ABYSS BRAND — LEAVE MARKED AREA": "МІТКА БЕЗОДНІ — ВИЙДИ ІЗ ЗОНИ",
  "ROYAL THRUST — PARRY / DODGE": "КОРОЛІВСЬКИЙ ВИПАД — ПАРИРУЙ / УХИЛИСЬ",
  "SPECTRAL BLADES — MOVE / PARRY": "ПРИМАРНІ КЛИНКИ — РУХАЙСЯ / ПАРИРУЙ",
  "ROYAL COMBO II — PARRY / DODGE": "КОРОЛІВСЬКЕ КОМБО II — ПАРИРУЙ / УХИЛИСЬ",
  "ROYAL COMBO I — PARRY / DODGE": "КОРОЛІВСЬКЕ КОМБО I — ПАРИРУЙ / УХИЛИСЬ",
  "YOU DIED": "ВИ ЗАГИНУЛИ",
  "The Abyss awaits. Your journey is not over.": "Безодня чекає. Ваша подорож не завершена.",
  "Return to checkpoint  [R]": "До контрольної точки  [R]",
  "Main menu": "Головне меню",
  "INVENTORY": "ІНВЕНТАР",
  "ASSASSIN  /  EQUIPMENT & RELICS": "АСАСИН  /  СПОРЯДЖЕННЯ ТА РЕЛІКВІЇ",
  "Close  [I]": "Закрити  [I]",
  "WEAPON": "ЗБРОЯ",
  "ARMOR": "БРОНЯ",
  "RELIC": "РЕЛІКВІЯ",
  "DMG ": "ШКОДА ",
  "  •  PHYS ": "  •  ФІЗ. ",
  "%   MAGIC ": "%   МАГ. ",
  "%   PSY ": "%   ПСИ. ",
  "%   ENERGY ": "%   ЕНЕРГ. ",
  "%   POISON ": "%   ОТРУТА ",
  "CONSUMABLE": "ВИТРАТНИЙ",
  "No item selected": "Предмет не обрано",
  "PASSIVE": "ПАСИВНИЙ ЕФЕКТ",
  "Currently equipped": "Наразі споряджено",
  "Equipped: ": "Споряджено: ",
  "No relic equipped": "Реліквію не споряджено",
  "EQUIPPED": "СПОРЯДЖЕНО",
  "Use item  [Enter]": "Використати  [Enter]",
  "Equip  [Enter]": "Спорядити  [Enter]",
  "Select with mouse / wheel / arrows   •   Enter to equip or use   •   I / Esc to close": "Миша / колесо / стрілки — вибір  •  Enter — використати  •  I / Esc — закрити",
  "A S C E N S I O N": "В О З Н Е С І Н Н Я",
  "THE KINGDOM BENEATH THE ABYSS": "КОРОЛІВСТВО ПІД БЕЗОДНЕЮ",
  "Journey record": "Підсумок подорожі",
  "Continue": "Продовжити",
  "New game": "Нова гра",
  "Settings": "Налаштування",
  "Controls": "Керування",
  "Credits": "Автори",
  "Exit": "Вихід",
  "DARK FANTASY  /  ACTION RPG": "ТЕМНЕ ФЕНТЕЗІ  /  ACTION RPG",
  "PAUSED": "ПАУЗА",
  "YOUR JOURNEY AWAITS": "ПОДОРОЖ ЧЕКАЄ",
  "Resume": "Продовжити",
  "Skill tree": "Дерево навичок",
  "Save progress": "Зберегти прогрес",
  "JOURNEY COMPLETED": "ПОДОРОЖ ЗАВЕРШЕНО",
  "SAVED JOURNEY": "ЗБЕРЕЖЕНА ПОДОРОЖ",
  "Level ": "Рівень ",
  "Chapters cleared ": "Пройдено розділів ",
  "C R E D I T S": "А В Т О Р И",
  "DESIGN & DEVELOPMENT": "ДИЗАЙН І РОЗРОБКА",
  "Кравченко Кіріл  /  Course project": "Кравченко Кіріл  /  Курсовий проєкт",
  "ACADEMIC PROJECT": "НАВЧАЛЬНИЙ ПРОЄКТ",
  "National Technical University Kharkiv Polytechnic Institute": "Національний технічний університет «Харківський політехнічний інститут»",
  "TECHNOLOGY": "ТЕХНОЛОГІЇ",
  "Back to main menu": "До головного меню",
  "N E W   K I N G": "Н О В И Й   К О Р О Л Ь",
  "THE KINGDOM IS SAVED. THE KING IS NOT.": "КОРОЛІВСТВО ВРЯТОВАНО. КОРОЛЯ — НІ.",
  "CHAPTERS CLEARED": "РОЗДІЛІВ ПРОЙДЕНО",
  "ENEMIES DEFEATED": "ВОРОГІВ ЗДОЛАНО",
  "SECRETS FOUND": "ТАЄМНИЦЬ ЗНАЙДЕНО",
  "HERO LEVEL": "РІВЕНЬ ГЕРОЯ",
  "TOTAL EXPERIENCE": "ЗАГАЛЬНИЙ ДОСВІД",
  " XP": " ДОСВІД",
  "SKILL RANKS": "РАНГИ НАВИЧОК",
  "A completed journey  /  ": "Завершена подорож  /  ",
  "Easy": "Легко",
  "Normal": "Нормально",
  "Hard": "Важко",
  "Replay ending": "Повторити фінал",
  "Thank you for playing MystHeaven": "Дякуємо, що грали в MystHeaven",
  "SETTINGS": "НАЛАШТУВАННЯ",
  "DISPLAY & GAMEPLAY": "ЕКРАН І ГРА",
  "AUDIO": "ЗВУК",
  "New game: ": "Нова гра: ",
  "Resolution: ": "Роздільність: ",
  "Display: Fullscreen": "Екран: повноекранний",
  "Display: Windowed": "Екран: віконний",
  "Visual effects: ": "Візуальні ефекти: ",
  "On": "Увімкнено",
  "Off": "Вимкнено",
  "Effects quality: ": "Якість ефектів: ",
  "Performance": "Продуктивність",
  "High": "Висока",
  "Balanced (adaptive low)": "Збалансована (адаптивна)",
  "Balanced": "Збалансована",
  "FPS counter: ": "Лічильник FPS: ",
  "World render: ": "Рендеринг світу: ",
  "Fast (1000 x 600)": "Швидкий (1000 x 600)",
  "Native": "Нативний",
  "Music   ": "Музика   ",
  "Effects & ambience   ": "Ефекти та атмосфера   ",
  "Diagnostic mode: audio disabled for this session.": "Діагностика: звук вимкнено на цей сеанс.",
  "Performance retains background resolution. Fast world renders actors and terrain at 1000 x 600; the panorama and HUD stay sharp. Try it if FPS is low. World render is reset on restart.": "Режим продуктивності зберігає роздільність фону. Швидкий рендер світу — 1000 × 600; панорама й HUD залишаються чіткими. Спробуйте при низькому FPS. Налаштування рендеру скидається після перезапуску.",
  "Apply and back": "Застосувати й назад",
  "ASSASSIN  /  SKILL TREE": "АСАСИН  /  ДЕРЕВО НАВИЧОК",
  "LEVEL ": "РІВЕНЬ ",
  "    •    AVAILABLE POINTS ": "    •    ДОСТУПНІ ОЧКИ ",
  " / 15 RANKS": " / 15 РАНГІВ",
  "+6% damage": "+6% шкоди",
  "+12% damage": "+12% шкоди",
  "+18% damage": "+18% шкоди",
  "Skills cost 3 less stamina": "Навички коштують на 3 менше витривалості",
  "Third basic hit refunds 2 stamina": "Третій удар повертає 2 витривалості",
  "+3 stamina / second": "+3 витривалості / с",
  "+6 stamina / second": "+6 витривалості / с",
  "+9 stamina / second": "+9 витривалості / с",
  "Ground dodge costs 3 less": "Наземний уворот коштує на 3 менше",
  "Exceed refunds 2 stamina": "Exceed повертає 2 витривалості",
  "0.28 s parry window": "Вікно парирування 0,28 с",
  "0.32 s parry window": "Вікно парирування 0,32 с",
  "0.36 s parry window": "Вікно парирування 0,36 с",
  "Parry costs 3 less stamina": "Парирування коштує на 3 менше",
  "Successful parry refunds 3 stamina": "Успішне парирування повертає 3 витривалості",
  "BLADE MASTERY": "МАЙСТЕРНІСТЬ КЛИНКА",
  "ENDURANCE": "ВИТРИВАЛІСТЬ",
  "PERFECT GUARD": "ІДЕАЛЬНИЙ ЗАХИСТ",
  "RANK ": "РАНГ ",
  "Requires Blade Mastery I": "Потрібна майстерність клинка I",
  "SPECIALIZATION COMPLETE": "СПЕЦІАЛІЗАЦІЮ ЗАВЕРШЕНО",
  "Next rank: 1 point": "Наступний ранг: 1 очко",
  "MAX": "МАКС.",
  "Upgrade  •  1 point": "Покращити  •  1 очко",
  "Confirm reset?": "Підтвердити скидання?",
  "Reset skills": "Скинути навички",
  "All spent points will be refunded.": "Усі витрачені очки буде повернено.",
  "Choose your specialization.": "Оберіть спеціалізацію.",
  "Return to game  [L]": "Повернутися до гри  [L]",
  "CONTROLS": "КЕРУВАННЯ",
  "Move": "Рух",
  "Space": "Пробіл",
  "Jump / double jump": "Стрибок / подвійний стрибок",
  "Attack / counter": "Атака / контратака",
  "Crescent / Pierce": "Півмісяць / випад",
  "Launcher / Parry": "Підкидання / парирування",
  "Dodge / Air dash": "Ухилення / повітряний ривок",
  "Interact / rest": "Взаємодія / відпочинок",
  "Inventory / Skills": "Інвентар / навички",
  "Respawn": "Відродження",
  "Pause / Skip scene": "Пауза / пропустити сцену",
  "Fullscreen": "Повноекранний режим",
  "Clear the area and reach the right edge to travel automatically.": "Зачистіть територію та дістаньтеся правого краю для переходу.",
  "Back": "Назад",
  "Press any key or click to skip": "Натисніть клавішу або клацніть, щоб пропустити",
  "PREPARING A NEW JOURNEY": "ПІДГОТОВКА НОВОЇ ПОДОРОЖІ",
  "RETURNING TO THE KINGDOM": "ПОВЕРНЕННЯ ДО КОРОЛІВСТВА",
  "The Abyss awaits": "Безодня чекає",
  "PROLOGUE / THE GREAT FALL": "ПРОЛОГ / ВЕЛИКЕ ПАДІННЯ",
  "CHAPTER II / SUNKEN CATHEDRAL": "РОЗДІЛ II / ЗАТОПЛЕНИЙ СОБОР",
  "CHAPTER III / BLOODTHORN FOREST": "РОЗДІЛ III / КРИВАВИЙ ЛІС",
  "CHAPTER IV / CITADEL OF THE FALLEN": "РОЗДІЛ IV / ЦИТАДЕЛЬ ПОЛЕГЛИХ",
  "EPILOGUE / NEW KING": "ЕПІЛОГ / НОВИЙ КОРОЛЬ",
  "NARRATOR": "ОПОВІДАЧ",
  "ASSASSIN": "АСАСИН",
  "LAST PRAYER": "ОСТАННЯ МОЛИТВА",
  "MEMORY": "СПОГАД",
  "FALLEN KING": "ПОЛЕГЛИЙ КОРОЛЬ",
  "ROYAL ORDERS": "КОРОЛІВСЬКІ НАКАЗИ",
  "A MONK'S PRAYER": "МОЛИТВА МОНАХА",
  "TORN JOURNAL": "РОЗІРВАНИЙ ЩОДЕННИК",
  "EPILOGUE": "ЕПІЛОГ",
  "I — THE FALLEN KING": "I — ПОЛЕГЛИЙ КОРОЛЬ",
  "II — THE LAST TRUTH": "II — ОСТАННЯ ПРАВДА",
  "III — THE PRICE": "III — ЦІНА",
  "IV — THE NEW KING": "IV — НОВИЙ КОРОЛЬ",
  "V — EPILOGUE": "V — ЕПІЛОГ",
  "The king falls. Beneath the throne, the prison of the Abyss begins to break.": "Король падає. Під троном в'язниця Безодні починає руйнуватися.",
  "The Heart of Heaven was never a gift. The broken seal returned you to life.": "Серце Небес ніколи не було даром. Зламана печатка повернула тебе до життя.",
  "ASSASSIN: If the seal demands a keeper, let it be me.": "АСАСИН: Якщо печатці потрібен хранитель, нехай ним буду я.",
  "The seven lights return. A new king binds the darkness to himself.": "Сім вогнів повертаються. Новий король прив'язує темряву до себе.",
  "The kingdom is saved. The king is not.": "Королівство врятовано. Короля — ні.",
  "Seven gods forged the Heart of Heaven to imprison the Abyss.": "Сім богів викували Серце Небес, щоб ув'язнити Безодню.",
  "The king sought salvation and immortality. His ritual shattered the seal, and the Great Fall began.": "Король шукав порятунку й безсмертя. Його ритуал зруйнував печатку, і почалося Велике падіння.",
  "I remember nothing. Only the ashes, a broken blade, and a road leading to the cathedral.": "Я нічого не пам'ятаю. Лише попіл, зламаний клинок і дорогу до собору.",
  "Beneath the drowned arches, the prayers of the dead still echo.": "Під затопленими склепіннями досі лунають молитви мертвих.",
  "The Heart was not a blessing. It was a prison. The king was warned never to open it.": "Серце не було благословенням. Це була в'язниця. Короля застерігали не відкривати її.",
  "I know these halls. Somewhere beneath the ruins lies the truth.": "Я знаю ці зали. Десь під руїнами прихована правда.",
  "The roots of the Bloodthorn Forest preserve the memories of the fallen.": "Коріння Кривавого лісу зберігає спогади полеглих.",
  "You served as the royal assassin. You died at the altar when the seal shattered.": "Ти служив королівським асасином. Ти загинув біля вівтаря, коли печатка зруйнувалася.",
  "The Abyss brought me back. I must face the king and learn why.": "Безодня повернула мене. Я маю зустріти короля й дізнатися чому.",
  "Above the broken seal, the last king waits in his ruined throne room.": "Над зламаною печаткою останній король чекає в зруйнованій тронній залі.",
  "You returned, assassin. I tried to save them all. Now I can no longer hold the darkness.": "Ти повернувся, асасине. Я намагався врятувати їх усіх. Тепер я не можу стримувати темряву.",
  "Then I will end what we began.": "Тоді я завершу те, що ми почали.",
  "The king falls. The seal begins to fail.": "Король падає. Печатка слабшає.",
  "You choose to bear the darkness.": "Ти обираєш нести темряву.",
  "MystHeaven lives. Its new king will never be free.": "MystHeaven живе. Його новий король ніколи не буде вільним.",
  "Assassin, return to the citadel before the last bell. Bring the key I gave you.": "Асасине, повернися до цитаделі до останнього дзвону. Принеси ключ, який я тобі дав.",
  "When the monks begin to sing, lock the chapel doors from the outside.": "Коли ченці заспівають, замкни двері каплиці ззовні.",
  "Even if you hear my voice begging you to open them.": "Навіть якщо почуєш, як я благаю тебе відчинити.",
  "Water rose over the altar steps. We sang until only Brother Ilan could still draw breath.": "Вода вкрила сходи вівтаря. Ми співали, доки повітря вистачало бодай братові Ілану.",
  "Through the door I heard a key turn. The assassin had come back for us.": "За дверима повернувся ключ. Асасин повернувся по нас.",
  "Gods, forgive me. I told him where the king had hidden the Heart.": "Боги, пробачте мені. Я розповів йому, де король сховав Серце.",
  "The roots still hold the shape of his hand. I found a chapel key between the fingers.": "Коріння досі зберігає відбиток його руки. Між пальцями я знайшов ключ від каплиці.",
  "I watched the assassin die at the altar. I closed those fingers myself.": "Я бачив, як асасин загинув біля вівтаря. Я сам зімкнув йому пальці.",
  "This morning the roots opened. A trail of wet footprints led back to the ashes.": "На світанку коріння розступилося. Мокрі сліди вели назад до згарища.",
  "I heard you turn the key. For one breath I thought you had come to kill me.": "Я чув, як ти повернув ключ. На мить мені здалося, що ти прийшов убити мене.",
  "You carried the monks out first. I had forgotten a man could disobey me out of kindness.": "Ти спершу виніс ченців. Я забув, що з милосердя можна порушити мій наказ.",
  "The Heart needs a keeper. If you take my place, leave the doors open.": "Серцю потрібен хранитель. Якщо посядеш моє місце, залиш двері відчиненими.",
  "ARCHIVE / FOUND DOCUMENT": "АРХІВ / ЗНАЙДЕНИЙ ДОКУМЕНТ",
  "ESC  /  SKIP": "ESC  /  ПРОПУСТИТИ",
  "Skip scene": "Пропустити сцену",
  "Among the ashes": "Серед попелу",
  "Where the dead still pray": "Де мертві досі моляться",
  "Where memory takes root": "Де пам'ять пускає коріння",
  "Where the seal awaits": "Де чекає печатка",
  "Skip journey": "Пропустити подорож",
  "Start a new game?": "Почати нову гру?",
  "Yes": "Так",
  "No": "Ні",
  "F - Rest": "F — Відпочити",
  "F - Open hidden cache": "F — Відкрити схованку",
  "F - Pick up": "F — Підібрати",
  "F - Read": "F — Прочитати",
  "Progress saved": "Прогрес збережено",
  "Save failed": "Не вдалося зберегти",
  "Recovered backup save": "Відновлено резервне збереження",
  "Cannot load game data": "Не вдалося завантажити дані гри",
  "Skill unavailable: stamina or cooldown": "Навичка недоступна: витривалість або перезарядка",
  "Secret discovered: +2 elixirs": "Знайдено таємницю: +2 еліксири",
  "Loot: ": "Здобич: ",
  " (save failed)": " (помилка збереження)",
  "Old sword": "Старий меч",
  "Ash blood elixir": "Еліксир попелястої крові",
  "Survivor sword": "Меч уцілілого",
  "Drowned knight armor": "Броня потонулого лицаря",
  "Last prayer amulet": "Амулет останньої молитви",
  "Blood hunter armor": "Броня кривавого мисливця",
  "Crimson flesh elixir": "Еліксир багряної плоті",
  "Royal blade": "Королівський клинок",
  "Fallen king heart": "Серце полеглого короля",
  "Ashguard armor": "Броня попелястої варти",
  "Emberfang sword": "Меч вогняного ікла",
  "Sanctuary amulet": "Амулет святилища",
  "Abyssal knight armor": "Броня лицаря Безодні",
  "Bloodthorn sword": "Меч кривавого шипа",
  "Thornheart amulet": "Амулет тернового серця",
  "Worn edge: +1 stamina on basic hit.": "Зношене лезо: +1 витривалості за звичайний удар.",
  "Survivor: +3 stamina on successful parry.": "Уцілілий: +3 витривалості за вдале парирування.",
  "Drowned ward: 3% magic resistance.": "Захист потонулого: 3% опору магії.",
  "Last prayer: psychic resistance.": "Остання молитва: опір психічній шкоді.",
  "Hunter: dodge costs 2 less stamina.": "Мисливець: ухилення коштує на 2 менше.",
  "Crimson: +5% damage for 15 seconds.": "Багрянець: +5% шкоди на 15 секунд.",
  "Royal oath: +4 stamina on counter hit.": "Королівська клятва: +4 витривалості за контратаку.",
  "Fallen oath: damage bonus below 20% HP.": "Клятва полеглого: бонус шкоди нижче 20% ОЗ.",
  "Ashguard: +2 stamina on successful parry.": "Попеляста варта: +2 витривалості за парирування.",
  "Ember: +3 stamina on third basic hit.": "Жар: +3 витривалості за третій звичайний удар.",
  "Sanctuary: 5% energy resistance.": "Святилище: 5% опору енергії.",
  "Abyssal guard: parry costs 2 less stamina.": "Варта Безодні: парирування коштує на 2 менше.",
  "Bloodthorn: +2 stamina on skill hit.": "Кривавий шип: +2 витривалості за влучання навичкою.",
  "Thornheart: damage bonus below 20% HP.": "Тернове серце: бонус шкоди нижче 20% ОЗ.",
  "Restores health when used.": "Відновлює здоров'я при використанні.",
  "  |  Finisher +": "  |  Завершальний удар +",
  "  |  Poison: ": "  |  Отрута: ",
  "%  |  Low HP damage +": "%  |  Шкода при низьких ОЗ +",
  "\nBase: ": "\nБаза: ",
  "Ashen wanderer": "Попелястий бродяга",
  "Cursed soldier": "Проклятий солдат",
  "Wasteland hound": "Гончак пустки",
  "Ashen priest": "Попелястий жрець",
  "Faceless monk": "Безликий монах",
  "Drowned knight": "Потонулий лицар",
  "Weeping maiden": "Діва, що плаче",
  "Altar fanatic": "Вівтарний фанатик",
  "Blood hunter": "Кривавий мисливець",
  "Root eater": "Коренеїд",
  "Scarlet spider": "Багряний павук",
  "Forest apostate": "Лісовий відступник",
  "Fallen King": "Спустошений Король",
  "Ashguard Sentinel": "Вартовий попелястої варти",
  "Sanctuary Inquisitor": "Інквізитор святилища",
  "Thornblade": "Терновий клинок",
  "Ember Warden": "Вогняний наглядач",
  "Abyssal Knight": "Лицар Безодні",
  "Thornheart Guardian": "Охоронець тернового серця",
  "LMB": "ЛКМ"
})
 readonly property var englishNames: ({"Попелястий бродяга": "Ashen wanderer", "Проклятий солдат": "Cursed soldier", "Гончак пустки": "Wasteland hound", "Попелястий жрець": "Ashen priest", "Безликий монах": "Faceless monk", "Потонулий лицар": "Drowned knight", "Діва, що плаче": "Weeping maiden", "Вівтарний фанатик": "Altar fanatic", "Кривавий мисливець": "Blood hunter", "Коренеїд": "Root eater", "Багряний павук": "Scarlet spider", "Лісовий відступник": "Forest apostate", "Спустошений Король": "Fallen King", "Старий меч": "Old sword", "Еліксир попелу": "Ash blood elixir"})
 function translate(value) {
    var text = value === undefined || value === null ? "" : String(value)
    var table = ukrainian ? ukrainianStrings : englishNames
    return Object.prototype.hasOwnProperty.call(table,text) ? table[text] : text
 }
 function translateNotice(value) {
    var text = String(value || "")
    if (text.indexOf("Loot: ") !== 0) return translate(text)
    var reward = text.slice(6), failed = reward.endsWith(" (save failed)")
    if(failed) reward = reward.slice(0,-14)
    return translate("Loot: ") + reward.split(" + ").map(function(x){return win.translate(x)}).join(" + ") + (failed ? translate(" (save failed)") : "")
 }

 property int geometryKey: -1
 property var geometryPlatforms: []
 property var geometrySpans: []
 property var geometryGaps: []
 function refreshGeometry() {
    geometryPlatforms=s.platforms||[]
    geometrySpans=s.floorSpans||[]
    geometryGaps=s.gaps||[]
    resetScenery()
 }
 function handleState() {
    var nextKey=s.session ? s.level : 0
    if (geometryKey!==nextKey) {
        geometryKey=nextKey
        refreshGeometry()
    }
    if(sceneryPage!==s.page){
        sceneryPage=s.page
        if(sceneryPage===0)resetScenery()
    }
    if(s.attacking && s.attackProgress>=0.46 && s.attackSequence!==lastDecorStrike)updateScenery()
 }
 property string rewardMessage: (s.notice || "").indexOf("Loot: ") === 0 ? s.notice : ""
 onRewardMessageChanged: { if (rewardMessage.length > 0) rewardTimer.restart() }
 Timer { id: rewardTimer; interval: 3500; repeat: false }
 property int backPage: 0
 property string menuArt: base+"menu148/"
 property bool splash: true
 property int pendingLaunch: 0
 property real menuTime: 0
 property int cleared: {
    var count=0, regions=s.regions||[]
    for(var i=0;i<regions.length;++i) if(regions[i].cleared) ++count
    return count
 }
 function launchGame(kind) {
    if (pendingLaunch || splash || s.page!==0) return
    pendingLaunch=kind
    game.ClearKeys()
    launchTimer.restart()
 }
 function skipIntro() { splash=false; keys.forceActiveFocus() }
 Timer { id: introTimer; interval: 2400; running: win.splash; onTriggered: win.skipIntro() }
 Timer {
    id: launchTimer; interval: 420; repeat: false
    onTriggered: {
        var kind=win.pendingLaunch
        if (kind===2) game.NewGame()
        else if (kind===1) game.Continue()
        win.pendingLaunch=0
        keys.forceActiveFocus()
    }
 }
 Timer {
    interval: 33; repeat: true
    running: win.active && s.page===0 && s.effects && !win.splash && !win.pendingLaunch
    onTriggered: win.menuTime+=0.033
 }
 property int fps: 0
 property real animTime: 0
 property string base: game.assets.toString()
 property string artBase: base + "art124/"
 property string heroArt: hdArt + "hero152/"
 property string rpgArt: base + "rpg156/"
 function equippedHeroArt() {
    var id=s.weaponId||0
    return [1,7,10,13].indexOf(id)>=0?hdArt+"hero_"+id+"/":heroArt
 }
 function rarityName(r) {return [win.translate("COMMON"),win.translate("UNCOMMON"),win.translate("RARE"),win.translate("EPIC"),win.translate("LEGENDARY")][r||0]||win.translate("COMMON")}
 function rarityTone(r) {return ["#b5afa7","#9ebc83","#78afd1","#be96d8","#e6bd72"][r||0]||"#b5afa7"}
 function rpgItem(index) {return (s.itemInfo||[])[index]||({id:0,name:"",kind:0,rarity:0,power:0,extra:0,passive:"",equipped:false})}
 function rpgEquipped(kind) {
    var list=s.itemInfo||[]
    for(var i=0;i<list.length;++i)if(list[i].equipped&&list[i].kind===kind)return list[i]
    return {id:-999,name:win.translate("None"),kind:kind,rarity:0,power:0,extra:0,passive:"",equipped:false}
 }
 function rpgIcon(info) {return info.name?rpgArt+"icons/"+(info.id<0?"potion":info.id)+".png":""}
 function itemStats(info) {
    if(!info.name)return ""
    if(info.kind===0)return win.translate("Base damage: ")+info.power+(info.extra?win.translate("  |  Finisher +")+info.extra:"")
    if(info.kind===1)return win.translate("Physical resistance: ")+info.power+"%"+(info.extra?win.translate("  |  Poison: ")+info.extra+"%":"")
    if(info.kind===2)return info.id===8||info.id===14?win.translate("Max HP +")+info.power+win.translate("%  |  Low HP damage +")+info.extra+"%":(info.id===11?win.translate("Magic / Psychic: "):win.translate("Psychic: "))+info.power+"%"
    return win.translate("Restores ")+info.power+win.translate(" HP")
 }
 property string levelArt: base + "level143/"
 property string fxBase: base + "effects102/"
 property string combatArt: base + "polish133/"
 property string enemyArt: base + "enemy134/"
 property string ascensionArt: base + "ascension147/"
 property string perfectionArt: base + "perfection154/"
 property string lightArt: base + "lighting145/"
 property bool detailedLighting: combatFx && highEffects
 property bool reducedEffects: effectQuality === 0 || autoReduced
 property string sharpArt: base + "clarity155/"
 property string baseWorldArt: base + "world155/"
 property var breakables: []
 property var broken: ({})
 property int lastDecorStrike: -1
 property var motifs: s.level===1 ? [{x:890,y:350,w:124,h:160,row:1},{x:2970,y:240,w:150,h:190,row:1}] : s.level===2 ? [{x:2410,y:664,w:54,h:106,row:0}] : s.level===3 ? [{x:810,y:200,w:166,h:260,row:2},{x:2340,y:240,w:166,h:260,row:2}] : [{x:1380,y:466,w:110,h:110,row:3},{x:2130,y:480,w:110,h:110,row:3}]
 property string depthArt: base + "world163/"
 property string hdArt: base + "hd/"
 property string sceneArt: base + "world166/"
 property string parallaxArt: base + "world167/"
 property string groundArt: base + "ground1664/"
 property var groundScenery: []
 property var sceneryPools: ({
    "outskirts": ["citadel_decor2_part0", "forest_decor0_part1", "outskirts_decor1", "outskirts_decor2_part0", "outskirts_decor0", "forest_decor1_part1", "outskirts_decor2_part1", "forest_decor0_part0"],
    "cathedral": ["cathedral_decor0", "outskirts_decor2_part0", "citadel_decor2_part0", "cathedral_decor2_part1", "cathedral_decor1", "citadel_decor2_part1", "cathedral_decor2_part0", "citadel_decor2_part0"],
    "forest": ["forest_decor0", "forest_decor0_part1", "forest_decor2", "forest_decor1_part1", "forest_decor1_part0", "forest_decor0_part0", "citadel_decor2_part0", "outskirts_decor2_part0"],
    "citadel": ["citadel_decor0", "citadel_decor1", "citadel_decor2", "citadel_decor1_part0", "citadel_decor1_part1", "citadel_decor2_part0", "citadel_decor2_part1"]
 })
 property var groundSizes: ({
    "barrel": [75, 68],
    "barrel_debris": [75, 68],
    "cathedral_decor0": [224, 105],
    "cathedral_decor1": [203, 142],
    "cathedral_decor2": [211, 142],
    "citadel_decor0": [235, 142],
    "citadel_decor1": [210, 135],
    "citadel_decor2": [219, 119],
    "crate": [78, 68],
    "crate_debris": [90, 32],
    "forest_decor0": [240, 50],
    "forest_decor1": [220, 142],
    "forest_decor2": [222, 63],
    "outskirts_decor0": [240, 131],
    "outskirts_decor1": [239, 65],
    "outskirts_decor2": [246, 64],
    "potion": [42, 60],
    "chest": [82, 59],
    "secret_chest": [82, 59],
    "loot": [120, 129],
    "note": [58, 67],
    "checkpoint": [117, 92],
    "checkpoint_base": [117, 92],
    "checkpoint_flame": [117, 92],
    "checkpoint_active": [117, 92],
    "checkpoint_active_base": [117, 92],
    "checkpoint_active_flame": [117, 92],
    "outskirts_decor2_part0": [120, 45],
    "outskirts_decor2_part1": [113, 64],
    "cathedral_decor2_part0": [130, 142],
    "cathedral_decor2_part1": [72, 97],
    "forest_decor0_part0": [176, 41],
    "forest_decor0_part1": [58, 50],
    "forest_decor1_part0": [138, 142],
    "forest_decor1_part1": [66, 31],
    "citadel_decor1_part0": [121, 135],
    "citadel_decor1_part1": [60, 94],
    "citadel_decor2_part0": [109, 68],
    "citadel_decor2_part1": [88, 119]
 })
 property bool atmosphereLow: false
 property int atmosphereSlow: 0
 property int atmosphereFast: 0
 readonly property bool economical: reducedEffects || atmosphereLow
 // Continuous wall-time clock for atmosphere; independent of combat hit-stop and quality tier.
 property real atmosphereClock: 0
 function atmosphereDelta(dt) {
    return Bounds.larger(0, Bounds.smaller(0.05, dt))
 }
 function isInView(x, y, w, h, cameraX, cameraY, margin) {
    return x+cameraX+w>-margin && x+cameraX<1000+margin && y+cameraY+h>-margin && y+cameraY<600+margin
 }

 // Camera progress is clamped once; each physical layer travels a different distance.
 // Keeping the layer wider than the viewport avoids the empty edges of raw camera*factor.
 function parallaxProgress(camera, worldWidth, viewportWidth) {
    return Bounds.larger(0, Bounds.smaller(1, (camera || 0) / Bounds.larger(1, (worldWidth || viewportWidth) - viewportWidth)))
 }
 function parallaxOffset(progress, layerWidth, viewportWidth) {
    return -Bounds.larger(0, layerWidth - viewportWidth) * Bounds.larger(0, Bounds.smaller(1, progress))
 }

 function wrapOffset(value, period) {
    return ((value % period) + period) % period
 }
 function resetScenery() {
    var spots = s.level===1 ? [460,780,1050,1760,2180,2830,3500,4050,4920,5480] : s.level===2 ? [440,850,1120,1900,2490,3170,3810,4850,5560,6320] : s.level===3 ? [530,870,1140,1950,2630,3340,4090,5080,5870,6680,7350] : [410,1020,2560]
    var list=[]
    if (s.session) for (var i=0;i<spots.length;++i) {
        var x=spots[i], valid=false
        for(var j=0;j<geometrySpans.length;++j) {
            var span=geometrySpans[j]
            if(x-35>span.start && x+35<span.end){valid=true;break}
        }
        if(valid)list.push({x:x, kind:i%2===0?"crate":"barrel"})
    }
    breakables=list
    rebuildScenery()
    broken=({})
    lastDecorStrike=-1
 }
 function rebuildScenery() {
    var result = []
    if (!s.session || s.level === 4) {
        groundScenery = result
        return
    }
    var spacing = 96
    var objects = s.objects || []
    var end = s.worldWidth || 0
    for (var i = 0; 160 + i * spacing < end - 110; ++i) {
        var x = 160 + i * spacing + (i * 37 % 49) - 24
        var lamp = i % 10 === 3
        var pool = sceneryPools[s.background] || sceneryPools.outskirts
        var name = pool[(i * 5 + Math.floor(i / 8) + s.level) % pool.length]
        var assetSize = groundSizes[name] || [224, 125]
        var smallRock = name === "outskirts_decor2_part0" || name === "outskirts_decor2_part1"
        var target = smallRock ? 34 + i % 19 : 58 + (i * 29 % 52)
        var width = lamp ? 75 : Bounds.smaller(assetSize[0], target)
        var height = lamp ? 145 : width * assetSize[1] / assetSize[0]
        var previous = result[result.length - 1]
        var clear = !previous || x - previous.x >= (width + previous.w) / 2 + 3
        for (var j = 0; j < objects.length; ++j) {
            var obj = objects[j]
            if ((obj.feet || 500) > 490 && Math.abs(obj.x - x) < width / 2 + 46) {
                clear = false
                break
            }
        }
        for (var k = 0; clear && k < breakables.length; ++k) {
            if (Math.abs(breakables[k].x - x) < width / 2 + 28)
                clear = false
        }
        if (Math.abs(x - s.residentX) < width/2 + 43) clear = false
        if (clear)
            result.push({ x: x, w: width, h: height, name: name, lamp: lamp, flip: !lamp && i % 3 === 1 })
    }
    groundScenery = result
 }
 function updateScenery() {
    if(!s || !s.session || s.page>=0 || s.scene || s.traveling || s.inventory || !s.alive || !s.attacking || !(s.attackProgress>=0.46))return
    var seq=s.attackSequence
    if(seq===undefined || seq===lastDecorStrike)return
    lastDecorStrike=seq
    if(s.feet<455 || s.feet>520)return
    var reach=s.skill===1?130:s.skill===2?190:s.skill===4?115:80
    var left=s.spin?s.px-(s.spinRadius||125):s.attackRight?s.px:s.px-reach
    var right=s.spin?s.px+(s.spinRadius||125):s.attackRight?s.px+reach:s.px
    var result=null
    for(var i=0;i<breakables.length;++i) {
        if(broken[i])continue
        var x=breakables[i].x
        if(left<x+19 && right>x-19) {
            if(result===null){result=({});for(var k in broken)result[k]=broken[k]}
            result[i]=true
        }
    }
    if(result!==null){broken=result; game.BreakCue()}
 }
 property int sceneryPage: -99
 property real decorClock: Math.floor(animTime*(reducedEffects?15:30))/(reducedEffects?15:30)
 property real lightClock: decorClock
 property var heroLocalLight: null
 function surface(worldX, feetY) {
    if (!isFinite(worldX) || !isFinite(feetY) || feetY>502) return null
    var found = null
    var platforms = geometryPlatforms
    for (var i=0; i<platforms.length; ++i) {
        var p = platforms[i]
        if (worldX >= p.x && worldX <= p.x+p.width && p.y >= feetY-2 && (!found || p.y<found.y))
            found = {left:p.x, right:p.x+p.width, y:p.y}
    }
    if (!found) {
        var spans = geometrySpans
        for (var j=0; j<spans.length; ++j) {
            var span = spans[j]
            if (worldX>=span.start && worldX<=span.end) { found={left:span.start,right:span.end,y:500}; break }
        }
    }
    return found
 }
 function pulse(seed) { return 0.84+0.09*Math.sin(lightClock*6.1+seed)+0.05*Math.sin(lightClock*13.7+seed*1.3) }
 function heroLight() {
    if (!detailedLighting || !s.alive) return null
    var best = null
    var px = s.px, py = s.feet-50
    function consider(x,y,r,tone) {
        var dx=px-x, dy=py-y
        var power=Bounds.larger(0,1-Math.sqrt(dx*dx+dy*dy)/r)
        if (power>0 && (!best || power>best.power)) best={power:power,tone:tone}
    }
    var objects=s.objects || []
    for (var i=0; i<objects.length; ++i) {
        var o=objects[i]
        if (o.sprite==="checkpoint" || o.sprite==="checkpoint_active") consider(o.x,(o.feet||500)-40,195,s.level===2?"cold":"warm")
    }
    for (var j = 0; j < groundScenery.length; ++j) {
        var prop = groundScenery[j]
        if (prop.lamp && Math.abs(prop.x - px) < 210)
            consider(prop.x + 15, 405, 155, "warm")
    }
    var platforms=geometryPlatforms
    for (var k=6;k<platforms.length;++k) {
        if (k%3===0) consider(platforms[k].x+platforms[k].width*.20+9,platforms[k].y-45,135,s.level===2?"cold":"warm")
    }
    return best
 }
 onLightClockChanged: heroLocalLight=heroLight()
 onDetailedLightingChanged: heroLocalLight=heroLight()
 property string attackLightTone: s.parrying || s.counterReady ? "cold" : s.skill===1 ? "warm" : s.skill===2 ? "violet" : s.skill===3 || s.spin ? "blood" : s.skill===4 ? "gold" : (s.weaponId===10 ? "warm" : s.weaponId===13 ? "blood" : s.weaponId===7 ? "gold" : "silver")
 property real attackLightPower: combatFx && s.alive ? (s.parrying ? 0.78 : s.attacking ? Bounds.larger(0,Math.sin(Math.PI*Bounds.larger(0,Bounds.smaller(1,s.attackProgress||0)))) : (s.exceed||0)*0.13) : 0
 component HeroAtlas: Item {
    id: atlas
    property string assetRoot: ""
    property string spritePose: "idle"
    property int spriteFrame: 0
    property bool mirror: false
    property var movementRows: ["idle","run","run_extra","jump","roll","hurt","land","heal","rest","down"]
    property var combatRows: ["attack","slash2","slash3","spin","crescent","pierce","launcher","counter","parry","airslash"]
    property int combatRow: combatRows.indexOf(spritePose)
    property int moveRow: Bounds.larger(0,movementRows.indexOf(spritePose === "run" && spriteFrame >= 8 ? "run_extra" : spritePose))
    property int cell: spritePose === "run" ? Bounds.larger(0,Bounds.smaller(11,spriteFrame))%8 : Bounds.larger(0,Bounds.smaller(7,spriteFrame))
    clip: true
    Item {
        anchors.fill: parent
        transform: Scale { origin.x: atlas.width/2; origin.y: atlas.height/2; xScale: atlas.mirror ? -1 : 1 }
        SharpImage {
            visible: atlas.combatRow < 0
            anchors.fill: parent
            columns: 8; rows: 10
            frameIndex: atlas.moveRow * columns + atlas.cell
            source: atlas.assetRoot+"movement.png"
            sharpness: 0.88
        }
        SharpImage {
            visible: atlas.combatRow >= 0
            anchors.fill: parent
            columns: 8; rows: 10
            frameIndex: Bounds.larger(0,atlas.combatRow) * columns + atlas.cell
            source: atlas.assetRoot+"combat.png"
            sharpness: 0.88
        }
    }
 }
 component FxAtlas: Item {
    id: sheet
    property string art: ""
    property bool asyncLoad: false
    property int frameIndex: 0
    property int columns: 4
    property int rows: 2
    property bool mirror: false
    property real fitAspect: 0
    property real cellWidth: fitAspect>0 ? Bounds.smaller(width,height*fitAspect) : width
    property real cellHeight: fitAspect>0 ? Bounds.smaller(height,width/fitAspect) : height
    Item {
        id: viewport
        width: sheet.cellWidth; height: sheet.cellHeight
        anchors.centerIn: parent; clip: true
        transform: Scale { origin.x: viewport.width/2; xScale: sheet.mirror ? -1 : 1 }
        Image {
            source: sheet.art; smooth: true; cache: true; asynchronous: sheet.asyncLoad
            x: -(sheet.frameIndex%sheet.columns)*parent.width
            y: -Math.floor(sheet.frameIndex/sheet.columns)*parent.height
            width: parent.width*sheet.columns; height: parent.height*sheet.rows
            fillMode: Image.Stretch
        }
    }
 }
 component GroundShadow: Image {
    anchors.horizontalCenter: parent.horizontalCenter
    width: parent.width * 1.18
    height: Bounds.smaller(13, width * 0.17)
    y: parent.height - height * 0.34
    source: win.lightArt + "contact.png"
    opacity: 0.88
 }
 component SurfacePatch: Item {
    id: patch
    required property var sceneWindow
    property bool drawPatch: false
    property bool shadow: false
    property real worldX: 0
    property real footY: 500
    property real parentX: 0
    property real parentY: 0
    property real radius: 65
    property real strength: 1
    property string tone: "warm"
    property var surface: drawPatch && worldX-sceneWindow.s.camera+radius>=0 && worldX-sceneWindow.s.camera-radius<=1000 ? sceneWindow.surface(worldX,footY) : null
    property real edge: surface ? Bounds.larger(surface.left,worldX-radius) : worldX
    property real endEdge: surface ? Bounds.smaller(surface.right,worldX+radius) : worldX
    property real distance: surface ? Bounds.larger(0,surface.y-footY) : 999
    x: edge-sceneWindow.s.camera-parentX
    y: (surface ? surface.y : 500)-parentY-(shadow ? height*.52 : 0)
    width: Bounds.larger(0,endEdge-edge); height: shadow ? 16 : 32
    visible: drawPatch && !!surface && width>0 && distance<245 && strength>0.01 && y+parentY-(sceneWindow.s.cameraY||0)+height>=0 && y+parentY-(sceneWindow.s.cameraY||0)<600
    opacity: Bounds.larger(0,Bounds.smaller(1,strength*(1-distance/245)))
    clip: true
    Image {
        x: patch.worldX-patch.radius-patch.edge; y: 0
        width: patch.radius*2; height: parent.height
        source: patch.sceneWindow.lightArt+(patch.shadow?"contact.png":"pool_"+patch.tone+".png")
        fillMode: Image.Stretch; smooth: true; cache: true
    }
 }
 property bool autoReduced: false
 property int slowSamples: 0
 property int fastSamples: 0
 function weaponTrail(frame) {
    var id = s.weaponId || 0
    var style = id === 10 ? "ember" : id === 13 ? "blood" : id === 7 ? "royal" : id === 1 ? "survivor" : ""
    return style.length ? ascensionArt+style+frame+".png" : artBase+"fx/f"+frame+".png"
 }
 property string envArt: base + "env135/"
 property string envTone: s.level===2 ? "cold" : s.level===3 ? "blood" : s.level===4 ? "violet" : "warm"
 function envScene(name, suffix) {
    if (["outskirts","cathedral","forest","citadel"].indexOf(name) < 0) name = "outskirts"
    return ((name === "cathedral" || name === "forest") ? envArt : artBase) + "scenes/" + name + "_" + suffix + ".png"
 }
 function envTerrain(name, suffix) {
    if (["outskirts","cathedral","forest","citadel"].indexOf(name) < 0) name = "outskirts"
    return ((name === "cathedral" || name === "forest") ? envArt : artBase) + "terrain/" + name + "_" + suffix + ".png"
 }
 function enemySet(entry, level, phase) {
    if (entry.boss) return phase === 2 ? "king_abyss" : "king"
    if (entry.rank === 2) return level === 1 ? "warden" : level === 2 ? "abyssal_knight" : "thornheart_guardian"
    if (entry.rank === 1) return level === 2 ? "inquisitor" : level === 3 ? "thornblade" : ""
    if (entry.sprite === "hound" || entry.sprite === "scarlet_spider") return entry.sprite === "hound" ? "hound" : "spider"
    if (entry.sprite === "wanderer" || entry.sprite === "priest") return entry.sprite
    if (entry.sprite === "forest_apostate") return "apostate"
    return ""
 }
 function combatFrame(prefix, frame) { return combatArt + prefix + (frame < 10 ? "0" : "") + frame + ".png" }
 property bool combatFx: gameplayActive && s.effects
 property int effectQuality: game.initialQuality
 property bool fastWorldMode: game.initialFastWorld
 readonly property bool worldLayer: fastWorldMode && gameplayActive && stage.scale*Screen.devicePixelRatio>1.15
 readonly property bool compactFx: reducedEffects && stage.scale*Screen.devicePixelRatio<=1.8
 function fxAtlas(name) { return base+(compactFx?"performance159/":"performance156/")+name+".png" }
 readonly property bool highEffects: effectQuality === 2
 property real animationPending: 0
 property string chargeLight: (s.exceed||0) >= 3 ? "crimson" : (s.exceed||0) === 2 ? "amber" : "gold"
 function applyScreen() { if(s.mode) win.showFullScreen(); else {win.showNormal();win.width=Bounds.smaller(s.width,Screen.desktopAvailableWidth);win.height=Bounds.smaller(s.height,Screen.desktopAvailableHeight-60)} }
 Component.onCompleted: {handleState(); applyScreen(); keys.forceActiveFocus()}
 property bool gameplayActive: s.session && s.page < 0 && !s.scene && !s.inventory && !s.traveling
 onGameplayActiveChanged: if (gameplayActive) Qt.callLater(function() { keys.forceActiveFocus() })
 onActiveChanged: {
     if (!active) game.ClearKeys()
     else keys.forceActiveFocus()
 }
 FrameAnimation {
    running: win.active && (win.gameplayActive || (s.scene > 0 && s.fpsCounter))
    onRunningChanged: win.animationPending = 0
    onTriggered: {
        if (win.gameplayActive && s.effects)
            win.atmosphereClock += win.atmosphereDelta(frameTime)
        if (win.gameplayActive && !s.residentLine && !(s.alive && s.hitStopping)) {


            win.animationPending += Bounds.smaller(0.10,Bounds.larger(0,frameTime))
            var ticks = Math.floor((win.animationPending+0.0000001)*60)
            if (ticks > 0) {
                win.animTime += ticks/60
                win.animationPending = Bounds.larger(0,win.animationPending-ticks/60)
            }
        }
    }
 }
 Connections {
    target: game
    function onChanged() { win.handleState() }
    function onPerformanceSample(measuredFps, averageMs, maxMs) {
        win.fps=measuredFps
        if (win.gameplayActive && s.effects) {
            win.atmosphereSlow = measuredFps < 55 ? win.atmosphereSlow+1 : 0
            win.atmosphereFast = measuredFps >= 59 ? win.atmosphereFast+1 : 0
            if (win.atmosphereSlow >= 2) win.atmosphereLow = true
            if (win.atmosphereFast >= 12) win.atmosphereLow = false
        } else {
            win.atmosphereSlow = 0
            win.atmosphereFast = 0
        }
        if (win.gameplayActive && win.effectQuality === 1) {
            win.slowSamples = win.fps < 55 ? win.slowSamples+1 : 0
            win.fastSamples = win.fps >= 59 ? win.fastSamples+1 : 0
            if (win.slowSamples >= 1) win.autoReduced = true
            if (win.fastSamples >= 12) win.autoReduced = false
        } else { win.slowSamples=0; win.fastSamples=0 }
    }
 }
 component GoldButton: Button {
    id: goldButton
    focusPolicy: Qt.NoFocus; hoverEnabled: true
    font.pixelSize: 17; implicitWidth: 290; implicitHeight: 43
    contentItem: Text {
        text: goldButton.text; color: !goldButton.enabled ? "#756c69" : goldButton.hovered ? "#fff0c9" : "#e6cfab"
        font: goldButton.font; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
    background: Rectangle {
        radius: 3; border.color: !goldButton.enabled ? "#42383b" : goldButton.hovered ? "#e2b779" : "#92704c"
        gradient: Gradient {
            GradientStop { position: 0; color: goldButton.down ? "#302129" : goldButton.hovered ? "#65432e" : "#30262c" }
            GradientStop { position: 1; color: "#16141b" }
        }
        Rectangle { anchors.fill: parent; anchors.margins: 4; color: "transparent"; border.color: "#4e3c36"; radius: 2 }
    }
 }
 component GothicPanel: Rectangle {
    color: "#ed17141c"; border.color: "#91724f"; radius: 5
    Rectangle { anchors.fill: parent; anchors.margins: 5; color: "transparent"; border.color: "#493944"; radius: 3 }
    Rectangle { x: 13; y: 0; width: 35; height: 2; color: "#d0a46d" }
    Rectangle { anchors.right: parent.right; anchors.rightMargin: 13; y: 0; width: 35; height: 2; color: "#d0a46d" }
 }
 component Meter: Rectangle {
    id: meter
    property real fraction: 0
    property color topColor: "#cb6558"
    property color bottomColor: "#721c34"
    property string legend: ""
    color: "#241b26"; border.color: "#665047"; radius: 2; clip: true
    Rectangle { x: 1; y: 1; height: Bounds.larger(0,parent.height-2); width: Bounds.larger(0,parent.width-2)*Bounds.larger(0,Bounds.smaller(1,meter.fraction)); radius: 1
        gradient: Gradient { GradientStop {position:0;color:meter.topColor} GradientStop {position:1;color:meter.bottomColor} }
        Behavior on width { enabled: !win.reducedEffects; NumberAnimation {duration: 110} }
    }
    Text { anchors.centerIn: parent; text: meter.legend; color: "#fff1dc"; font.pixelSize: 10; style: Text.Outline; styleColor: "#231a21" }
 }
 component VolumeControl: Slider {
    id: volumeControl; from: 0; to: 100; stepSize: 5; snapMode: Slider.SnapAlways; focusPolicy: Qt.NoFocus
    implicitWidth: 240; implicitHeight: 29
    background: Rectangle { x: volumeControl.leftPadding; y: volumeControl.topPadding+(volumeControl.availableHeight-height)/2; width: volumeControl.availableWidth; height: 6; radius: 3; color: "#463641"
        Rectangle { width: volumeControl.visualPosition*parent.width; height: parent.height; radius: 3; color: "#b58c58" }
    }
    handle: Rectangle { x: volumeControl.leftPadding+volumeControl.visualPosition*(volumeControl.availableWidth-width); y: volumeControl.topPadding+(volumeControl.availableHeight-height)/2; width: 16; height: 16; rotation: 45; color: volumeControl.pressed?"#ffe0a5":"#bf9b67"; border.color: "#f3d7a3"; radius: 2 }
 }
 property var regionTitles: ["", win.translate("ASHEN OUTSKIRTS"), win.translate("SUNKEN CATHEDRAL"), win.translate("BLOODTHORN FOREST"), win.translate("CITADEL OF THE FALLEN")]
 component SettingRow: Row {
    spacing: 18
    property string caption: ""
    property alias controls: holder.data
    Text { width: 205; height: 38; verticalAlignment: Text.AlignVCenter; text: parent.caption; color: "#ddc7a3"; font.pixelSize: 17 }
    Item { id: holder; width: 310; height: 38 }
 }
 component SettingChoice: ComboBox {
    width: 310; height: 38; font.pixelSize: 16; focusPolicy: Qt.NoFocus
    palette.button: "#29232c"; palette.buttonText: "#ead4aa"; palette.base: "#211b25"; palette.text: "#ead4aa"; palette.highlight: "#725333"; palette.highlightedText: "#fff0d5"
 }
 function choose(row, current, desired) {
    for (var k = current; k < desired; ++k) game.Cycle(row, 1)
    for (var j = current; j > desired; --j) game.Cycle(row, -1)
    keys.forceActiveFocus()
 }
 function resolutionIndex() {
    var values = [1280,1600,1920,2560,3840]
    return Bounds.larger(0, values.indexOf(s.width))
 }
 Item {id: keys; anchors.fill:parent; focus:true; Keys.priority: Keys.BeforeItem; Keys.onPressed: event=>{if(win.splash){if(!event.isAutoRepeat)win.skipIntro();event.accepted=true;return}if(win.pendingLaunch){event.accepted=true;return}if(event.key===Qt.Key_F11&&!event.isAutoRepeat){if(win.visibility===Window.FullScreen)win.showNormal();else win.showFullScreen()}else if (!event.isAutoRepeat || event.key === Qt.Key_Up || event.key === Qt.Key_Down) game.Key(event.key,true,event.isAutoRepeat);event.accepted=true}; Keys.onReleased: event=>{if(!event.isAutoRepeat) game.Key(event.key,false,false);event.accepted=true}
 Item { id: stage; width:1000;height:600; anchors.centerIn:parent; scale:Bounds.smaller(keys.width/width,keys.height/height); clip:true
 readonly property real parallaxProgress: win.parallaxProgress(s.camera, s.worldWidth, width)
 // The painted panorama also provides the coordinate system for the fires.
 SharpImage {
    id: panorama
    visible: s.page<0 && !s.scene
    width: s.level===4?2600:3500; height: 770
    x: win.parallaxOffset(stage.parallaxProgress, width, stage.width)
    // Expose the candle reflections above the floor. As the camera climbs,
    // restore the lower margin before the floor leaves the 600 px viewport.
    readonly property real climb: Bounds.larger(0, -(win.s.cameraY || 0))
    y: -170 + Bounds.smaller(165, climb * 0.38)
       - (win.s.level === 2 ? Bounds.larger(0, 76 - climb * 0.4) : 0)
    source: win.hdArt+win.s.background+".png"
    sharpness: 0.42
 }
 LivingSky {
    anchors.fill: parent
    visible: panorama.visible && win.s.effects
    seconds: win.atmosphereClock
    background: win.s.background
    horizon: panorama
    artwork: panorama.texture
    assets: win.base
    economical: win.economical
 }
 // Both scenery strips have transparent padding below the ruins. Bury the
 // padding behind the floor and follow its vertical position during jumps.
 Image {
    id: parallaxMid
    visible: panorama.visible && win.s.level !== 4
    width: win.s.level===4 ? 3200 : 4200
    height: 330
    x: win.parallaxOffset(stage.parallaxProgress, width, stage.width)
    y: 500 + 68 - height - (win.s.cameraY || 0)
    source: visible ? win.parallaxArt+win.s.background+"_mid.png" : ""
    asynchronous: true
    smooth: true
    opacity: 0.72
 }
 Image {
    anchors.fill: parent
    visible: win.detailedLighting
    readonly property real layerTime: visible && win.s.effects ? win.atmosphereClock : 0
    opacity: (win.s.level===2 ? 0.07 : 0.14) *
             (1 + 0.21*Math.sin(layerTime*0.81) + 0.09*Math.sin(layerTime*1.73))
    source: win.lightArt+"ambient_"+s.background+".png"
    fillMode: Image.Stretch; smooth: true; cache: true
 }

 // Ground scenery now lives inside verticalWorld and moves with world coordinates.
 // The far panorama and atmospheric layers keep independent parallax motion.
 Item {
    id: haze
    anchors.fill: parent
    visible: panorama.visible && s.effects
    property real scroll:win.wrapOffset((s.camera||0)*0.28-win.atmosphereClock*21,1024)
    Repeater {
        model:haze.visible ? (win.reducedEffects ? 2 : 3) : 0
        delegate: Image {
            required property int index
            x:index*1024-haze.scroll
            visible: x+width>0 && x<1000
            y:245+Bounds.larger(0,Bounds.smaller(115,-(s.cameraY||0)*0.25))+6*Math.sin(win.atmosphereClock*0.35)
            width:1024; height:250
            source:win.depthArt+s.background+"_haze.png"
            opacity:s.level===2?0.10:(s.level===3?0.20:0.24)
            smooth:true; cache:true
        }
    }
 }
 Image {
    id: parallaxNear
    visible: panorama.visible && win.s.level !== 4
    width: win.s.level===4 ? 3900 : 5000
    // The upper half contains detached branches or truncated column capitals.
    sourceClipRect: Qt.rect(0, 240, win.s.level===4 ? 3120 : 4000, 240)
    height: 300
    x: win.parallaxOffset(stage.parallaxProgress, width, stage.width)
    y: 500 + 56 - height - (win.s.cameraY || 0)
    source: visible ? win.parallaxArt+win.s.background+"_near.png" : ""
    asynchronous: true
    smooth: true
    opacity: 0.82
 }
 Image {
    id: distantDust
    visible: panorama.visible && s.effects
    property real sceneTime: visible ? win.atmosphereClock : 0
    property real wind: s.level===2 ? 7 : s.level===3 ? -10 : s.level===4 ? 11 : 14
    property real fall: s.level===2 ? 17 : s.level===3 ? 22 : s.level===4 ? 19 : 18
    x: -win.wrapOffset((s.camera||0)*0.18-sceneTime*wind+6*Math.sin(sceneTime*0.34),1024)
    y: -win.wrapOffset(-(sceneTime*fall)+3*Math.sin(sceneTime*0.5),640)
    width: 2048; height: 1280
    source: win.sceneArt+s.background+"_far.png"
    fillMode: Image.Tile
    horizontalAlignment: Image.AlignLeft; verticalAlignment: Image.AlignTop
    smooth: true; cache: true; opacity: 1.0
 }

 Item {
    id: worldViewport
    width:1000; height:600
    clip: win.worldLayer
    layer.enabled: win.worldLayer
    layer.textureSize: Qt.size(Math.ceil(width*stage.scale*Screen.devicePixelRatio),
                              Math.ceil(height*stage.scale*Screen.devicePixelRatio))
    layer.smooth: true
 Item {
    id: verticalWorld
    width: 1000; height: 600; y: -(s.cameraY || 0); visible: s.page < 0 && !s.scene
    transform: Translate { x: win.combatFx ? (s.shakeX||0) : 0; y: win.combatFx ? (s.shakeY||0) : 0 }
 Item {
    id: terrainFloor
    x: 0; y: 500; width: 1000; height: 100; clip: true

    property var spans: geometrySpans
    Repeater {
        model: (terrainFloor.spans).length
        delegate: Item {
            required property int index; property var entry: (terrainFloor.spans)[index]
            property real worldLeft: Bounds.larger(entry.start, s.camera)
            property real worldRight: Bounds.smaller(entry.end, s.camera + 1000)
            x: worldLeft - s.camera; width: Bounds.larger(0, worldRight - worldLeft)
            height: 100; clip: true; visible: width > 0
            Image {
                x: -((parent.worldLeft % 512 + 512) % 512)
                width: 1536; height: 100
                source: win.envTerrain(s.background, "floor")
                fillMode: Image.Tile; smooth: false
            }
        }
    }
}
 Item {
    visible: win.combatFx
    x: 0; y: 295; width: 1000; height: 205; clip: true
    Repeater {
        model: win.combatFx ? (win.highEffects ? 2 : win.reducedEffects ? 0 : 1) : 0
        delegate: Image {
            required property int index
            x: ((index * 347 + win.decorClock * (9 + index * 2) - s.camera * 0.27) % 1600 + 1600) % 1600 - 540
            y: 25 + index * 23; width: 620; height: 100
            source: win.envArt+"fx/mist_"+win.envTone+".png"; opacity: s.level === 2 ? 0.09 : 0.14; smooth: true
        }
    }
 }
 // QT.16.6.2: trap pits are visually suppressed for a cleaner route.
 Repeater { model: 0; delegate: Item {} }
 Repeater { model: 0; delegate: Item {} }

 Repeater {
    model: win.groundScenery
    delegate: Item {
        id: sceneryLayer
        required property var modelData
        required property int index
        property real worldX: modelData.x
        width: modelData.w
        height: modelData.h
        x: worldX - s.camera - width / 2
        y: 500 - height
        property bool prefetch: x + width > -300 && x < 1300
        visible: x + width > 0 && x < 1000 && y + verticalWorld.y < 600
        GroundShadow { width: sceneryLayer.modelData.lamp ? 48 : parent.width }
        SharpImage {
            anchors.fill: parent
            anchors.topMargin: 5
            anchors.bottomMargin: -5
            source: !sceneryLayer.prefetch ? "" : sceneryLayer.modelData.lamp
                ? win.artBase + "props/" + s.background + "_lamp.png"
                : win.groundArt + sceneryLayer.modelData.name + ".png"
            asynchronous: !sceneryLayer.visible
            transform: Scale { origin.x: sceneryLayer.width / 2; xScale: sceneryLayer.modelData.flip ? -1 : 1 }
        }
        Image {
            visible: win.combatFx && !win.reducedEffects && sceneryLayer.visible
                && sceneryLayer.modelData.lamp
            width: 150
            height: 150
            x: parent.width * 0.79 - width / 2
            y: parent.height * 0.33 - height / 2
            source: win.lightArt + "halo_warm.png"
            opacity: visible ? 0.50 * win.pulse(sceneryLayer.index) : 0
            smooth: true
        }
    }
 }

 Repeater {
    model: win.geometryPlatforms.length
    delegate: Item {
        id: gallery
        required property int index
        property var entry: win.geometryPlatforms[index] || ({x:0,y:500,width:0,style:0})
        x: entry.x-s.camera; y: entry.y; width: entry.width; height: Bounds.larger(35,500-entry.y)
        property bool prefetch: x+width> -520 && x<1520
        visible: x+width>0 && x<1000 && y+height+verticalWorld.y>0 && y+verticalWorld.y<600

        SharpImage {
            anchors.fill: parent
            source: gallery.prefetch?win.base+"performance156/"+s.background+"_"+gallery.index+".png":""
            asynchronous: !gallery.visible
            sharpness: 0.95
        }
        // Root decks have a flattened 54-pixel cap. Use the matching 512 px
        // forest masonry at its original aspect ratio above the timber supports.
        SharpImage {
            visible: gallery.entry.style === 2
            width: gallery.width
            height: 36
            source: visible ? win.envTerrain("forest", "floor") : ""
            sourceClipRect: Qt.rect(0, 0, 512, 72)
            transform: Scale { origin.x: gallery.width / 2; xScale: gallery.index % 2 ? -1 : 1 }
        }

        Image {
            visible: gallery.index>=4 && gallery.index%2===0
            x: 7; y: -23; width: parent.width-14; height: 24
            source: win.levelArt+s.background+"_rail.png"
            fillMode: Image.Stretch; opacity: 0.69; smooth:true; z:-1
        }
        Image {
            visible: gallery.index>=4 && gallery.index%3!==1
            x: parent.width-42; y: 25; width: 36; height: 67
            source: win.artBase+"props/"+s.background+"_banner.png"
            fillMode: Image.PreserveAspectFit; opacity: .85
            transform: Rotation { origin.x: 18; origin.y: 2; angle: win.combatFx && !win.reducedEffects && gallery.visible ? Math.sin(win.decorClock*1.6+gallery.index)*2 : 0 }
        }
        SurfacePatch {
            sceneWindow: win
            drawPatch: win.detailedLighting && gallery.visible && gallery.index>=6 && gallery.index%3===0
            worldX: gallery.entry.x+gallery.width*.20+9; footY: gallery.entry.y
            parentX: gallery.x; parentY: gallery.y
            radius: 73; strength: drawPatch ? .58*win.pulse(gallery.index) : 0; tone: s.level===2?"cold":"warm"
        }
        Image {
            visible: gallery.visible && gallery.index>=6 && gallery.index%3===0
            x: parent.width*.2-20; y: -74; width: 40; height: 76
            source: win.artBase+"props/"+s.background+"_lamp.png"
            fillMode: Image.PreserveAspectFit; smooth: true; cache: true
        }
        Image {
            visible: win.detailedLighting && gallery.visible && gallery.index>=6 && gallery.index%3===0
            x: parent.width*.2+9-63; y: -113; width: 126; height: 126
            source: win.lightArt+"halo_"+(s.level===2?"cold":"warm")+".png"
            opacity: visible ? .61*win.pulse(gallery.index) : 0; smooth: true; cache: true
        }
    }
 }

 Repeater {
    model: win.breakables.length
    delegate: Item {
        id: breakable
        required property int index
        property var entry: win.breakables[index] || ({x:-1000,kind:"crate"})
        property bool destroyed: !!win.broken[index]
        property real burstStart: -1
        onDestroyedChanged: burstStart = destroyed ? win.animTime : -1
        property real burstAge: destroyed && burstStart>=0 && visible && win.combatFx && !win.reducedEffects ? Bounds.larger(0,win.animTime-burstStart) : 1
        x: entry.x-s.camera-width/2; y:500-height
        width:48; height:38
        visible: x+width> -90 && x<1090 && y+verticalWorld.y<620 && y+height+verticalWorld.y> -50
        GroundShadow {}
        SharpImage {
            readonly property string sprite: breakable.entry.kind + (breakable.destroyed ? "_debris" : "")
            readonly property var dimensions: win.groundSizes[sprite]
            readonly property real ratio: Bounds.smaller(parent.width / dimensions[0], parent.height / dimensions[1])
            width: dimensions[0] * ratio
            height: dimensions[1] * ratio
            anchors.horizontalCenter: parent.horizontalCenter
            y: parent.height - height + (sprite === "barrel_debris" ? 14 : 5)
            source: win.groundArt + sprite + ".png"
        }
        Image {
            visible: breakable.burstAge<0.55
            property real p: Bounds.smaller(1,breakable.burstAge/0.55)
            width: 75+65*p; height:45+20*p
            x:(parent.width-width)/2; y:parent.height-height-p*15
            source:win.depthArt+"break_dust.png"
            opacity:visible?(1-p)*Bounds.smaller(1,p*8)*0.85:0
            smooth:true; cache:true
        }
        Repeater {
            model: breakable.burstAge<0.45 && win.highEffects ? 6 : 0
            delegate: Rectangle {
                required property int index
                property real p: Bounds.smaller(1,breakable.burstAge/0.45)
                width:3+index%3; height:2+index%2
                color:index%2?"#946b45":"#bb9668"
                x:breakable.width/2+(index-2.5)*p*24
                y:breakable.height-13-Math.sin(Math.PI*p)*(22+index*3)
                rotation:index*63+p*170
                opacity:1-p
            }
        }
    }
 }
 Repeater {
    model: s.objects.length
    delegate: Item {
        id: prop
        required property int index
        property var entry: s.objects[index]
        property string kind: entry ? (entry.sprite || "") : ""
        property bool fire: kind === "checkpoint" || kind === "checkpoint_active"
        property bool chest: kind === "chest" || kind === "secret_chest"
        // Compensate for the translucent rows below each solid footprint.
        readonly property real inset: kind==="note" ? 9 : chest ? 7 : 6
        readonly property bool coldFire: fire && win.s.level===2
        width: 86; height: 96
        x: (entry ? entry.x : 0)-s.camera-width/2; y: (entry ? (entry.feet||500) : 500)-height
        visible: !!entry && x+width>0 && x<1000 && (!entry.secret || (Math.abs(entry.x-s.px)<220 && Math.abs(entry.feet-s.feet)<150))
        SurfacePatch {
            sceneWindow: win
            drawPatch: win.combatFx && !win.reducedEffects && prop.visible && prop.fire
            worldX: prop.entry ? prop.entry.x : 0; footY: prop.entry ? (prop.entry.feet||500) : 500
            parentX: prop.x; parentY: prop.y
            radius: 110; strength: drawPatch ? .83*win.pulse(prop.index) : 0
            tone: prop.coldFire ? "cold" : "warm"
        }
        Image {
            visible: win.combatFx && prop.visible && (prop.fire || (!win.reducedEffects && (prop.chest || prop.kind==="potion" || prop.kind==="loot")))
            anchors.horizontalCenter: parent.horizontalCenter; y: parent.height-height/2-(prop.fire?41:25)
            width: prop.fire ? 220 : 86; height: width
            source: win.lightArt+"halo_"+(prop.coldFire || prop.kind==="secret_chest" ? "cold" : "warm")+".png"
            opacity: visible ? (prop.fire ? 0.55 : 0.36)*win.pulse(prop.index) : 0
            smooth: true; cache: true
        }
        GroundShadow { width: itemIcon.width * 1.15 }
        Item {
            id: itemIcon
            anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom
            anchors.bottomMargin: -prop.inset
            width: prop.fire ? 94 : prop.chest ? 64 : prop.kind==="potion" ? 30 : 54
            height: {
                var size = win.groundSizes[prop.kind] || [54, 54]
                return width * size[1] / size[0]
            }
            SharpImage {
                id: propArt
                anchors.fill: parent; visible: !campLight.visible
                source: prop.kind ? (prop.fire ? win.groundArt : win.hdArt)+prop.kind+".png" : ""
            }
            ShaderEffect {
                id: campLight
                anchors.fill: parent
                visible: prop.fire && (win.s.effects || prop.coldFire)
                         && GraphicsInfo.api !== GraphicsInfo.Software && status !== ShaderEffect.Error
                property var source: propArt.texture
                property real time: visible ? win.atmosphereClock + prop.index * 2.7 : 0
                property vector4d region: Qt.vector4d(0, 0, 1, 1)
                property vector2d pixelSize: Qt.vector2d(1, 1)
                property real campfire: 1
                property real cold: prop.coldFire ? 1 : 0
                fragmentShader: "paintedfire.frag.qsb"
            }
            Repeater {
                model: prop.fire && win.combatFx && prop.visible ? (win.highEffects ? 8 : 4) : 0
                delegate: Rectangle {
                    required property int index
                    property real life: (win.decorClock*(0.67+index*0.09)+index*0.24)%1
                    x: itemIcon.width/2 + Math.sin(life*6+index)*life*17
                    y: itemIcon.height*0.40-life*41; width: 2; height: 3; radius: 1
                    color: prop.coldFire ? (index%2 ? "#54b8ff" : "#c1faff") : (index%2 ? "#ffb254" : "#ffdc98")
                    opacity: (1-life)*0.85
                }
            }
        }
    }
 }

 Repeater {model: (s.enemies).length;delegate:Item {id: enemyVisual; required property int index; property var entry: (s.enemies)[index]; property real impactStart: -10; property bool hitNow: !!entry.hit; onHitNowChanged: { if (hitNow) impactStart = win.animTime }
    property int visualActor: entry.visualId === undefined ? -1 : entry.visualId
    onVisualActorChanged: impactStart = hitNow ? win.animTime : -10
    property bool prefetch: (entry.hp>0 || (entry.death||0)>0) && (entry.boss || (x+width > -480 && x < 1480 && y+height+verticalWorld.y > -300 && y+verticalWorld.y < 900))
    visible:(entry.hp>0 || (entry.death||0)>0) && x+width> -80 && x<1080 && y+height+verticalWorld.y > -90 && y+verticalWorld.y < 690; width:entry.boss?250:entry.rank===2?145:entry.rank===1?112:90;height:width;x:entry.x-s.camera-width/2;y:(entry.feet||500)-height-(entry.lift||0);
    SurfacePatch {
        sceneWindow: win
        drawPatch: win.combatFx && !win.reducedEffects && enemyVisual.visible && entry.hp>0
        worldX: entry.x; footY: (entry.feet||500)-(entry.lift||0)
        parentX: enemyVisual.x; parentY: enemyVisual.y
        radius: enemyVisual.width*.43+Bounds.smaller(15,(entry.lift||0)*.1)
        strength: .81; shadow: true
    }
    Image {
        visible: win.combatFx && win.reducedEffects && enemyVisual.visible && entry.hp>0 && !(entry.lift>0)
        anchors.horizontalCenter: parent.horizontalCenter; y: parent.height-7
        width: parent.width*.86; height: 14
        source: win.lightArt+"contact.png"; opacity: .68; smooth: true
    }
    Image {
        visible: win.combatFx && !win.reducedEffects && enemyVisual.visible && entry.windup && entry.hp>0
        anchors.horizontalCenter: parent.horizontalCenter
        y: parent.height-48; width: parent.width*1.5; height: 65
        source: win.fxBase+(entry.boss ? "crimson" : "amber")+".png"
        opacity: visible ? 0.35+0.2*Math.sin(win.decorClock*12) : 0
    }
    Image {
        visible: entry.boss && entry.hp > 0 && s.effects && s.bossPhase === 2
        anchors.horizontalCenter: parent.horizontalCenter; anchors.bottom: parent.bottom
        width: 220; height: 48; source: win.fxBase+"crimson.png"
        opacity: visible ? 0.55 + 0.20*Math.sin(win.decorClock*7) : 0
    }
    Loader {
        anchors.fill: parent
        active: enemyVisual.prefetch
        asynchronous: !enemyVisual.visible
        sourceComponent: Component {
            Item {
              Item {
                id: enemyBody
                property var entry: enemyVisual.entry
                property string artSet: win.enemySet(entry, s.level, s.bossVisualPhase||s.bossPhase)
                property int actorId: entry.visualId === undefined ? -1 : entry.visualId
                property bool aimRight: entry.facingRight === undefined ? entry.x <= s.px : entry.facingRight
                property string pose: entry.hp <= 0 ? "death" : entry.strike ? "attack" : entry.windup ? "windup" : entry.hit || (entry.stagger||0)>0 || (entry.lift||0)>0 ? "hurt" : entry.moving ? "walk" : "idle"
                property real poseStart: 0
                onPoseChanged: poseStart = win.animTime
                onActorIdChanged: poseStart = win.animTime
                Component.onCompleted: poseStart = win.animTime
                property real poseAge: enemyVisual.visible ? Bounds.larger(0,win.animTime-poseStart) : 0
                property real windupProgress: Bounds.larger(0,Bounds.smaller(1,entry.boss ? (s.bossCast||0) : 1-(entry.windupTime||0)/Bounds.larger(0.01,entry.windupDuration||0.32)))
                property real strikeProgress: Bounds.larger(0,Bounds.smaller(1,1-(entry.strikeTime||0)/(entry.boss?0.38:(entry.strikeDuration||0.24))))
                property real deathProgress: Bounds.larger(0,Bounds.smaller(1,1-(entry.death||0)/(entry.boss?1.2:0.65)))
                property real walkRate: entry.boss ? (s.bossPhase===2?23:18) : entry.sprite==="hound"||entry.sprite==="scarlet_spider" ? 25 : entry.evading?23:18
                property bool creature: artSet === "hound" || artSet === "spider"
                property int frame: !enemyVisual.visible ? 0 : pose === "death" ? Bounds.smaller(7,Math.floor(deathProgress*8)) : pose === "attack" ? Bounds.smaller(7,Math.floor(strikeProgress*8)) : pose === "windup" ? Bounds.smaller(7,Math.floor(windupProgress*8)) : pose === "hurt" ? Bounds.smaller(7,Math.floor(poseAge*25)) : Math.floor(poseAge*(pose === "idle" ? 8 : walkRate))%8
                property int idleStep: enemyVisual.visible && pose === "idle" ? Math.floor(poseAge*7)%6 : 0
                property int artFrame: !enemyVisual.visible ? 0 : pose === "idle" ? (idleStep<=3?idleStep:6-idleStep) : pose === "walk" ? Math.floor(poseAge*walkRate)%4 : pose === "windup" ? (windupProgress<0.55?0:1) : pose === "attack" ? (strikeProgress<0.52?0:1) : pose === "death" ? Bounds.smaller(2,Math.floor(deathProgress*3)) : 0
                property int cols: artSet.length>0 ? 4 : 8
                property int rows: artSet.length>0 ? 4 : 6
                property int poseIndex: ["idle","walk","windup","attack","hurt","death"].indexOf(pose)
                property int cellIndex: artSet.length>0 ? [0,4,8,10,12,13][Bounds.larger(0,poseIndex)]+artFrame : Bounds.larger(0,poseIndex)*8+frame
                property string atlasFile: artSet.length>0 ? "m_"+artSet : (entry.rank||0)>0 ? "e_"+s.level+"_"+entry.rank : "l_"+entry.sprite
                property real lunge: pose==="attack" ? Math.sin(Math.PI*strikeProgress) : 0
                property real bossMorph: entry.boss && (s.bossTransition||0)>0 ? Math.sin(Math.PI*Bounds.larger(0,Bounds.smaller(1,1-s.bossTransition/1.1))) : 0
                property real anticipation: pose==="windup" ? Math.sin(Math.PI*windupProgress*0.5) : 0
                property bool faceRight: entry.boss ? s.bossFacingRight : aimRight
                width: parent.height*192/108; height: width
                x: (parent.width-width)/2 + (faceRight?1:-1)*lunge*(entry.boss? (s.bossAttack===7?14:8) : creature?9:4); y: parent.height-height*156/192
                clip: true
                transformOrigin: Item.Bottom
                rotation: (faceRight?1:-1)*(pose==="hurt"?-5:pose==="windup"?-3*anticipation:pose==="attack"?4*lunge:0)
                opacity: entry.hp<=0 ? Bounds.smaller(1,(entry.death||0)*(entry.boss?3:5)) : 1
                transform: Scale {
                    origin.x: enemyBody.width/2; origin.y: enemyBody.height*156/192
                    xScale: (enemyBody.faceRight?1:-1)*(enemyBody.pose==="idle" && enemyVisual.visible && !win.reducedEffects ? 1+0.009*Math.sin(enemyBody.poseAge*3.2)+0.055*enemyBody.bossMorph : 1+0.035*enemyBody.lunge+0.055*enemyBody.bossMorph)
                    yScale: enemyBody.pose==="idle" && enemyVisual.visible && !win.reducedEffects ? 1+0.015*Math.sin(enemyBody.poseAge*3.2)+0.065*enemyBody.bossMorph : 1-0.035*enemyBody.anticipation+0.02*enemyBody.lunge+0.065*enemyBody.bossMorph
                }
                SharpImage {
                    anchors.fill: parent
                    columns: enemyBody.cols; rows: enemyBody.rows
                    frameIndex: enemyBody.cellIndex
                    source: enemyBody.artSet==="hound" ? win.hdArt+"hound.png"
                          : enemyBody.creature ? win.hdArt+"spider.png"
                          : win.hdArt+enemyBody.atlasFile+".png"
                    asynchronous: !enemyVisual.visible
                }
              }
            }
        }
    }
    SurfacePatch {
        sceneWindow: win
        drawPatch: win.detailedLighting && enemyVisual.visible && miniWarning.visible
        worldX: ((entry.miniLeft||0)+(entry.miniRight||0))/2
        footY: entry.feet||500; parentX: enemyVisual.x; parentY: enemyVisual.y
        radius: Bounds.larger(25,Bounds.smaller(190,((entry.miniRight||0)-(entry.miniLeft||0))/2))
        tone: entry.miniAttack===2?"cold":entry.miniAttack===3?"blood":"warm"
        strength: entry.windup ? .45*miniWarning.charge : .72*(1-miniWarning.burst)
    }
    Item {
        id: miniWarning
        visible: entry.rank===2 && entry.hp>0 && (entry.windup||entry.strike) && (entry.miniAttack||0)>0
        x: (entry.miniLeft||0)-entry.x+enemyVisual.width/2
        y: enemyVisual.height; width: Bounds.larger(0,(entry.miniRight||0)-(entry.miniLeft||0)); height: 1
        z: 3
        property real charge: Bounds.larger(0,Bounds.smaller(1,1-(entry.windupTime||0)/Bounds.larger(.01,entry.windupDuration||.5)))
        property real burst: Bounds.larger(0,Bounds.smaller(1,1-(entry.strikeTime||0)/Bounds.larger(.01,entry.strikeDuration||.32)))
        Text {
            anchors.horizontalCenter: parent.horizontalCenter; y:-35; visible:entry.windup
            text:entry.miniAttack===1?win.translate("EMBER SWEEP"):entry.miniAttack===2?win.translate("ABYSSAL LUNGE"):entry.miniAttack===3?win.translate("THORNBURST"):win.translate("CLEAVE")
            color:entry.miniAttack===2?"#b1dbff":entry.miniAttack===3?"#b5dfa0":"#ffd49b"
            font.pixelSize:12; font.bold:true; style:Text.Outline; styleColor:"#231924"
        }
        Image { x:0; y:-15; width:parent.width; height:26; source:win.ascensionArt+"rune.png"; opacity:entry.windup ? .5+.5*miniWarning.charge : 1-miniWarning.burst; smooth:true }
        Image {
            visible: entry.strike && s.effects
            x:0; y:-height; width:parent.width; height:entry.miniAttack===3?105:entry.miniAttack===1?55:75
            source:win.ascensionArt+(entry.miniAttack===3?"thorn":entry.miniAttack===1?"emberwave":entry.miniAttack===2?"icethrust":"thrust")+".png"
            mirror:!entry.facingRight && entry.miniAttack===2; opacity:1-miniWarning.burst; smooth:true
        }
    }
    Image {
        visible: entry.boss && s.bossPhase === 2 && entry.hp > 0 && s.effects
        width: parent.height*192/108; height: width
        x: (parent.width-width)/2; y: parent.height-height*156/192
        source: base+"ui/boss_aura.png"
        opacity: visible ? 0.48 + 0.15*Math.sin(win.decorClock*6) : 0
        fillMode: Image.Stretch; smooth: true
 }
    Item {
        visible: (entry.rank || 0) > 0 && entry.hp > 0
        anchors.horizontalCenter: parent.horizontalCenter
        y: -13; width: 168; height: 24
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: -15; text: (entry.rank===2 ? "◆ " : "◇ ")+win.translate(entry.name); color: entry.rank===2?"#efba68":"#d9ad85"; font.pixelSize: 12; font.bold: true; style: Text.Outline; styleColor: "#18121b" }
        Rectangle { x: 14; y: 2; width: 140; height: 7; color: "#261921"; border.color: "#ae8550"
            Rectangle { x: 1; y: 1; width: (parent.width-2)*Bounds.larger(0,entry.hp/Bounds.larger(1,entry.maxHp)); height: parent.height-2; color: entry.rank===2?"#d68b42":"#ac4a54" }
        }
    }
    Item {
        id: impactFx
        property real age: enemyVisual.visible && enemyVisual.impactStart>=0 ? Bounds.smaller(0.30,Bounds.larger(0,win.animTime-enemyVisual.impactStart)) : 0.30
        property real progress: Bounds.smaller(1, age/0.30)
        visible: win.combatFx && enemyVisual.visible && age < 0.30
        anchors.horizontalCenter: parent.horizontalCenter; y: parent.height*0.46
        width: 1; height: 1
        FxAtlas {
            x:-48; y:-48; width:96; height:96
            art:win.fxAtlas("impact"); frameIndex:impactFx.visible ? Bounds.smaller(7,Math.floor(impactFx.progress*8)) : 0
            opacity: Bounds.smaller(1,(1-impactFx.progress)*2.3)
        }
        Repeater {
            model: impactFx.visible ? (win.highEffects ? 8 : win.reducedEffects ? 0 : 3) : 0
            delegate: Rectangle {
                required property int index
                property real phase: impactFx.progress
                property real angle: index*2.399
                property real spread: phase*(2-phase)
                property bool ember: index%3===0
                x: Math.cos(angle)*spread*(25+index%4*10)
                y: Math.sin(angle)*spread*37 + 25*phase*phase
                width: ember?2:Bounds.larger(1,6-4*phase)
                height: ember?2:1.5
                radius: ember?1:0.5
                rotation: Math.atan2(Math.sin(angle)*37*(2-2*phase)+50*phase,Math.cos(angle)*(25+index%4*10)*(2-2*phase))*180/Math.PI
                color: ember ? "#a93b43" : index%2 ? "#fff1b8" : "#f89c49"
                opacity: Math.pow(1-phase,1.55)
            }
        }
    }
 Rectangle {visible:entry.hp>0 && !entry.boss && !(entry.rank>0);anchors.horizontalCenter:parent.horizontalCenter;y:-6;width:55;height:5;color:"#2a1c20";Rectangle {width:parent.width*Bounds.larger(0,entry.hp/entry.maxHp);height:parent.height;color:"#ae343b"}} Text {anchors.horizontalCenter:parent.horizontalCenter;y:entry.rank>0?-47:-29;text:"!";color:"#ffd16b";font.pixelSize:22;visible:entry.windup} Text {anchors.horizontalCenter:parent.horizontalCenter;y:entry.rank>0?-64:-42;text:entry.damage||"";color:"#ffe3a0";font.bold:true;font.pixelSize:19;visible:entry.hit&&entry.damage>0}}}

 SurfacePatch {

     sceneWindow: win
    drawPatch: win.detailedLighting && s.level===4 && (royalWarning.casting || (s.bossEffect||0)>0) && royalWarning.visible
    worldX: ((s.bossLeft||0)+(s.bossRight||0))/2; footY: 500
    radius: Bounds.larger(32,Bounds.smaller(260,((s.bossRight||0)-(s.bossLeft||0))/2))
    strength: royalWarning.casting ? .25+.42*royalWarning.progress : .80*(1-royalWarning.progress)
    tone: s.bossAttack===2 || s.bossAttack===3 ? "violet" : "blood"
 }
 Item {
    id: royalCast
    property var king: royalWarning.king
    property bool charging: s.level===4 && s.bossAttack===6 && king!==null && king.hp>0 && king.windup
    property bool transforming: s.level===4 && king!==null && king.hp>0 && (s.bossTransition||0)>0
    property real phaseProgress: Bounds.larger(0,Bounds.smaller(1,1-(s.bossTransition||0)/1.1))
    x: king!==null?king.x-s.camera:0; y: 500; width:1; height:1; z:3
    visible: charging || transforming
    Image {
        visible: royalCast.charging
        x:-75; y:-175; width:150; height:150
        source:win.lightArt+"halo_violet.png"; opacity:.35+.25*(s.bossCast||0); smooth:true
    }
    Repeater {
        model: royalCast.charging ? (s.bossPhase===2?3:2) : 0
        delegate: Item {
            required property int index
            property real originX: s.bossFacingRight?30:-30
            property real originY: -110+index*23
            x:originX; y:originY; width:1; height:1
            rotation:Math.atan2((s.bossAimY||0)-(500+originY),(s.bossAimX||0)-((royalCast.king?royalCast.king.x:0)+originX))*180/Math.PI
            Image { x:-56; y:-14; width:76; height:28; source:win.perfectionArt+"spectral_blade.png"; opacity:.45+.55*(s.bossCast||0); smooth:true }
        }
    }
    Image {
        visible: royalCast.transforming
        x:-155; y:-29; width:310; height:58
        source:win.ascensionArt+"rune.png"; opacity:Math.sin(Math.PI*royalCast.phaseProgress)*.9
        scale:.7+royalCast.phaseProgress*.5; smooth:true
    }
    Image {
        visible: royalCast.transforming && win.combatFx
        x:-135; y:-270; width:270; height:280
        source:win.ascensionArt+"brand.png"; opacity:Math.sin(Math.PI*royalCast.phaseProgress)*.8
        smooth:true; fillMode:Image.Stretch
    }
 }
 Item {
    id: royalWarning
    property var king: { for(var i=0;i<(s.enemies||[]).length;++i) if(s.enemies[i].boss) return s.enemies[i]; return null }
    property bool casting: king!==null && !!king.windup
    property real progress: casting ? Bounds.larger(0,Bounds.smaller(1,s.bossCast||0)) : Bounds.larger(0,Bounds.smaller(1,1-(s.bossEffect||0)/0.42))
    property bool summon: s.bossAttack===3
    property bool blades: s.bossAttack===6
    property color warningColor: s.bossAttack===2 ? "#d477ec" : s.bossAttack===4 ? "#ff785b" : summon ? "#90b3e6" : "#f2b16b"
    visible: s.level===4 && king!==null && king.hp>0 && (casting || (s.bossEffect||0)>0)
    x: (s.bossLeft||0)-s.camera; y: 500; width: Bounds.larger(0,(s.bossRight||0)-(s.bossLeft||0)); height: 1
    z: 2
    Image {
        visible: !royalWarning.summon && !royalWarning.blades
        x:0; y:-19; width:parent.width; height:32
        source: win.ascensionArt+"rune.png"
        opacity: royalWarning.casting ? .5+.5*royalWarning.progress : 1-royalWarning.progress
        smooth:true
    }
    Image {
        visible: royalWarning.casting && s.bossAttack===4 && s.effects
        x:0; y:-210; width:parent.width; height:210
        source:win.ascensionArt+"brand.png"; opacity:.10+.22*royalWarning.progress; smooth:true
    }
    Image {
        visible: !royalWarning.casting && !royalWarning.summon && !royalWarning.blades && s.effects
        width:parent.width; height:s.bossAttack===4?210:s.bossAttack===2?72:s.bossAttack===5?85:145; y:-height
        source:s.bossAttack===4?win.ascensionArt+"brand.png":s.bossAttack===2?win.ascensionArt+"wave.png":s.bossAttack===5?win.ascensionArt+"thrust.png":s.bossAttack===7?win.ascensionArt+"royal3.png":base+"ui/boss_slash.png"
        mirror: s.bossAttack!==4 && s.bossAttack!==2 && !s.bossFacingRight
        opacity: 1-royalWarning.progress; smooth:true; fillMode:Image.Stretch
    }
    Repeater {
        model: royalWarning.summon ? 2 : 0
        delegate: Image {
            required property int index
            x: (royalWarning.king ? royalWarning.king.x-s.camera-royalWarning.x : 0)+(index===0?-130:130)-36
            y: -65; width: 72; height: 65; source: base+"ui/boss_portal.png"; opacity: 0.8
        }
    }
 }
 Item {
    visible: s.level===4 && royalWarning.king!==null && royalWarning.king.hp<=0 && (royalWarning.king.death||0)>0
    x:0; y:100; width:1000; height:50; z:4
    Text { anchors.centerIn:parent; text:win.translate("THE CROWN HAS FALLEN"); color:"#e6c28e"; font.family:"Georgia"; font.pixelSize:27; opacity:Bounds.smaller(1,(royalWarning.king?royalWarning.king.death:0)*2) }
 }
 Item {
    visible: s.level===4 && (s.bossTransition||0)>0
    x: 0; y: 95; width: 1000; height: 55; z: 3
    Rectangle { anchors.fill: parent; color: "#b0321729" }
    Text { anchors.centerIn: parent; text: win.translate("PHASE II — ABYSS UNBOUND"); color: "#ffb3ad"; font.family: "Georgia"; font.pixelSize: 26 }
 }
 Repeater {
    model: (s.shots||[]).length
    delegate: Item {
        required property int index
        property var entry: (s.shots||[])[index]
        x:entry.x-s.camera; y:entry.y; width:1; height:1
        visible: x>-100 && x<1100 && y+verticalWorld.y>-100 && y+verticalWorld.y<700
        rotation:entry.angle||0
        Image {
            visible: win.detailedLighting && win.highEffects && parent.x>-75 && parent.x<1075
            x:-55; y:-32; width:85; height:64; source:win.lightArt+"halo_violet.png"
            opacity:.48; fillMode:Image.Stretch; smooth:true; cache:true
        }
        Image { x:entry.royal?-56:-39; y:-14; width:entry.royal?76:52; height:28; source:entry.royal?win.perfectionArt+"spectral_blade.png":win.ascensionArt+"bolt.png"; smooth:true; cache:true }
    }
 }
 Repeater {
    model: s.airDash && win.combatFx ? (win.highEffects ? 3 : win.reducedEffects ? 0 : 1) : 0
    delegate: HeroAtlas {
        required property int index
        x: hero.x - (s.right ? 1 : -1) * (index + 1) * 19
        y: hero.y; width: hero.width; height: hero.height
        assetRoot: win.equippedHeroArt()
        spritePose: hero.pose; spriteFrame: Bounds.larger(0,hero.frame-index-1); mirror: hero.mirror
        opacity: (0.28 - index * 0.055) * (1 - 0.5 * s.airDashProgress)
    }
 }
 SurfacePatch {
     sceneWindow: win
    drawPatch: win.combatFx && s.session && s.alive
    worldX: s.px; footY: s.feet; shadow: true
    radius: 43; strength: .90
 }
 Image {
    visible: win.detailedLighting && s.alive && !!win.heroLocalLight
    x: s.px-s.camera-width/2; y:s.feet-83-height/2
    width: 110; height: 110
    source: win.lightArt+"halo_"+(win.heroLocalLight?win.heroLocalLight.tone:"warm")+".png"
    opacity: win.heroLocalLight ? .29*win.heroLocalLight.power : 0
    smooth: true; cache: true
 }
 SurfacePatch {
     sceneWindow: win
    drawPatch: win.detailedLighting && s.alive && win.attackLightPower>.01
    worldX: s.px+(s.attacking && !s.spin ? (s.attackRight?1:-1)*(s.skill===2?76:43) : 0)
    footY: s.feet; radius: s.spin?125:s.skill===2?112:85
    strength: .68*win.attackLightPower; tone: win.attackLightTone
 }
 Image {
    visible: win.detailedLighting && s.alive && win.attackLightPower>.01
    x: s.px-s.camera-width/2+(s.attacking && !s.spin?(s.attackRight?1:-1)*(s.skill===2?62:35):0)
    y: s.feet-60-height/2; width: s.spin?250:s.skill===2?220:166; height: 130
    source: win.lightArt+"halo_"+win.attackLightTone+".png"
    opacity: .44*win.attackLightPower; fillMode: Image.Stretch; smooth:true; cache:true
 }
 Image {
    visible: opacity>0.005 && win.combatFx && s.alive
    x: s.px-s.camera-86; y: s.feet-103; width:172; height:132
    source: win.fxBase+win.chargeLight+".png"
    opacity: win.combatFx && (s.exceed||0)>0 ? 0.28+(s.exceed||0)*0.13 : 0
    Behavior on opacity { NumberAnimation { duration:220 } }
 }
 Resident {
    id: resident
    assets: win.base
    region: win.s.level || 0
    ukrainian: win.ukrainian
    seconds: win.animTime
    playing: win.gameplayActive && win.s.alive
    facingLeft: win.s.px < win.s.residentX
    nearby: playing && win.s.residentNearby
    line: win.s.residentLine
    x: win.s.residentX-win.s.camera; y: 500
 }
 HeroAtlas {
    id: hero
    assetRoot: win.equippedHeroArt()
    spritePose: pose; spriteFrame: frame
    visible: s.session
    x: s.px-s.camera-width/2 + (s.attackRight ? pierceShift : -pierceShift); y: s.feet-height+(s.grounded?2:0); width:142; height:108
    property real launcherProgress: Bounds.larger(0, Bounds.smaller(1, s.attackProgress || 0))
    property real pierceProgress: Bounds.larger(0, Bounds.smaller(1, s.attackProgress || 0))
    property real crescentProgress: pierceProgress
    property real pierceShift: s.alive && s.attacking && s.skill === 2 ? (pierceProgress < 0.46 ? -3*Math.sin(Math.PI*pierceProgress/0.46) : 5*Math.sin(Math.PI*(pierceProgress-0.46)/0.54)) : 0
    property string pose: !s.alive ? "down" : (s.dodging || s.airDash) ? "roll" : s.attacking ? (s.spin ? "spin" : s.skill===2 ? "pierce" : s.skill===3 ? "launcher" : s.skill===1 ? "crescent" : s.skill===4 ? "counter" : s.attackAirborne ? "airslash" : s.combo===2 ? "slash2" : s.combo===3 ? "slash3" : "attack") : s.parrying ? "parry" : (s.hurtAnim||0)>0 ? "hurt" : !s.grounded ? "jump" : s.moving ? "run" : (s.landAnim||0)>0 ? "land" : (s.restAnim||0)>0 ? "rest" : (s.healAnim||0)>0 ? "heal" : "idle"
    property real poseStart: 0
    property real poseAge: Bounds.larger(0,win.animTime-poseStart)
    property string lastPose: "idle"
    property int lastFrame: 0
    property bool lastMirror: false
    property string outgoingPose: "idle"
    property int outgoingFrame: 0
    property bool outgoingMirror: false
    property real poseBlend: 0
    function isCombat(p) { return combatRows.indexOf(p) >= 0 }
    onPoseChanged: {
        poseStart = win.animTime
        blendTimer.stop(); poseBlend=0
        if (win.gameplayActive && lastPose!==pose && (isCombat(lastPose)||isCombat(pose))
                && pose!=="down" && pose!=="hurt" && pose!=="roll" && lastPose!=="down" && lastPose!=="hurt" && lastMirror===mirror) {
            outgoingPose=lastPose; outgoingFrame=lastFrame; outgoingMirror=lastMirror
            poseBlend=0.28; blendTimer.start()
        }
    }
    FrameAnimation {
        running: win.gameplayActive && hero.visible
        onTriggered: { hero.lastPose=hero.pose; hero.lastFrame=hero.frame; hero.lastMirror=hero.mirror }
    }
    NumberAnimation { id:blendTimer; target:hero; property:"poseBlend"; from:0.28; to:0; duration:72 }
    HeroAtlas {
        anchors.fill:parent; visible:hero.poseBlend>0 && win.gameplayActive; opacity:hero.poseBlend
        assetRoot:hero.assetRoot
        spritePose:hero.outgoingPose; spriteFrame:hero.outgoingFrame; mirror:hero.outgoingMirror
    }
    property int frame: {
        if (pose === "down") return Bounds.smaller(7,Math.floor(poseAge*12))
        if (pose === "roll") return Bounds.smaller(7,Math.floor(Bounds.larger(0,Bounds.smaller(1,(s.airDash ? s.airDashProgress : s.dodgeProgress)||0))*8))
        if (pose === "parry") return Bounds.smaller(7,Math.floor(Bounds.larger(0,Bounds.smaller(1,s.parryProgress||0))*8))
        if (s.attacking) {
            var p = Bounds.larger(0,Bounds.smaller(1,s.attackProgress||0))
            return p < .46 ? Bounds.smaller(3,Math.floor(p/.46*4)) : Bounds.smaller(7,4+Math.floor((p-.46)/.54*4))
        }
        if (pose === "run") return Math.floor(poseAge*24)%12
        if (pose === "idle") return Math.floor(poseAge*8/2.6)%8
        if (pose === "jump") return Bounds.larger(0,Bounds.smaller(7,Math.floor(((s.verticalSpeed||0)+520)/1040*8)))
        if (pose === "hurt") return Bounds.larger(0,Bounds.smaller(7,Math.floor((1-(s.hurtAnim||0)/.24)*8)))
        if (pose === "land") return Bounds.larger(0,Bounds.smaller(7,Math.floor((1-(s.landAnim||0)/.18)*8)))
        if (pose === "heal") return Bounds.larger(0,Bounds.smaller(7,Math.floor((1-(s.healAnim||0)/.65)*8)))
        if (pose === "rest") return Bounds.larger(0,Bounds.smaller(7,Math.floor((1-(s.restAnim||0)/.85)*8)))
        return 0
    }
    property real landWeight: (pose === "land" || pose === "run") ? Math.sin(Math.PI*Bounds.larger(0,Bounds.smaller(1,(s.landAnim||0)/.18))) : 0
    property real restWeight: pose === "rest" ? Bounds.smaller(1,(s.restAnim||0)*8,(.85-(s.restAnim||0))*8) : 0
    property real healWeight: pose === "heal" ? Math.sin(Math.PI*Bounds.larger(0,Bounds.smaller(1,(s.healAnim||0)/.65))) : 0
    property real turnWeight: Math.sin(Math.PI*Bounds.larger(0,Bounds.smaller(1,(s.turnAnim||0)/.11)))
    transformOrigin: Item.Bottom
    rotation: pose === "crescent" ? (s.attackRight ? 1 : -1) * (crescentProgress < 0.46 ? -5*Math.sin(Math.PI*crescentProgress/0.46) : 5*Math.sin(Math.PI*(crescentProgress-0.46)/0.54)) : pose === "hurt" ? (s.right?-1:1)*9*Bounds.smaller(1,(s.hurtAnim||0)/.24) : pose === "heal" ? (s.right?-1:1)*3*healWeight : 0
    opacity: 1

    transform: Scale {
        origin.x: hero.width / 2
        origin.y: hero.height * 302/304
        xScale: (hero.pose === "idle" && !win.reducedEffects ? 1 + 0.004 * Math.sin(win.animTime * 2.4) : hero.pose === "crescent" && hero.crescentProgress < 0.46 ? 1+0.025*Math.sin(Math.PI*hero.crescentProgress/0.46) : 1+0.05*hero.landWeight+0.025*hero.restWeight) * (hero.pose === "run" || hero.pose === "idle" ? 1-.08*hero.turnWeight : 1)
        yScale: hero.pose === "idle" && !win.reducedEffects ? 1 + 0.012 * Math.sin(win.animTime * 2.4) : hero.pose === "crescent" && hero.crescentProgress < 0.46 ? 1-0.045*Math.sin(Math.PI*hero.crescentProgress/0.46) : 1-.075*hero.landWeight-.06*hero.restWeight+.02*hero.healWeight

    }
    mirror: !(s.dodging?s.dodgeRight:s.attacking?s.attackRight:s.right)
 }

 Image {
    visible: win.combatFx && s.alive && (s.hurtAnim||0)>0
    x: s.px-s.camera-55; y: s.feet-106; width:110; height:110
    source:win.fxBase+"crimson.png"; opacity:0.36*Bounds.larger(0,(s.hurtAnim||0)/.24)
 }
 Item {
    id: landing
    visible: win.combatFx && s.alive && s.grounded && (s.landAnim||0)>0
    x:s.px-s.camera; y:s.feet
    property real p: 1-Bounds.smaller(1,(s.landAnim||0)/.18)
    Repeater {
        model: landing.visible ? (win.highEffects?6:win.reducedEffects?0:3) : 0
        delegate: Rectangle {
            required property int index
            width:3+index%3; height:width; radius:width/2
            x:(index%2===0?-1:1)*(8+index*3+landing.p*24); y:-2-landing.p*(4+index%4*5)
            color:"#b5a28f"; opacity:0.65*(1-landing.p)
        }
    }
 }
 Item {
    id: healing
    visible: win.gameplayActive && s.alive && hero.pose === "heal"
    x:s.px-s.camera; y:s.feet-76
    Image { x:s.right?14:-31; y:3-9*hero.healWeight; width:18; height:24; source:win.envArt+"items/potion.png"; fillMode:Image.PreserveAspectFit; opacity:hero.healWeight }
    Repeater {
        model: healing.visible && s.effects ? 6 : 0
        delegate: Rectangle {
            required property int index
            property real p: 1-Bounds.smaller(1,(s.healAnim||0)/.65)
            width:3; height:3; radius:2; color:"#bfe7a1"
            x:Math.sin(index*2.4+p*3)*24; y:35-p*60-index*3
            opacity: Math.sin(Math.PI*p)*.8
        }
    }
 }
 Image {
    visible: win.combatFx && s.alive && hero.pose === "rest"
    x:s.px-s.camera-66; y:s.feet-114; width:132; height:132
    source:win.envArt+"fx/warm.png"; opacity:.28*hero.restWeight
    smooth:true; cache:true
 }
 Text { visible:win.gameplayActive && (s.parrying || s.counterReady); x:s.px-s.camera-75; y:s.feet-133; width:150; horizontalAlignment:Text.AlignHCenter; color:s.counterReady?"#f9d67d":"#b9e9ff"; font.pixelSize:14; text:s.counterReady?win.translate("COUNTER READY — J"):win.translate("PARRY") }
 Image { visible:win.combatFx && s.parrying; x:s.px-s.camera-55; y:s.feet-108; width:110; height:108; source:win.fxBase+"ice.png"; opacity:0.55 }

 Item {
    id: guardFx
    property bool ready: !!s.counterReady
    property real began: -10
    onReadyChanged: { if (ready && win.gameplayActive) began = win.animTime }
    property real age: began>=0 ? Bounds.smaller(0.32,Bounds.larger(0,win.animTime-began)) : 0.32
    property int effectFrame: visible ? Bounds.smaller(7,Math.floor(age/0.32*8)) : 0
    visible: win.gameplayActive && s.alive && age < 0.32
    x: s.px-s.camera-width/2; y:s.feet-113
    width: 130; height: 125
    FxAtlas {
        anchors.fill: parent
        art: win.fxAtlas("guard"); frameIndex: guardFx.effectFrame
        opacity: s.effects ? 1 : 0.55
    }
 }


 Item {
    id: pierceFx
    visible: win.gameplayActive && s.alive && s.attacking && s.skill === 2
    property real p: visible ? Bounds.larger(0, Bounds.smaller(1,s.attackProgress||0)) : 0
    property bool faceRight: s.attackRight
    property int effectFrame: p < 0.46 ? Bounds.smaller(4,Math.floor(p/0.46*5)) : Bounds.smaller(11,5+Math.floor((p-0.46)/0.54*7))
    width:190; height:90
    x:s.px-s.camera+(faceRight?0:-width); y:s.feet-88
    FxAtlas {
        anchors.fill:parent
        art:win.fxAtlas("pierce"); rows:3; frameIndex:pierceFx.effectFrame
        mirror:!pierceFx.faceRight
        opacity: s.effects ? 1 : 0.55
    }
 }


 Item {
    id: crescentFx
    visible: win.gameplayActive && s.alive && s.attacking && s.skill === 1
    property real p: visible ? Bounds.larger(0,Bounds.smaller(1,s.attackProgress||0)) : 0
    property bool faceRight: s.attackRight
    property int effectFrame: p < 0.46 ? Bounds.smaller(6,Math.floor(p/0.46*7)) : Bounds.smaller(15,7+Math.floor((p-0.46)/0.54*9))
    width:150; height:144
    x:s.px-s.camera+(faceRight?0:-width); y:s.feet-height
    FxAtlas {
        anchors.fill:parent
        art:win.fxAtlas("crescent"); rows:4; frameIndex:crescentFx.effectFrame
        mirror:!crescentFx.faceRight
        opacity:s.effects ? 1 : 0.65
    }
 }

 Item {
    id: counterFx
    visible: win.gameplayActive && s.alive && s.attacking && s.skill === 4
    property real p: visible ? Bounds.larger(0,Bounds.smaller(1,s.attackProgress||0)) : 0
    property bool faceRight: s.attackRight
    property int effectFrame: p < 0.46 ? Bounds.smaller(3,Math.floor(p/0.46*4)) : Bounds.smaller(9,4+Math.floor((p-0.46)/0.54*6))
    width:150; height:132
    x:s.px-s.camera+(faceRight?0:-width); y:s.feet-height
    FxAtlas {
        anchors.fill:parent
        art:win.fxAtlas("counter"); columns:5; frameIndex:counterFx.effectFrame
        mirror:!counterFx.faceRight
        opacity:s.effects ? 1 : 0.65
    }
 }

 Item {
    id: basicFx
    visible: win.combatFx && s.alive && s.attacking && !s.spin && s.skill === 0
    property real p: visible ? Bounds.larger(0,Bounds.smaller(1,s.attackProgress||0)) : 0
    property bool faceRight: s.attackRight
    width:134; height:110
    x:s.px-s.camera+(faceRight ? -12 : 12-width); y:s.feet-112
    opacity: p < 0.18 ? 0 : p < 0.46 ? (p-0.18)/0.28 : Bounds.larger(0,(1-p)/0.54)
    FxAtlas {
        anchors.fill:parent
        art:win.fxAtlas("weapons"); rows:5
        frameIndex:4*(s.weaponId===1?1:s.weaponId===10?2:s.weaponId===13?3:s.weaponId===7?4:0)+Bounds.smaller(3,Math.floor(basicFx.p*4))
        mirror:!basicFx.faceRight
        rotation:s.combo===3?(basicFx.faceRight?45:-45):0
    }
 }


 Item {
    id: launchFx
    visible: win.gameplayActive && s.alive && s.attacking && s.skill === 3
    property real p: visible ? Bounds.larger(0, Bounds.smaller(1, s.attackProgress || 0)) : 0
    property bool faceRight: s.attackRight
    width: 100; height: 128
    x: s.px-s.camera+(faceRight ? -8 : 8-width)
    y: s.feet-height
    FxAtlas {
        anchors.fill: parent
        art:win.base+"performance156/launcher.png"; columns:2; rows:1; frameIndex:launchFx.p<.46?0:1
        mirror: !launchFx.faceRight
        opacity: (s.effects ? 1 : 0.55) * (launchFx.p < 0.46 ? 0.25+0.75*launchFx.p/0.46 : Bounds.larger(0,(1-launchFx.p)/0.54))
        transform: Scale {
            origin.x: launchFx.width/2; origin.y: launchFx.height
            xScale: 0.85+0.15*Bounds.smaller(1, launchFx.p/0.46)
            yScale: 0.48+0.52*Bounds.smaller(1, launchFx.p/0.46)
        }
    }
 }


 Item {
    id: spinFx
    visible: win.gameplayActive && s.alive && s.attacking && s.spin
    property real p: visible ? Bounds.larger(0,Bounds.smaller(1,s.attackProgress||0)) : 0
    property real radius: s.spinRadius || 125
    width: radius*2; height:110
    x:s.px-s.camera-radius; y:s.feet-100
    Image {
        anchors.fill:parent
        visible: win.combatFx
        source:win.fxBase+"amber.png"
        opacity:0.44*Math.sin(Math.PI*spinFx.p)
        fillMode: Image.Stretch
    }
    FxAtlas {
        anchors.fill: parent
        art:win.base+"performance156/spin.png"; rows:1; frameIndex:Bounds.larger(0,Bounds.smaller(3,Math.floor(spinFx.p*4)))
        opacity: (s.effects ? 1 : 0.65) * (spinFx.p < 0.30 ? spinFx.p/0.30 : spinFx.p < 0.68 ? 1 : Bounds.larger(0,(1-spinFx.p)/0.32))
        transform: Scale {
            origin.x: spinFx.width/2; origin.y: spinFx.height/2
            xScale: 0.80+0.20*Bounds.smaller(1,spinFx.p/0.46)
            yScale: 0.90+0.10*Bounds.smaller(1,spinFx.p/0.46)
        }
    }
 }
 Item {
    visible: win.combatFx && win.highEffects
    x: 0; y: 505; width: 1000; height: 80; clip: true
    Repeater {
        model: win.combatFx && win.highEffects ? 2 : 0
        delegate: Image {
            required property int index
            x: ((index*730-win.animTime*19-s.camera*0.74)%1700+1700)%1700-660
            y: 0; width: 700; height: 90
            source: win.envArt+"fx/mist_"+win.envTone+".png"; opacity: 0.15; smooth: true
        }
    }
 }

 ActionBursts {
    gameState: win.s
    assets: win.base
    active: win.combatFx && win.s.alive
    seconds: win.atmosphereClock
 }
 NearGround {
    camera: win.s.camera || 0
    level: win.s.level || 1
    visible: win.s.session
 }
 }
 }
 Image {
    id: nearDust
    property bool cinematicEnabled: !win.economical
    opacity: cinematicEnabled ? (win.highEffects ? 0.90 : 0.72) : 0
    Behavior on opacity { NumberAnimation { duration: 240; easing.type: Easing.InOutQuad } }
    visible: panorama.visible && s.effects && opacity > 0
    property real sceneTime: visible ? win.atmosphereClock : 0
    property real wind: s.level===2 ? -7 : s.level===3 ? -21 : s.level===4 ? 24 : 30
    property real fall: s.level===2 ? 29 : s.level===3 ? 41 : 36
    x: -win.wrapOffset((s.camera||0)*0.71-sceneTime*wind+12*Math.sin(sceneTime*0.53),1024)
    y: -win.wrapOffset(-(sceneTime*fall)+4*Math.sin(sceneTime*0.41),640)
    width: 2048; height: 1280
    source: win.sceneArt+s.background+"_near.png"
    fillMode: Image.Tile
    horizontalAlignment: Image.AlignLeft; verticalAlignment: Image.AlignTop
    smooth: true; cache: true
 }

 Image {
    anchors.fill:parent; source:win.fxBase+"vignette.png"
    visible:win.combatFx && !win.reducedEffects; opacity:win.highEffects?0.22:0.12; smooth:true
 }
 MouseArea {anchors.fill:parent;enabled:s.page<0&&!s.scene&&!s.inventory&&!s.traveling;onPressed: { keys.forceActiveFocus(); game.Attack() }}
 // Keep prompts at display resolution, above actors and scenery. Resolve the
 // same interaction priority as Battle::Interact and the note fallback.
 Item {
    id: itemPrompt
    readonly property var target: {
        if (!win.gameplayActive || !win.s.alive || (resident.visible && resident.nearby)) return null
        const feet = win.s.feet
        let rest = null, note = null
        for (const obj of win.s.objects) {
            const distance = Math.abs(obj.x - win.s.px)
            if (distance >= 75) continue
            if (obj.sprite === "note") {
                if (feet > 410) note = obj
            } else if (obj.sprite === "checkpoint" || obj.sprite === "checkpoint_active") {
                if (feet >= 410 && feet <= 520) rest = obj
            } else if (distance < 65 && feet <= 520 &&
                       Math.abs(feet - (obj.feet || 500)) < (obj.secret ? 22 : 90)) {
                return obj
            }
        }
        return rest || note
    }
    visible: !!target
    width: promptText.implicitWidth + 22
    height: 28
    readonly property real above: target ? (target.feet || 500) - (win.s.cameraY || 0) - 128 : 0
    // High platforms can be behind the corner panels. Use the gap between them.
    x: !target ? 0 : above < 170 ? (stage.width-width)/2
        : Math.round(Bounds.larger(8, Bounds.smaller(stage.width-width-8, target.x-win.s.camera-width/2)))
    y: above < 170 ? 96 : Math.round(above)
    Text {
        id: promptText
        anchors.centerIn: parent
        text: itemPrompt.target ? win.translate(itemPrompt.target.hint) : ""
        renderType: Text.CurveRendering
        color: "#ffedc7"
        style: Text.Outline
        styleColor: "#291921"
        font.pixelSize: 13
        font.weight: Font.Medium
    }
 }
 GothicPanel {
    id: playerHud; visible: win.gameplayActive && s.alive
    x: 18; y: 15; width: 326; height: 122
    Image { x: 13; y: 13; width: 62; height: 62; source: win.artBase+"ui/portrait.png"; fillMode: Image.PreserveAspectFit }
    Rectangle { x: 11; y: 11; width: 66; height: 66; color: "transparent"; border.color: "#b48c5b"; radius: 3 }
    Text { x: 88; y: 10; text: win.translate("ASSASSIN  /  LV. ") + (s.heroLevel||1); font.family: "Georgia"; font.pixelSize: 15; color: "#e8cda5" }
    Meter { x: 88; y: 31; width: 223; height: 17; fraction: (s.hp||0)/Bounds.larger(1,s.maxHp||1); legend: (s.hp||0)+" / "+(s.maxHp||0)+win.translate(" HP") }
    Meter { x: 88; y: 54; width: 223; height: 12; fraction: (s.stamina||0)/Bounds.larger(1,s.maxStamina||1); legend: (s.stamina||0)+win.translate(" ST"); topColor: "#a7cd87"; bottomColor: "#38644c" }
    Meter { x: 88; y: 76; width: 223; height: 8; fraction: ((s.xp||0)%100)/100; topColor: "#e9c57c"; bottomColor: "#886139" }
    Text { x: 88; y: 91; text: win.translate("XP ")+((s.xp||0)%100)+win.translate("/100   •   L  Skills: ")+(s.skillPoints||0); color: "#cbb58e"; font.pixelSize: 11 }
    Row { x: 17; y: 91; spacing: 8
        Repeater { model: 3; delegate: Rectangle { required property int index; width: 11; height: 11; rotation: 45; color: index<(s.exceed||0)?["#ffe3a0","#ff9d46","#ef5363"][index]:"#352930"; border.color: "#c7a36c" } }
    }
    Text { x: 14; y: 105; text: win.translate("EXCEED"); color: "#b79a77"; font.pixelSize: 9 }
 }
 GothicPanel {
    visible: win.gameplayActive && s.alive; x: 720; y: 15; width: 262; height: 112
    Text { x: 14; y: 10; text: win.translate("CHAPTER 0")+(s.level||1)+"  /  04"; color: "#b79a77"; font.pixelSize: 10; font.letterSpacing: 1 }
    Text { x: 14; y: 26; width: 234; elide: Text.ElideRight; text: win.regionTitles[s.level||1]; color: "#f0d3a4"; font.family: "Georgia"; font.pixelSize: 16 }
    Text { x: 14; y: 51; text: s.level===4?win.translate("Defeat the Fallen King"):s.remaining>0?win.translate("Enemies remaining: ")+s.remaining:win.translate("Reach the right edge"); color: "#ddc8b3"; font.pixelSize: 13 }
    Meter { x: 14; y: 76; width: 234; height: 6; fraction: (s.px||0)/Bounds.larger(1,s.worldWidth||1); topColor: "#c9a771"; bottomColor: "#89603c" }
    Text { x: 14; y: 88; text: win.translate("Secrets ")+(s.secretsFound||0)+"/"+(s.secretsTotal||0); color: "#bda991"; font.pixelSize: 11 }
    Text { anchors.right: parent.right; anchors.rightMargin: 14; y: 88; visible: s.fpsCounter; text: win.fps+" FPS"; color: "#a0d4a1"; font.pixelSize: 11 }
 }
 Row {
    visible: win.gameplayActive && s.alive; x: 20; y: 143; spacing: 8
    Text { text: win.translate("AIR JUMP ")+(s.airJumpReady?"◆":"◇"); color: s.airJumpReady?"#b8d8e8":"#8a8189"; font.pixelSize: 11 }
    Text { text: win.translate("AIR DASH ")+(s.airDashReady?"◆":"◇"); color: s.airDashReady?"#b8d8e8":"#8a8189"; font.pixelSize: 11 }
    Text { visible: s.poison===true; text: win.translate("POISONED"); color: "#bce28b"; font.pixelSize: 11 }
 }
 Rectangle {
    visible: win.gameplayActive && rewardTimer.running && win.rewardMessage.length > 0
    anchors.horizontalCenter: parent.horizontalCenter; y: 153; width: 400; height: 35; radius: 4
    color: "#e5201923"; border.color: "#b78b52"; z: 20
    Text { anchors.centerIn: parent; width: parent.width-18; horizontalAlignment: Text.AlignHCenter; elide: Text.ElideRight; text: win.translateNotice(win.rewardMessage); color: "#f2d3a0"; font.pixelSize: 13 }
 }

 Rectangle {
    id: compactSkills
    visible: win.gameplayActive && s.alive
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.bottom: parent.bottom; anchors.bottomMargin: 4
    width: 322; height: 26; radius: 3
    color: "#e217141c"; border.color: "#78614b"
    Row {
        anchors.centerIn: parent; spacing: 3
        Repeater {
            model: 7
            delegate: Rectangle {
                id: keySlot
                required property int index
                readonly property var costs: [10,25,30,40,25,15,0]
                readonly property var names: [win.translate("Basic combo"), win.translate("Spin"), win.translate("Crescent Slash"), win.translate("Phantom Pierce"), win.translate("Launcher"), win.translate("Parry"), win.translate("Heal")]
                readonly property color accent: ["#b8a8c7","#c9859c","#ffa34e","#a384f4","#e66076","#89d8ff","#a5ba8c"][index]
                readonly property real wait: index===5?Bounds.larger(s.cooldown||0,s.parryCooldown||0):index===6?0:(s.cooldown||0)
                readonly property bool ready: index===6?true:(s.stamina||0)>=costs[index] && wait<=0 && !s.dodging && !s.airDash && (index!==4||s.grounded) && (index===5||!s.parrying)
                width: 42; height: 20; radius: 2
                color: index===6?"#29262b":ready?"#302733":"#1c1922"
                border.color: index===0 && s.bufferedAttack?"#f2d396":index===6?"#70664e":ready?accent:"#50444c"
                Rectangle { x: 2; y: 2; width: 2; height: 16; radius: 1; color: keySlot.accent; opacity: keySlot.ready?0.9:0.35 }
                Text { x: 7; anchors.verticalCenter: parent.verticalCenter; text: ["J","Q","T","Y","U","G","H"][keySlot.index]; color: keySlot.ready?"#f0d7af":"#8c8088"; font.bold: true; font.pixelSize: 12 }
                Text { anchors.right: parent.right; anchors.rightMargin: 3; anchors.verticalCenter: parent.verticalCenter; text: keySlot.index===6?"+":keySlot.wait>0?keySlot.wait.toFixed(1)+"s":String(keySlot.costs[keySlot.index]); color: keySlot.ready?"#bfae96":"#a69aa2"; font.pixelSize: 9 }
                HoverHandler { id: keyHover }
                ToolTip.visible: keyHover.hovered && compactSkills.visible
                ToolTip.delay: 650
                ToolTip.text: keySlot.names[index] + (index===0 && s.bufferedAttack?win.translate(" — queued"):"") + (index===6?win.translate(" — use elixir"):" — "+keySlot.costs[index]+win.translate(" ST")) + (keySlot.wait>0?" / "+keySlot.wait.toFixed(1)+" s":"")
            }
        }
    }
 }
 Item {
    id: bossHud
    property var king: { for(var i=0;i<(s.enemies||[]).length;++i) if(s.enemies[i].boss) return s.enemies[i]; return null }
    visible: s.level===4 && s.page<0 && !s.scene && !s.inventory && king!==null && king.hp>0
    anchors.horizontalCenter: parent.horizontalCenter; y: 512; width: 620; height: 54
    Image { anchors.fill: parent; source: base+"ui/boss_frame756.png" }
    Text { anchors.horizontalCenter:parent.horizontalCenter; y:0; text: win.translate("THE FALLEN KING  ·  ")+(s.bossPhase===2?win.translate("II — ABYSS UNBOUND"):win.translate("I — THE BROKEN CROWN")); color: s.bossPhase===2?"#ff9a9d":"#e8c99c"; font.family:"Georgia"; font.pixelSize:16; style:Text.Outline; styleColor:"#24151d" }
    Rectangle {
        x: 36; y: 27; width: 548; height: 13; color: "#2b161c"; clip:true
        property real ratio: bossHud.king ? Bounds.larger(0,Bounds.smaller(1,bossHud.king.hp/Bounds.larger(1,bossHud.king.maxHp))) : 0
        Rectangle {height:parent.height; width:parent.width*parent.ratio; color:"#774139"; Behavior on width {NumberAnimation {duration:450}}}
        Rectangle {height:parent.height; width:parent.width*parent.ratio; gradient:Gradient {GradientStop {position:0;color:s.bossPhase===2?"#ff657b":"#d75b49"} GradientStop {position:1;color:"#74172b"}} Behavior on width {NumberAnimation {duration:100}}}
        Rectangle {x: parent.width*0.4; width: 2; height:parent.height; color:"#e8c28a"}
    }
    Text { anchors.horizontalCenter: parent.horizontalCenter; y: -25; visible: bossHud.king!==null && bossHud.king.windup; text: ["", win.translate("ROYAL CLEAVE — PARRY / DODGE"), win.translate("WAVE OF MADNESS — JUMP"), win.translate("SUMMON SHADOWS"), win.translate("ABYSS BRAND — LEAVE MARKED AREA"), win.translate("ROYAL THRUST — PARRY / DODGE"), win.translate("SPECTRAL BLADES — MOVE / PARRY"), (s.bossComboStage===3?win.translate("ROYAL COMBO II — PARRY / DODGE"):win.translate("ROYAL COMBO I — PARRY / DODGE"))][s.bossAttack||0] || ""; color: "#ffd3a4"; font.pixelSize: 15; font.bold: true; style: Text.Outline; styleColor: "#24151d" }
    Text {anchors.horizontalCenter:parent.horizontalCenter; y:26; text:bossHud.king?bossHud.king.hp+" / "+bossHud.king.maxHp:""; color:"#fff2db";font.pixelSize:11;style:Text.Outline;styleColor:"#471424"}
 }
 GothicPanel {
    visible: s.session && !s.alive && s.page<0 && !s.scene && !s.traveling
    anchors.centerIn: parent; width: 500; height: 230; z: 30
    Text { anchors.horizontalCenter: parent.horizontalCenter; y: 29; text: win.translate("YOU DIED"); font.family: "Georgia"; font.pixelSize: 46; color: "#db6669" }
    Text { anchors.horizontalCenter: parent.horizontalCenter; y: 92; text: win.translate("The Abyss awaits. Your journey is not over."); font.pixelSize: 15; color: "#b9a79c" }
    GoldButton { anchors.horizontalCenter: parent.horizontalCenter; y: 132; text: win.translate("Return to checkpoint  [R]"); onClicked: game.Key(Qt.Key_R,true,false) }
    GoldButton { anchors.horizontalCenter: parent.horizontalCenter; y: 180; implicitHeight: 34; text: win.translate("Main menu"); onClicked: game.Menu(0) }
 }
 Rectangle {
    id: inventoryScreen; visible: s.inventory; anchors.fill: parent; color: "#ed0e0c13"
    MouseArea { anchors.fill: parent; acceptedButtons: Qt.AllButtons; onWheel: wheel=>{game.Scroll(wheel.angleDelta.y>0?-1:1);wheel.accepted=true} }
    Text { x: 42; y: 22; text: win.translate("INVENTORY"); font.family: "Georgia"; font.pixelSize: 33; color: "#ead0a3" }
    Text { x: 44; y: 64; text: win.translate("ASSASSIN  /  EQUIPMENT & RELICS"); font.letterSpacing: 2; font.pixelSize: 11; color: "#a58b72" }
    GoldButton { x: 806; y: 29; width: 150; text: win.translate("Close  [I]"); onClicked: { game.Key(Qt.Key_I,true,false); keys.forceActiveFocus() } }
    GothicPanel {
        x:40; y:91; width:920; height:76
        Row { x:12; y:9; spacing:8
            Repeater { model:[{label:win.translate("WEAPON"),name:s.weaponName||win.translate("None"),id:s.weaponId||0},{label:win.translate("ARMOR"),name:s.armorName||win.translate("None"),id:s.armorId},{label:win.translate("RELIC"),name:s.amuletName||win.translate("None"),id:s.amuletId}]
                delegate: Rectangle { required property var modelData; width:293; height:57; radius:3; color:"#201c27"; border.color:"#51444b"
                    Image { x:6; y:5; width:47; height:47; source:modelData.id!==undefined&&modelData.id!==-999?win.rpgArt+"icons/"+modelData.id+".png":""; fillMode:Image.PreserveAspectFit }
                    Text { x:61; y:8; text:modelData.label; color:"#a58c72"; font.pixelSize:10; font.letterSpacing:1 }
                    Text { x:61; y:25; width:222; text:win.translate(modelData.name); color:"#e9cda1"; font.pixelSize:14; elide:Text.ElideRight }
                }
            }
        }
    }
    GothicPanel {
        x:40; y:179; width:540; height:365
        Text { x:15; y:11; text:win.translate("DMG ")+(s.weaponPower||0)+win.translate("  •  PHYS ")+(s.armorPower||0)+win.translate("%   MAGIC ")+(s.magicRes||0)+win.translate("%   PSY ")+(s.psychicRes||0)+win.translate("%   ENERGY ")+(s.energyRes||0)+win.translate("%   POISON ")+(s.poisonResist||0)+"%"; font.pixelSize:11; color:"#cbb18d" }
        GridView {
            id: inv; x:14; y:36; width:512; height:316; clip:true
            cellWidth:128; cellHeight:104; model:inventoryScreen.visible?(s.itemInfo||[]).length:0; currentIndex:s.selected||0; interactive:false
            onCurrentIndexChanged: if(currentIndex>=0&&currentIndex<count)positionViewAtIndex(currentIndex,GridView.Contain)
            onVisibleChanged: if(visible&&currentIndex>=0&&currentIndex<count)positionViewAtIndex(currentIndex,GridView.Contain)
            delegate: Rectangle {
                id:itemTile; required property int index
                property var info:win.rpgItem(index)
                width:119; height:97; radius:4; color:index===s.selected?"#49343d":"#221e28"; border.color:win.rarityTone(info.rarity); border.width:index===s.selected?2:1
                Rectangle { x:4; y:4; width:3; height:89; radius:1; color:win.rarityTone(itemTile.info.rarity) }
                Image { anchors.horizontalCenter:parent.horizontalCenter; y:5; width:48; height:48; source:win.rpgIcon(itemTile.info); fillMode:Image.PreserveAspectFit; smooth:true }
                Text { x:8; y:55; width:103; text:win.translate(itemTile.info.name); color:"#e7cfab"; font.pixelSize:11; horizontalAlignment:Text.AlignHCenter; wrapMode:Text.Wrap; maximumLineCount:2; elide:Text.ElideRight }
                Text { anchors.horizontalCenter:parent.horizontalCenter; y:82; text:win.rarityName(itemTile.info.rarity); color:win.rarityTone(itemTile.info.rarity); font.pixelSize:8; font.letterSpacing:.5 }
                Rectangle { visible:itemTile.info.equipped; x:98; y:7; width:12; height:12; rotation:45; color:"#a5b77b"; border.color:"#d7e3a7" }
                MouseArea { anchors.fill:parent; onClicked:{game.SelectItem(itemTile.index);keys.forceActiveFocus()} onDoubleClicked:{game.SelectItem(itemTile.index);game.Key(Qt.Key_Return,true,false);keys.forceActiveFocus()} onWheel:wheel=>{game.Scroll(wheel.angleDelta.y>0?-1:1);wheel.accepted=true} }
            }
        }
    }
    GothicPanel {
        id:itemDetails; x:596; y:179; width:364; height:365
        property var info:win.rpgItem(s.selected||0)
        Text { anchors.horizontalCenter:parent.horizontalCenter; y:12; text:win.rarityName(itemDetails.info.rarity)+"  /  "+[win.translate("WEAPON"),win.translate("ARMOR"),win.translate("RELIC"),win.translate("CONSUMABLE")][itemDetails.info.kind]; color:win.rarityTone(itemDetails.info.rarity); font.pixelSize:11; font.letterSpacing:1 }
        Image { anchors.horizontalCenter:parent.horizontalCenter; y:31; width:78; height:78; source:win.rpgIcon(itemDetails.info); fillMode:Image.PreserveAspectFit }
        Text { x:15; y:110; width:334; text:win.translate(itemDetails.info.name)||win.translate("No item selected"); color:"#f0d6ab"; font.family:"Georgia"; font.pixelSize:20; horizontalAlignment:Text.AlignHCenter; wrapMode:Text.Wrap; maximumLineCount:2; elide:Text.ElideRight }
        Text { x:18; y:158; width:328; text:win.itemStats(itemDetails.info); color:"#e0c79f"; font.pixelSize:13; horizontalAlignment:Text.AlignHCenter; wrapMode:Text.Wrap }
        Rectangle { x:16; y:199; width:332; height:57; radius:3; color:"#302735"; border.color:"#594555"
            Text { x:9; y:5; text:win.translate("PASSIVE"); color:win.rarityTone(itemDetails.info.rarity); font.pixelSize:10; font.bold:true }
            Text { x:9; y:20; width:314; text:win.translate(itemDetails.info.passive); color:"#d8c9b6"; font.pixelSize:12; wrapMode:Text.Wrap; maximumLineCount:2 }
        }
        Text { x:18; y:264; width:328; height:47; visible:itemDetails.info.kind!==3&&s.compareKind!==undefined
            text:itemDetails.info.equipped?win.translate("Currently equipped"):s.compareKind===2?win.translate("Equipped: ")+win.translate(s.amuletName||"None")+"\n"+(win.rpgEquipped(2).id===-999?win.translate("No relic equipped"):win.itemStats(win.rpgEquipped(2))):win.translate("Equipped: ")+win.translate(s.compareKind===0?s.weaponName:s.armorName)+win.translate("\nBase: ")+s.compareCurrent+" → "+s.comparePower+"  ("+(s.comparePower-s.compareCurrent>=0?"+":"")+(s.comparePower-s.compareCurrent)+")"
            color:itemDetails.info.equipped?"#afc88f":s.compareKind===2?"#d7c2a0":s.comparePower>=s.compareCurrent?"#b7d395":"#e08f83"; font.pixelSize:12; wrapMode:Text.Wrap; horizontalAlignment:Text.AlignHCenter
        }
        GoldButton { anchors.horizontalCenter:parent.horizontalCenter; y:315; width:270; enabled:itemDetails.info.name.length>0&&!itemDetails.info.equipped; text:itemDetails.info.equipped?win.translate("EQUIPPED"):itemDetails.info.kind===3?win.translate("Use item  [Enter]"):win.translate("Equip  [Enter]"); onClicked:{game.Key(Qt.Key_Return,true,false);keys.forceActiveFocus()} }
    }
    Text { x:44; y:558; width:912; horizontalAlignment:Text.AlignHCenter; color:"#c2a98c"; font.pixelSize:12; text:win.translate("Select with mouse / wheel / arrows   •   Enter to equip or use   •   I / Esc to close") }
 }

 Rectangle {
    id: menuScreen; anchors.fill: parent; visible: s.page>=0; color: "#110e16"
    clip: true
    Image {
        anchors.centerIn: parent; width: parent.width*1.07; height: parent.height*1.07
        source: win.sharpArt+((s.page===0 || s.page===5 || s.page===6)?"citadel":s.background)+".jpg"
        fillMode: Image.PreserveAspectCrop; opacity: s.page===0?0.95:0.30; smooth: true; cache: true
        scale: s.page===0 && s.effects ? 1.02+0.018*Math.sin(win.menuTime*0.22) : 1
        transform: Translate { x: s.page===0 && s.effects ? 8*Math.sin(win.menuTime*0.19) : 0 }
    }
    Rectangle { anchors.fill: parent; gradient: Gradient { orientation: Gradient.Horizontal; GradientStop { position: 0; color: "#f0100e17" } GradientStop {position:0.44;color:"#d5100e17"} GradientStop {position:0.72;color:"#45100e17"} GradientStop {position:1;color:"#40100e17"} } }
    Rectangle { anchors.fill: parent; gradient: Gradient { GradientStop {position:0;color:"#65090810"} GradientStop {position:0.3;color:"#00090810"} GradientStop {position:0.78;color:"#00090810"} GradientStop {position:1;color:"#e0090810"} } }
    Item {
        anchors.fill: parent; visible: s.page===0 && s.effects; clip: true
        Image { x: 610; y: 130; width: 430; height: 430; source: win.lightArt+"halo_warm.png"; opacity: visible ? 0.16+0.055*Math.sin(win.menuTime*1.6) : 0; fillMode: Image.PreserveAspectFit }
        Repeater {
            model: 18
            delegate: Rectangle {
                required property int index
                width: index%4===0?3:2; height: width; radius: width/2; color: index%3===0?"#edc38b":"#ce714b"
                x: 435+(index*79)%530+13*Math.sin(win.menuTime*0.8+index)
                y: 590-((win.menuTime*(12+index%4*3)+index*47)%590)
                opacity: 0.30+0.35*(0.5+0.5*Math.sin(win.menuTime*2.1+index))
            }
        }
    }
    MouseArea { anchors.fill: parent; acceptedButtons: Qt.AllButtons }
    Item {
        anchors.fill: parent; visible: s.page===0
        Image { x: 43; y: 17; width: 49; height: 49; source: win.menuArt+"seal.png"; fillMode: Image.PreserveAspectFit; smooth: true }
        Text { x: 103; y: 33; text:win.translate("A S C E N S I O N"); color:"#cfad78"; font.pixelSize:12; font.letterSpacing:2 }
        Image { x: 40; y: 71; width: 453; height: 95; source: win.menuArt+"wordmark.png"; fillMode: Image.PreserveAspectFit; smooth: true }
        Text { x: 61; y: 174; text:win.translate("THE KINGDOM BENEATH THE ABYSS"); color:"#c6a88b"; font.pixelSize:11; font.letterSpacing:2 }
        Column {
            x: 58; y: 216; width: 282; spacing: 6
            GoldButton { width: parent.width; implicitHeight: 39; text: s.finished?win.translate("Journey record"):win.translate("Continue"); enabled:s.session; onClicked: { if(s.finished)game.Menu(6);else win.launchGame(1) } }
            GoldButton { width: parent.width; implicitHeight: 39; text: win.translate("New game"); onClicked:{if(s.session)confirm.open();else win.launchGame(2)} }
            GoldButton { width: parent.width; implicitHeight: 39; text: win.translate("Settings"); onClicked:{win.backPage=0;game.Menu(1)} }
            GoldButton { width: parent.width; implicitHeight: 39; text: win.translate("Controls"); onClicked:{win.backPage=0;game.Menu(3)} }
            GoldButton { width: parent.width; implicitHeight: 39; text: win.ukrainian ? "Енциклопедія" : "Encyclopedia"; onClicked:game.Menu(7) }
            GoldButton { width: parent.width; implicitHeight: 39; text: win.translate("Credits"); onClicked:game.Menu(5) }
            GoldButton { width: parent.width; implicitHeight: 39; text: win.translate("Exit"); onClicked:Qt.quit() }
            Text { width: 330; text:win.translateNotice(s.notice); color:"#bfa88b"; font.pixelSize:12; wrapMode:Text.Wrap; maximumLineCount:2; elide:Text.ElideRight }
        }
        Text { x:58; y:565; text:win.translate("DARK FANTASY  /  ACTION RPG"); color:"#a48c79"; font.pixelSize:10; font.letterSpacing:1.7 }
    }
    Column {
        x: 58; y: 38; width: 370; spacing: 7; visible: s.page===2
        Text { text: win.translate("PAUSED"); font.family: "Georgia"; font.pixelSize: 48; color: "#f0d1a0"; style: Text.Outline; styleColor: "#21141c" }
        Text { text: win.translate("YOUR JOURNEY AWAITS"); color: "#c0a285"; font.pixelSize: 11; font.letterSpacing: 2 }
        Rectangle { width: 290; height: 2; color: "#b58b5a" }
        Item { width: 1; height: 9 }
        GoldButton { text: win.translate("Resume"); onClicked: {game.Continue();keys.forceActiveFocus()} }
        GoldButton { text: win.translate("Settings"); onClicked: {win.backPage=s.page;game.Menu(1)} }
        GoldButton { text: win.translate("Skill tree"); onClicked:game.Menu(4) }
        GoldButton { text:win.translate("Controls"); onClicked:{win.backPage=s.page;game.Menu(3)} }
        GoldButton { text:win.translate("Save progress"); onClicked:game.Save() }
        GoldButton { text:win.translate("Main menu"); onClicked:game.Menu(0) }
        GoldButton { text:win.translate("Exit"); onClicked:Qt.quit() }
        Text { width:330; text:win.translateNotice(s.notice); color:"#bfa88b"; font.pixelSize:12; wrapMode:Text.Wrap; maximumLineCount:2; elide:Text.ElideRight }
    }
    GothicPanel {
        visible: (s.page===0||s.page===2)&&s.session; x: 652; y: 412; width: 306; height: 139
        Text { x:15; y:12; text:s.finished?win.translate("JOURNEY COMPLETED"):win.translate("SAVED JOURNEY"); font.pixelSize:11; font.letterSpacing:2; color:"#b99a75" }
        Text { x:15; y:35; width:275; text:win.regionTitles[s.level||1]; color:"#eed1a5"; font.family:"Georgia"; font.pixelSize:18; wrapMode:Text.Wrap }
        Text { x:15; y:80; text:win.translate("Level ")+(s.heroLevel||1)+"   /   "+(s.hp||0)+win.translate(" HP"); color:"#d3bda2"; font.pixelSize:14 }
        Text { x:15; y:106; text:win.translate("Chapters cleared ")+win.cleared+" / 4"; color:"#a58d78"; font.pixelSize:12 }
    }
    Text { visible:s.page===0; anchors.right:parent.right; anchors.bottom:parent.bottom; anchors.margins:20; text:"MYSTHEAVEN  /  1.0"; color:"#af987d"; font.pixelSize:11; font.letterSpacing:2 }
    Encyclopedia {
        anchors.centerIn: parent
        visible: s.page === 7
        uk: win.ukrainian
        store: game.catalog
        onClosed: { game.Menu(0); keys.forceActiveFocus() }
    }
    GothicPanel {
        visible: s.page===5; x: 170; y: 45; width: 660; height: 510
        Image { anchors.horizontalCenter:parent.horizontalCenter; y:16; width:74; height:74; source:win.menuArt+"seal.png"; fillMode:Image.PreserveAspectFit }
        Text { anchors.horizontalCenter:parent.horizontalCenter; y:101; text:win.translate("C R E D I T S"); font.family:"Georgia"; font.pixelSize:31; color:"#eacb98" }
        Column {
            x: 38; y: 180; width: 584; spacing: 31
            Repeater {
                model: [
                    [win.translate("DESIGN & DEVELOPMENT"),win.translate("Кравченко Кіріл  /  Course project")],
                    [win.translate("ACADEMIC PROJECT"),win.translate("National Technical University Kharkiv Polytechnic Institute")],
                    [win.translate("TECHNOLOGY"),"C++17  /  Qt Quick  /  QML"]
                ]
                delegate: Column {
                    required property var modelData
                    width:584; spacing:4
                    Text { width:parent.width; text:modelData[0]; color:"#b79b78"; font.pixelSize:10; font.letterSpacing:1.5; horizontalAlignment:Text.AlignHCenter }
                    Text { width:parent.width; text:modelData[1]; color:"#e1cbb0"; font.pixelSize:16; horizontalAlignment:Text.AlignHCenter; wrapMode:Text.WordWrap }
                }
            }
        }
        GoldButton { anchors.horizontalCenter:parent.horizontalCenter; y:449; text:win.translate("Back to main menu"); onClicked:game.Menu(0) }
    }
    GothicPanel {
        visible: s.page===6; x: 126; y: 37; width: 748; height: 526
        Image { anchors.horizontalCenter:parent.horizontalCenter; y:13; width:70; height:70; source:win.menuArt+"seal.png"; fillMode:Image.PreserveAspectFit }
        Text { anchors.horizontalCenter:parent.horizontalCenter; y:87; text:win.translate("N E W   K I N G"); font.family:"Georgia"; font.pixelSize:33; color:"#ecd09b" }
        Text { anchors.horizontalCenter:parent.horizontalCenter; y:134; text:win.translate("THE KINGDOM IS SAVED. THE KING IS NOT."); font.pixelSize:11; font.letterSpacing:1.5; color:"#c5a183" }
        Grid {
            x:38; y:176; columns:3; spacing:10
            Repeater {
                model: [[win.translate("CHAPTERS CLEARED"),win.cleared+" / 4"],[win.translate("ENEMIES DEFEATED"),String(s.defeated||0)],[win.translate("SECRETS FOUND"),(s.totalSecrets||0)+" / 6"],[win.translate("HERO LEVEL"),String(s.heroLevel||1)],[win.translate("TOTAL EXPERIENCE"),(s.xp||0)+win.translate(" XP")],[win.translate("SKILL RANKS"),String((s.bladeRank||0)+(s.vigorRank||0)+(s.guardRank||0))+" / 15"]]
                delegate:Rectangle {
                    required property var modelData
                    width:217; height:78; radius:3; color:"#26202a"; border.color:"#685044"
                    Text { anchors.horizontalCenter:parent.horizontalCenter; y:12; text:modelData[0]; color:"#bca183"; font.pixelSize:10; font.letterSpacing:1 }
                    Text { anchors.horizontalCenter:parent.horizontalCenter; y:33; text:modelData[1]; color:"#ead2a8"; font.family:"Georgia"; font.pixelSize:24 }
                }
            }
        }
        Text { anchors.horizontalCenter:parent.horizontalCenter; y:364; text:win.translate("A completed journey  /  ")+([win.translate("Easy"),win.translate("Normal"),win.translate("Hard")][s.runDifficulty]||win.translate("Normal")); color:"#cfb79a"; font.pixelSize:14 }
        Row {
            anchors.horizontalCenter:parent.horizontalCenter; y:409; spacing:12
            GoldButton { width:305; text:win.translate("Replay ending"); onClicked:{game.Continue();keys.forceActiveFocus()} }
            GoldButton { width:305; text:win.translate("Main menu"); onClicked:game.Menu(0) }
        }
        Text { anchors.horizontalCenter:parent.horizontalCenter; y:486; text:win.translate("Thank you for playing MystHeaven"); color:"#ae9278"; font.italic:true; font.pixelSize:12 }
    }
    GothicPanel {
        visible: s.page===1; x: 65; y: 34; width: 870; height: 532
        Text { x:25; y:20; text:win.translate("SETTINGS"); color:"#f0d1a0"; font.family:"Georgia"; font.pixelSize:34 }
        Text { x:27; y:65; text:win.translate("DISPLAY & GAMEPLAY"); color:"#bba080"; font.pixelSize:12; font.letterSpacing:2 }
        Text { x:456; y:65; text:win.translate("AUDIO"); color:"#bba080"; font.pixelSize:12; font.letterSpacing:2 }
        Rectangle { x:426; y:87; width:1; height:356; color:"#59434b" }
        Column { x:26; y:96; spacing:8
            GoldButton { width:370; text:win.translate("New game: ")+[win.translate("Easy"),win.translate("Normal"),win.translate("Hard")][s.difficulty]; onClicked:game.Cycle(0,1) }
            GoldButton { width:370; text:win.translate("Resolution: ")+s.width+" × "+s.height; onClicked:game.Cycle(1,1) }
            GoldButton { width:370; text:s.mode?win.translate("Display: Fullscreen"):win.translate("Display: Windowed"); onClicked:game.Cycle(2,1) }
            GoldButton { width:370; text:win.translate("Visual effects: ")+(s.effects?win.translate("On"):win.translate("Off")); onClicked:game.Cycle(5,1) }
            GoldButton { width:370; text:win.translate("Effects quality: ")+(win.effectQuality===0?win.translate("Performance"):win.highEffects?win.translate("High"):win.autoReduced?win.translate("Balanced (adaptive low)"):win.translate("Balanced")); enabled:s.effects; onClicked:{win.effectQuality=(win.effectQuality+1)%3;win.autoReduced=false;win.slowSamples=0;win.fastSamples=0} }
            GoldButton { width:370; text:win.translate("FPS counter: ")+(s.fpsCounter?win.translate("On"):win.translate("Off")); onClicked:game.Cycle(4,1) }
            GoldButton { width:370; text:win.translate("World render: ")+(win.fastWorldMode?win.translate("Fast (1000 x 600)"):win.translate("Native")); onClicked:win.fastWorldMode=!win.fastWorldMode }
        }
        Column { x:456; y:104; width:380; spacing:15
            Text { text:win.translate("Music   ")+s.music+"%"; color:"#e3c9a4"; font.pixelSize:17 }
            VolumeControl { width:370; value:s.music; onMoved:win.choose(7,Math.round(s.music/5),Math.round(value/5)) }
            Text { text:win.translate("Effects & ambience   ")+s.effectsVolume+"%"; color:"#e3c9a4"; font.pixelSize:17 }
            VolumeControl { width:370; value:s.effectsVolume; onMoved:win.choose(8,Math.round(s.effectsVolume/5),Math.round(value/5)) }
            Text { width:370; wrapMode:Text.Wrap; text:s.safeAudio?win.translate("Diagnostic mode: audio disabled for this session."):win.translate("Performance retains background resolution. Fast world renders actors and terrain at 1000 x 600; the panorama and HUD stay sharp. Try it if FPS is low. World render is reset on restart."); color:"#ae9c8b"; font.pixelSize:13 }
        }
        Row { x:456; y:375; spacing:8
            GoldButton { width:180; text:"Українська"; enabled:!win.ukrainian; onClicked:game.SetLanguage("uk") }
            GoldButton { width:180; text:"English"; enabled:win.ukrainian; onClicked:game.SetLanguage("en") }
        }
        Text { x:456; y:350; text:win.ukrainian?"МОВА ГРИ":"GAME LANGUAGE"; color:"#bba080"; font.pixelSize:12; font.letterSpacing:1 }
        GoldButton { anchors.horizontalCenter:parent.horizontalCenter; y:470; width:310; text:win.translate("Apply and back"); onClicked:{win.applyScreen();game.Menu(win.backPage);keys.forceActiveFocus()} }
    }
    GothicPanel {
        id: skills; visible:s.page===4; x:55; y:42; width:890; height:516
        property bool confirmReset:false
        onVisibleChanged:confirmReset=false
        Text { x:24; y:18; text:win.translate("ASSASSIN  /  SKILL TREE"); font.family:"Georgia"; font.pixelSize:30; color:"#ebcea0" }
        Text { x:26; y:62; text:win.translate("LEVEL ")+(s.heroLevel||1)+win.translate("    •    AVAILABLE POINTS ")+(s.skillPoints||0)+"    •    "+((s.bladeRank||0)+(s.vigorRank||0)+(s.guardRank||0))+win.translate(" / 15 RANKS"); font.pixelSize:14; color:"#c9ad85" }
        Text { anchors.right:parent.right; anchors.rightMargin:26; y:62; color:"#dcbb84"; font.pixelSize:13
            text:win.ukrainian ? "+2 за повну зачистку кожної з перших трьох локацій" : "+2 for clearing each of the first three regions" }
        Row { x:20; y:94; spacing:12
            Repeater { model:3
                delegate:GothicPanel {
                    id:branchCard; required property int index
                    property int rank:index===0?(s.bladeRank||0):index===1?(s.vigorRank||0):(s.guardRank||0)
                    property color tone:["#ce946a","#a7c08a","#8cb9d8"][index]
                    property var ranks:[ [win.translate("+6% damage"),win.translate("+12% damage"),win.translate("+18% damage"),win.translate("Skills cost 3 less stamina"),win.translate("Third basic hit refunds 2 stamina")],[win.translate("+3 stamina / second"),win.translate("+6 stamina / second"),win.translate("+9 stamina / second"),win.translate("Ground dodge costs 3 less"),win.translate("Exceed refunds 2 stamina")],[win.translate("0.28 s parry window"),win.translate("0.32 s parry window"),win.translate("0.36 s parry window"),win.translate("Parry costs 3 less stamina"),win.translate("Successful parry refunds 3 stamina")] ][index]
                    width:275; height:344; color:"#de211c28"
                    Text { x:10; y:12; width:255; horizontalAlignment:Text.AlignHCenter; text:[win.translate("BLADE MASTERY"),win.translate("ENDURANCE"),win.translate("PERFECT GUARD")][index]; color:branchCard.tone; font.family:"Georgia"; font.pixelSize:17; font.bold:true }
                    Text { x:10; y:40; width:255; text:win.translate("RANK ")+branchCard.rank+" / 5"; color:"#cdbba7"; font.pixelSize:12; horizontalAlignment:Text.AlignHCenter }
                    Column { x:10; y:65; spacing:5
                        Repeater { model:5
                            delegate:Rectangle { required property int index; width:255; height:36; radius:3; color:index<branchCard.rank?"#37313a":"#211d27"; border.color:index<branchCard.rank?branchCard.tone:"#4c4048"
                                Text { x:9; anchors.verticalCenter:parent.verticalCenter; text:["I","II","III","IV","V"][index]; width:24; color:index<branchCard.rank?branchCard.tone:"#9b8c88"; font.bold:true; font.pixelSize:13 }
                                Text { x:39; width:207; anchors.verticalCenter:parent.verticalCenter; text:branchCard.ranks[index]; color:index<branchCard.rank?"#e3d0b5":"#b4a59e"; font.pixelSize:11; wrapMode:Text.Wrap }
                            }
                        }
                    }
                    Text { x:8; y:270; width:259; horizontalAlignment:Text.AlignHCenter; text:index===2&&!(s.bladeRank>0)?win.translate("Requires Blade Mastery I"):branchCard.rank>=5?win.translate("SPECIALIZATION COMPLETE"):win.translate("Next rank: 1 point"); color:"#bcaa96"; font.pixelSize:11 }
                    GoldButton { anchors.horizontalCenter:parent.horizontalCenter; y:293; width:228; text:branchCard.rank>=5?win.translate("MAX"):win.translate("Upgrade  •  1 point"); enabled:(s.skillPoints||0)>0&&branchCard.rank<5&&(index!==2||s.bladeRank>0); onClicked:{skills.confirmReset=false;game.Upgrade(branchCard.index)} }
                }
            }
        }
        GoldButton { x:24; y:454; width:260; text:skills.confirmReset?win.translate("Confirm reset?"):win.translate("Reset skills"); enabled:((s.bladeRank||0)+(s.vigorRank||0)+(s.guardRank||0))>0; onClicked:{if(skills.confirmReset){game.ResetSkills();skills.confirmReset=false}else skills.confirmReset=true} }
        Text { x:300; y:466; width:300; text:skills.confirmReset?win.translate("All spent points will be refunded."):win.translate("Choose your specialization."); color:"#bca68c"; font.pixelSize:12; wrapMode:Text.Wrap; horizontalAlignment:Text.AlignHCenter }
        GoldButton { x:610; y:454; width:252; text:win.translate("Return to game  [L]"); onClicked:{game.Menu(-1);keys.forceActiveFocus()} }
    }
    GothicPanel {
        visible:s.page===3; x:75; y:44; width:850; height:512
        Text { x:25; y:18; text:win.translate("CONTROLS"); color:"#edcfa1"; font.family:"Georgia"; font.pixelSize:34 }
        Repeater { model:[ ["A / D",win.translate("Move")],[win.translate("Space"),win.translate("Jump / double jump")],[(win.ukrainian?"J / ЛКМ":"J / LMB"),win.translate("Attack / counter")],["Q",win.translate("Spin")],["T / Y",win.translate("Crescent / Pierce")],["U / G",win.translate("Launcher / Parry")],["Shift",win.translate("Dodge / Air dash")],["E","Exceed"],["F",win.translate("Interact / rest")],["H",win.translate("Heal")],["I / L",win.translate("Inventory / Skills")],["R",win.translate("Respawn")],["Esc",win.translate("Pause / Skip scene")],["F11",win.translate("Fullscreen")] ]
            delegate:Rectangle { required property int index; required property var modelData; x:25+(index>=7?405:0); y:82+(index%7)*47; width:395; height:40; color:"#302630"; radius:3; border.color:"#54434b"
                Text { x:12; anchors.verticalCenter:parent.verticalCenter; width:105; text:modelData[0]; color:"#e5c590"; font.bold:true; font.pixelSize:14 }
                Text { x:125; anchors.verticalCenter:parent.verticalCenter; text:modelData[1]; color:"#d2beac"; font.pixelSize:14 }
            }
        }
        Text { x:25; y:418; text:win.translate("Clear the area and reach the right edge to travel automatically."); color:"#bca387"; font.pixelSize:13 }
        GoldButton { anchors.horizontalCenter:parent.horizontalCenter; y:453; text:win.translate("Back"); onClicked:{game.Menu(win.backPage);keys.forceActiveFocus()} }
    }
 }

 Item {
    id: introScreen; anchors.fill:parent; z:2000; opacity:win.splash?1:0; visible:opacity>0
    Behavior on opacity { NumberAnimation { duration:420; easing.type:Easing.InOutQuad } }
    Rectangle { anchors.fill:parent; color:"#0a080e" }
    Image { anchors.horizontalCenter:parent.horizontalCenter; y:132; width:154; height:154; source:win.menuArt+"seal.png"; fillMode:Image.PreserveAspectFit }
    Image { anchors.horizontalCenter:parent.horizontalCenter; y:301; width:510; height:107; source:win.menuArt+"wordmark.png"; fillMode:Image.PreserveAspectFit }
    Text { anchors.horizontalCenter:parent.horizontalCenter; y:428; text:win.translate("A S C E N S I O N"); color:"#bf9c70"; font.pixelSize:15; font.letterSpacing:3 }
    Text { anchors.horizontalCenter:parent.horizontalCenter; y:553; text:win.translate("Press any key or click to skip"); color:"#907e75"; font.pixelSize:12 }
    MouseArea { anchors.fill:parent; enabled:win.splash; acceptedButtons:Qt.AllButtons; onClicked:win.skipIntro() }
 }
 Item {
    id: launch148Overlay; anchors.fill:parent; z:2100; visible:win.pendingLaunch!==0
    Rectangle { anchors.fill:parent; color:"#0d0a11" }
    Image { anchors.horizontalCenter:parent.horizontalCenter; y:160; width:128; height:128; source:win.menuArt+"seal.png"; fillMode:Image.PreserveAspectFit }
    Text { anchors.horizontalCenter:parent.horizontalCenter; y:310; text:win.pendingLaunch===2?win.translate("PREPARING A NEW JOURNEY"):win.translate("RETURNING TO THE KINGDOM"); color:"#e3c79b"; font.family:"Georgia"; font.pixelSize:24 }
    Text { anchors.horizontalCenter:parent.horizontalCenter; y:354; text:win.translate("The Abyss awaits"); font.italic:true; color:"#ad927a"; font.pixelSize:14 }
    Rectangle { x:370; y:390; width:260; height:2; color:"#493b40"; Rectangle { anchors.centerIn:parent; width:90; height:2; color:"#bc915c" } }
    MouseArea { anchors.fill:parent; acceptedButtons:Qt.AllButtons }
 }
 Item {
    id: cinematic
    anchors.fill: parent
    z: 1000
    clip: true
    property int sceneId: s.scene || 0
    property real time: 0
    property real duration: sceneId === 5 ? 40 : sceneId === 1 ? 24 : 18
    property real shotPhase: endingScene ? endingPhase : Bounds.smaller(1, progress*3-beat)
    property real shotEase: shotPhase*shotPhase*(3-2*shotPhase)
    property int cueBeat: endingScene ? endingBeat : beat
    property int playedBeat: -1
    property var chapterNames: ["", win.translate("PROLOGUE / THE GREAT FALL"), win.translate("CHAPTER II / SUNKEN CATHEDRAL"), win.translate("CHAPTER III / BLOODTHORN FOREST"), win.translate("CHAPTER IV / CITADEL OF THE FALLEN"), win.translate("EPILOGUE / NEW KING")]
    property var speakers: [[], [win.translate("NARRATOR"),win.translate("NARRATOR"),win.translate("ASSASSIN")], [win.translate("NARRATOR"),win.translate("LAST PRAYER"),win.translate("ASSASSIN")], [win.translate("NARRATOR"),win.translate("MEMORY"),win.translate("ASSASSIN")], [win.translate("NARRATOR"),"FALLEN KING",win.translate("ASSASSIN")], [], [win.translate("ROYAL ORDERS"),win.translate("ROYAL ORDERS"),win.translate("ROYAL ORDERS")], [win.translate("A MONK'S PRAYER"),win.translate("A MONK'S PRAYER"),win.translate("A MONK'S PRAYER")], [win.translate("TORN JOURNAL"),win.translate("TORN JOURNAL"),win.translate("TORN JOURNAL")], ["FALLEN KING","FALLEN KING","FALLEN KING"]]
    property string speaker: endingScene ? ([win.translate("NARRATOR"),win.translate("NARRATOR"),win.translate("ASSASSIN"),win.translate("NARRATOR"),win.translate("EPILOGUE")][endingBeat]) : (speakers[sceneId]?.[beat] || "")
    property real progress: Bounds.smaller(1, time / duration)
    property int beat: Bounds.smaller(2, Math.floor(progress*3))
    property bool ritual: sceneId === 1 && beat < 2
    property bool endingScene: sceneId === 5
    property int endingBeat: Bounds.smaller(4, Math.floor(time / 8))
    property real endingPhase: Bounds.larger(0, Bounds.smaller(1, (time-endingBeat*8)/8))
    property var endingTitles: [win.translate("I — THE FALLEN KING"), win.translate("II — THE LAST TRUTH"), win.translate("III — THE PRICE"), win.translate("IV — THE NEW KING"), win.translate("V — EPILOGUE")]
    property var endingLines: [
        win.translate("The king falls. Beneath the throne, the prison of the Abyss begins to break."),
        win.translate("The Heart of Heaven was never a gift. The broken seal returned you to life."),
        win.translate("ASSASSIN: If the seal demands a keeper, let it be me."),
        win.translate("The seven lights return. A new king binds the darkness to himself."),
        win.translate("The kingdom is saved. The king is not.")
    ]
    property bool flashback: sceneId === 3 && beat === 1
    readonly property bool archive: sceneId >= 6 && sceneId <= 9
    readonly property bool vista: archive ? beat !== 1 : sceneId >= 2 && sceneId <= 4 && beat === 0
    // Opening view and closing detail in panorama coordinates.
    readonly property var shots: ({
        outskirts: [[920, 320], [2330, 245]],
        cathedral: [[1008, 383], [2818, 239]],
        forest: [[2820, 372], [865, 304]],
        citadel: [[603, 330], [1803, 270]]
    })
    property string locationArt: ritual || flashback || endingScene || sceneId === 4 || sceneId === 9 ? "citadel" : sceneId === 1 || sceneId === 6 ? "outskirts" : sceneId === 2 || sceneId === 7 ? "cathedral" : "forest"
    property var captions: [[],
        [win.translate("Seven gods forged the Heart of Heaven to imprison the Abyss."), win.translate("The king sought salvation and immortality. His ritual shattered the seal, and the Great Fall began."), win.translate("I remember nothing. Only the ashes, a broken blade, and a road leading to the cathedral.")],
        [win.translate("Beneath the drowned arches, the prayers of the dead still echo."), win.translate("The Heart was not a blessing. It was a prison. The king was warned never to open it."), win.translate("I know these halls. Somewhere beneath the ruins lies the truth.")],
        [win.translate("The roots of the Bloodthorn Forest preserve the memories of the fallen."), win.translate("You served as the royal assassin. You died at the altar when the seal shattered."), win.translate("The Abyss brought me back. I must face the king and learn why.")],
        [win.translate("Above the broken seal, the last king waits in his ruined throne room."), win.translate("You returned, assassin. I tried to save them all. Now I can no longer hold the darkness."), win.translate("Then I will end what we began.")],
        [win.translate("The king falls. The seal begins to fail."), win.translate("You choose to bear the darkness."), win.translate("MystHeaven lives. Its new king will never be free.")],
        [win.translate("Assassin, return to the citadel before the last bell. Bring the key I gave you."), win.translate("When the monks begin to sing, lock the chapel doors from the outside."), win.translate("Even if you hear my voice begging you to open them.")],
        [win.translate("Water rose over the altar steps. We sang until only Brother Ilan could still draw breath."), win.translate("Through the door I heard a key turn. The assassin had come back for us."), win.translate("Gods, forgive me. I told him where the king had hidden the Heart.")],
        [win.translate("The roots still hold the shape of his hand. I found a chapel key between the fingers."), win.translate("I watched the assassin die at the altar. I closed those fingers myself."), win.translate("This morning the roots opened. A trail of wet footprints led back to the ashes.")],
        [win.translate("I heard you turn the key. For one breath I thought you had come to kill me."), win.translate("You carried the monks out first. I had forgotten a man could disobey me out of kindness."), win.translate("The Heart needs a keeper. If you take my place, leave the doors open.")]]
    visible: sceneId > 0
    onSceneIdChanged: { time = 0; playedBeat = -1 }
    FrameAnimation {
        running: cinematic.visible && win.active && !s.traveling
        onTriggered: {
            cinematic.time += Bounds.smaller(0.10, Bounds.larger(0,frameTime))
            if (cinematic.cueBeat !== cinematic.playedBeat) {
                cinematic.playedBeat = cinematic.cueBeat
                game.SceneCue(cinematic.sceneId, cinematic.cueBeat)
            }
            if (cinematic.time >= cinematic.duration && cinematic.sceneId > 0) {
                game.Dismiss()
                Qt.callLater(function() { keys.forceActiveFocus() })
            }
        }
    }
    Rectangle { anchors.fill: parent; color: "#09070d" }
    Loader {
        anchors.fill: parent
        active: cinematic.visible && cinematic.vista
        sourceComponent: Item {
            id: memory
            readonly property var focusPoint: cinematic.shots[cinematic.locationArt][cinematic.beat === 2 ? 1 : 0]
            scale: (cinematic.beat === 2 ? 1.19 : 1.01) + 0.09*cinematic.shotEase
            SharpImage {
                id: vistaArt
                width: cinematic.locationArt === "citadel" ? 2600 : 3500
                height: 770
                x: 500-memory.focusPoint[0] + (cinematic.shotEase-0.5)*75
                y: 266-memory.focusPoint[1] - cinematic.shotEase*22
                source: win.hdArt + cinematic.locationArt + ".png"
                sharpness: 0.42
            }
            LivingSky {
                anchors.fill: parent
                visible: win.s.effects
                seconds: cinematic.time
                background: cinematic.locationArt
                horizon: vistaArt
                artwork: vistaArt.texture
                assets: win.base
                economical: win.economical
            }
        }
    }
    SharpImage {
        visible: cinematic.visible && !cinematic.vista
        height: 600 + 32*cinematic.shotEase
        width: height*3
        x: (parent.width-width)/2 + (cinematic.beat===1 ? -1 : 1)*56*(cinematic.shotEase-0.5)
        // Hold the painted floor under the actors during the push-in.
        y: 466 - height*(cinematic.locationArt === "citadel" ? 0.80 : 0.845)
        source: cinematic.visible ? win.envScene(cinematic.locationArt, "cinema") : ""
        opacity: cinematic.ritual && cinematic.beat === 1 ? 0.63 : 0.92
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: "#a508060e" }
            GradientStop { position: 0.55; color: "#1809070e" }
            GradientStop { position: 1; color: "#df08060b" }
        }
    }
    Repeater {
        model: s.effects ? 18 : 0
        delegate: Rectangle {
            required property int index
            x: (index * 137 + cinematic.time * (6 + index % 5)) % 1000
            y: 505 - ((index * 83 + cinematic.time * (10 + index % 4)) % 450)
            width: 2 + index % 2; height: width; radius: width / 2
            color: cinematic.ritual ? "#df705e" : "#dfc39a"
            opacity: 0.18 + 0.25 * Math.pow(Math.sin(cinematic.time + index), 2)
        }
    }

    Image {
        visible: kingShot.visible
        x: kingShot.x + 46; y: 438; width: 157; height: 34
        source: win.base+"lighting145/contact.png"
        opacity: kingShot.opacity*0.85
    }
    Image {
        id: kingShot
        visible: !cinematic.vista && (cinematic.ritual || cinematic.endingScene || cinematic.sceneId === 4 || cinematic.flashback || cinematic.sceneId === 9)
        x: cinematic.endingScene ? 540 : 555
        y: 255; width: 245; height: 245
        source: win.enemyArt + "king/" + (cinematic.endingScene ? "death"+Bounds.smaller(2,Math.floor(cinematic.time*1.5)) : "idle"+(Math.floor(cinematic.time*4)%4)) + ".png"
        opacity: cinematic.endingScene ? Bounds.larger(0,1-cinematic.time/8) : 1
        fillMode: Image.PreserveAspectFit
        mirror: true; smooth: true
    }

    Item {
        id: seal
        x: 500-110 + (cinematic.endingScene ? bind*22 : 0); y: 220-110 + (cinematic.endingScene ? bind*115 : 0); width:220; height:220
        Image {
            anchors.centerIn: parent; width: 212; height: 212
            source: win.fxBase + (seal.broken || (cinematic.endingScene && seal.bind<0.7) ? "crimson.png" : "gold.png")
            opacity: 0.28+0.12*Math.sin(cinematic.time*2.2); smooth: true
        }
        visible: cinematic.ritual || cinematic.flashback || cinematic.endingScene || (cinematic.sceneId === 8 && !cinematic.vista)
        property bool broken: cinematic.ritual && cinematic.beat===1 || cinematic.flashback || cinematic.sceneId === 8
        property real bind: cinematic.endingScene ? Bounds.larger(0,Bounds.smaller(1,(cinematic.time-16)/13)) : 0
        property color energy: broken || (cinematic.endingScene && bind < 0.7) ? "#e64258" : "#e6c58b"
        Repeater {
            model: 3
            delegate: Rectangle {
                required property int index
                property real phase: (cinematic.time*0.55+index/3)%1
                anchors.centerIn: parent
                width: (42+phase*150)*(1-seal.bind*0.45); height: width; radius: width/2
                color: "transparent"; border.width: 2; border.color: seal.energy
                opacity: (1-phase)*0.6
            }
        }
        Rectangle {
            anchors.centerIn: parent; width: 40*(1-seal.bind*0.65); height: width; rotation: 45
            color: seal.energy; border.color: "#fff0d0"; border.width: 2
            opacity: 0.72+0.23*Math.sin(cinematic.time*6)
        }
        Repeater {
            model: 7
            delegate: Rectangle {
                required property int index
                property real angle: index*2*Math.PI/7+cinematic.time*(seal.broken ? 0.85 : 0.16)
                property real orbit: (seal.broken ? 65+20*Math.sin(cinematic.time*3+index) : 65)*(1-seal.bind*0.65)
                x: 104+Math.cos(angle)*orbit; y: 104+Math.sin(angle)*orbit
                width: 12; height: 12; rotation: 45
                color: seal.energy; border.color: "#fff0cb"; opacity: seal.broken ? 0.35+0.3*Math.sin(cinematic.time*5+index) : 0.9
            }
        }
    }
    Image {
        visible: monkShot.visible
        x: 544; y: 239; width: 300; height: 265
        source: win.base+"lighting145/halo_cold.png"
        opacity: monkShot.opacity*(0.63+0.08*Math.sin(cinematic.time*2))
    }
    Image {
        id: monkShot
        visible: !cinematic.vista && (cinematic.sceneId === 2 || cinematic.sceneId === 7)
        x: 585; y: 274; width: 220; height: 231
        source: win.base+"enemy_frames/faceless_monk/idle"+(Math.floor(cinematic.time*4)%8)+".png"
        opacity: cinematic.sceneId === 2 ? Bounds.smaller(1,1.6-cinematic.progress*1.25) : 0.98
        fillMode: Image.PreserveAspectFit; smooth: true
    }
    Image {
        visible: sceneHero.visible
        x: sceneHero.x + 34; y: sceneHero.y + 143
        width: 128; height: 24
        source: win.base+"lighting145/contact.png"
        opacity: 0.9
    }
    HeroAtlas {
        id: sceneHero
        visible: !cinematic.ritual && !cinematic.vista
        property bool walking: cinematic.endingScene ? cinematic.time >= 10 && cinematic.time < 18 : cinematic.sceneId === 4 ? cinematic.time < 6 : cinematic.time > 1 && cinematic.time < 5 && cinematic.sceneId !== 1
        property real travel: cinematic.endingScene ? Bounds.larger(0,Bounds.smaller(1,(cinematic.time-10)/8)) : Bounds.larger(0,Bounds.smaller(1,(cinematic.time-1)/5))
        property bool kneeling: (cinematic.endingScene && cinematic.time >= 18 && cinematic.time < 24) || cinematic.sceneId === 1 && cinematic.beat===2 && cinematic.shotPhase<0.4 || cinematic.flashback || cinematic.sceneId === 8
        x: cinematic.endingScene ? 175+travel*245 : 200+travel*115
        y: cinematic.endingScene ? 312-travel*22 : 312
        width: 205; height: 155
        assetRoot: win.equippedHeroArt()
        spritePose: kneeling ? "rest" : walking ? "run" : "idle"
        spriteFrame: kneeling ? 3 : walking ? Math.floor(cinematic.time*24)%12 : Math.floor(cinematic.time*8/2.6)%8
    }

    Item {
        visible: cinematic.endingScene && cinematic.time >= 20
        x: sceneHero.x+sceneHero.width/2-75; y: sceneHero.y-15; width:150; height:170
        opacity: Bounds.larger(0,Bounds.smaller(1,(cinematic.time-20)/4))
        Repeater {
            model: 12
            delegate: Rectangle {
                required property int index
                property real phase: (cinematic.time*0.45+index/12)%1
                x: 75+Math.sin(index*2.4+cinematic.time*2)*(35+phase*35)
                y: 150-phase*155; width: 3; height: 12; radius: 2
                color: "#e85270"; opacity: 1-phase
            }
        }
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: -12; text: "♛"; font.pixelSize: 38; color: "#e4c58b"; opacity: Bounds.larger(0,Bounds.smaller(1,(cinematic.time-26)/3)) }
    }
    Rectangle {
        anchors.fill: parent; color: "#e94959"
        opacity: cinematic.ritual && cinematic.beat===1 ? Bounds.larger(0,1-Math.abs(cinematic.shotPhase-0.26)*8)*0.42 : 0
    }

    Rectangle {
        anchors.fill: parent; color: cinematic.time < 24 ? "#8e102e" : "#e6c58b"
        visible: cinematic.endingScene
        opacity: 0.25 * Bounds.larger(0, 1-Math.abs(cinematic.time-24)/1.5)
    }
    Rectangle {
        anchors.fill: parent; color: "#09070c"
        visible: cinematic.endingScene && cinematic.endingBeat === 4
        opacity: Bounds.smaller(0.92, cinematic.endingPhase*2)
    }
    Rectangle { anchors.fill: parent; color: "#08060b"; opacity: 0.92*Bounds.larger(0,1-cinematic.shotPhase*12,1-(1-cinematic.shotPhase)*12) }
    Rectangle { x:0; y:0; width:parent.width; height:66; color:"#09070c" }
    Rectangle { x:0; y:parent.height-118; width:parent.width; height:118; color:"#09070c" }
    Rectangle { x:24; y:65; width:952; height:1; color:"#745a41" }
    Rectangle { x:24; y:parent.height-118; width:952; height:1; color:"#745a41" }
    Text {
        x:26; y:10; width:740; elide:Text.ElideRight
        text: cinematic.sceneId<=5 ? (cinematic.chapterNames[cinematic.sceneId] || "") : win.translate("ARCHIVE / FOUND DOCUMENT")
        color:"#aa8d69"; font.family:"Georgia"; font.pixelSize:11; font.letterSpacing:2
    }
    Text {
        x:26; y:29; width:740; elide:Text.ElideRight
        text: cinematic.endingScene ? cinematic.endingTitles[cinematic.endingBeat] : (cinematic.sceneId<=5 ? (cinematic.chapterNames[cinematic.sceneId] || "MYSTHEAVEN") : win.translate(cinematic.speaker))
        color:"#e6c79c"; font.family:"Georgia"; font.pixelSize:24
    }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter; y: 491
        text: win.translate(cinematic.speaker); color: cinematic.speaker==="FALLEN KING" ? "#db8078" : "#c6a474"
        font.family:"Georgia"; font.pixelSize:13; font.letterSpacing:2
        opacity: Bounds.smaller(1, cinematic.shotPhase*9, (1-cinematic.shotPhase)*9)
    }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter; y: 514; width: 820
        text: cinematic.endingScene ? cinematic.endingLines[cinematic.endingBeat] : cinematic.sceneId > 0 && cinematic.sceneId < cinematic.captions.length ? cinematic.captions[cinematic.sceneId][cinematic.beat] : ""
        opacity: Bounds.smaller(1, cinematic.shotPhase*9, (1-cinematic.shotPhase)*9)
        color: "#f0dfc6"; font.pixelSize: 19; horizontalAlignment: Text.AlignHCenter; wrapMode: Text.WordWrap
    }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter; y: 262
        visible: cinematic.endingScene && cinematic.endingBeat === 4
        text: "MYSTHEAVEN"; font.family:"Georgia"; font.pixelSize: 48; color:"#e9cb91"
        opacity: Bounds.smaller(1,cinematic.endingPhase*4)
    }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter; y: 325
        visible: cinematic.endingScene && cinematic.endingBeat === 4
        text: win.translate("N E W   K I N G"); font.family:"Georgia"; font.pixelSize: 22; color:"#c6a474"
        opacity: Bounds.smaller(1,cinematic.endingPhase*4)
    }
    Row {
        anchors.horizontalCenter: parent.horizontalCenter; y: 578; spacing: 5
        Repeater {
            model: cinematic.endingScene ? 5 : 3
            delegate: Rectangle {
                id: sceneSegment
                required property int index
                width: 83; height: 3; radius: 1; color:"#382e34"
                Rectangle { width: parent.width*(sceneSegment.index<cinematic.cueBeat?1:sceneSegment.index===cinematic.cueBeat?cinematic.shotPhase:0); height:parent.height; color:"#c2a16c" }
            }
        }
    }
    Text { x: 26; y: 575; text:win.translate("ESC  /  SKIP"); color:"#8c7c70"; font.pixelSize:10 }
    Rectangle {
        anchors.fill: parent; color: "#09070c"
        opacity: Bounds.larger(0,1-cinematic.time/1.1,1-(cinematic.duration-cinematic.time)/1.2)
    }
    MouseArea { anchors.fill: parent; acceptedButtons: Qt.AllButtons; onWheel: function(wheel) { wheel.accepted = true } }
    GoldButton {
        anchors.right: parent.right; anchors.top: parent.top; anchors.margins: 12
        implicitWidth: 145; implicitHeight: 35; font.pixelSize: 14
        text: cinematic.endingScene && cinematic.time >= 32 ? win.translate("Journey record") : win.translate("Skip scene")
        onClicked: { if (cinematic.sceneId > 0 && !s.traveling) game.Dismiss(); Qt.callLater(function(){ keys.forceActiveFocus() }) }
    }
 }
 }
 }
 Item {
    id: journey
    anchors.fill: parent; z: 10000
    visible: s.traveling === true
    property real t: s.travelTime || 0
    property real progress: Bounds.larger(0, Bounds.smaller(1, (t - 0.4) / 2.25))
    property real pan: progress*progress*(3-2*progress)
    property real fade: Bounds.larger(0,Bounds.smaller(1,(t-0.4)/0.35,(3.0-t)/0.35))
    property int destination: s.travelDestination || 1
    property var names: ["", win.translate("ASHEN OUTSKIRTS"), win.translate("SUNKEN CATHEDRAL"), win.translate("BLOODTHORN FOREST"), win.translate("CITADEL OF THE FALLEN")]
    property var arts: ["", "outskirts", "cathedral", "forest", "citadel"]
    Rectangle { anchors.fill: parent; color: "black"; opacity: Bounds.larger(0, Bounds.smaller(1, s.travelFade || 0)) }
    Item {
        width: 1000; height: 600; anchors.centerIn: parent
        scale: Bounds.smaller(journey.width / width, journey.height / height)
        clip: true
        opacity: journey.fade*journey.fade*(3-2*journey.fade)
        visible: opacity > 0
        Image {
            width: 1500; height: 600
            x: -journey.pan * 350
            source: win.envScene(journey.arts[journey.destination], "sky")
            fillMode: Image.PreserveAspectCrop; smooth: true
        }
        Rectangle { anchors.fill: parent; color: "#45090811" }
        Image {
            x: -journey.pan * 300; y: 445; width: 1536; height: 155
            source: win.envTerrain(journey.arts[journey.destination], "floor")
            fillMode: Image.Tile; smooth: false
        }
        HeroAtlas {
            x: 155 + journey.pan * 510; y: 445 - height; width: 190; height: 144
            assetRoot: win.equippedHeroArt()
            spritePose: "run"; spriteFrame: Math.floor(journey.t * 24) % 12
        }
        Rectangle { anchors.top: parent.top; width: parent.width; height: 58; color: "#09070c" }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 85; color: "#09070c" }
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: 19; text: win.translate("CHAPTER 0") + journey.destination + win.translate("  /  THE JOURNEY CONTINUES"); color: "#d9bc90"; font.family: "Georgia"; font.pixelSize: 18; font.letterSpacing: 2 }
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: 526; text: journey.names[journey.destination] || ""; color: "#ead6b4"; font.family: "Georgia"; font.pixelSize: 26 }
        Text { anchors.horizontalCenter: parent.horizontalCenter; y: 559; text: (["", win.translate("Among the ashes"), win.translate("Where the dead still pray"), win.translate("Where memory takes root"), win.translate("Where the seal awaits")][journey.destination] || ""); color: "#aa9381"; font.family: "Georgia"; font.pixelSize: 13; font.italic:true }
        Rectangle { x: 320; y: 584; width: 360; height: 2; color: "#443842"
            Rectangle { width: parent.width * journey.progress; height: 2; color: "#c9a56b" }
        }
    }
    MouseArea { anchors.fill: parent; acceptedButtons: Qt.AllButtons; onWheel: function(wheel) { wheel.accepted = true } }
    GoldButton {
        anchors.top: parent.top; anchors.right: parent.right; anchors.margins: 20
        implicitWidth: 150; implicitHeight: 38; font.pixelSize: 15
        text: win.translate("Skip journey")
        visible: journey.t < 3.0
        onClicked: game.Dismiss()
    }
 }
 Dialog {
    id: confirm
    title: win.translate("Start a new game?")
    standardButtons: Dialog.Yes | Dialog.No
    modal: true
    anchors.centerIn: parent
    onOpened: {
        standardButton(Dialog.Yes).text = win.translate("Yes")
        standardButton(Dialog.No).text = win.translate("No")
    }
    onAccepted: {
        win.launchGame(2)
        Qt.callLater(function() { keys.forceActiveFocus() })
    }
    onRejected: Qt.callLater(function() { keys.forceActiveFocus() })
 }
}
