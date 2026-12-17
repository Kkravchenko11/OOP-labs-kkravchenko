#include "WorldTests.h"
#include <QtTest>
#include <cmath>

using namespace std;

QTEST_GUILESS_MAIN(WorldTests)

namespace
{
const QStringList regions = {"outskirts", "cathedral", "forest", "citadel"};

QString readText(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        qFatal("Cannot read %s", qPrintable(path));
    return QString::fromUtf8(file.readAll());
}

QString section(const QString &text, const QString &start, const QString &stop)
{
    const auto first = text.indexOf(start);
    const auto last = text.indexOf(stop, first + start.size());
    if (first < 0 || last < 0)
        qFatal("Missing QML section %s ... %s", qPrintable(start), qPrintable(stop));
    return text.mid(first, last - first);
}

void checkPng(const QString &path, int width, int height, bool rgba = false)
{
    QFile file(path);
    QVERIFY2(file.open(QIODevice::ReadOnly), qPrintable(path));
    const auto header = file.read(26);
    QCOMPARE(header.size(), 26);
    QCOMPARE(header.left(8), QByteArray::fromHex("89504e470d0a1a0a"));
    QCOMPARE(qFromBigEndian<quint32>(header.constData() + 16), quint32(width));
    QCOMPARE(qFromBigEndian<quint32>(header.constData() + 20), quint32(height));
    if (rgba)
        QCOMPARE(header.at(25), char(6));
}
}

void WorldTests::initTestCase()
{
    qml = readText("Main.qml");
    QJSEngine::setObjectOwnership(this, QJSEngine::CppOwnership);
    QJSEngine::setObjectOwnership(&bounds, QJSEngine::CppOwnership);
    globals.setProperty("Bounds", engine.newQObject(&bounds));
    globals.setProperty("game", engine.newQObject(this));
    globals.setProperty("win", globals);

    // Exercise the production functions without starting the game or touching saves.
    for (const QString name : {"ukrainianStrings", "englishNames", "sceneryPools", "groundSizes"})
    {
        const QString marker = "property var " + name + ": (";
        const auto text = section(qml, marker, "})").mid(marker.size()) + "}";
        const auto table = QJsonDocument::fromJson(text.toUtf8());
        QVERIFY2(table.isObject(), qPrintable(name));
        globals.setProperty(name, engine.toScriptValue(table.object()));
    }
    const QString functions = section(qml, " function translate(", " property int geometryKey:")
        + section(qml, " function refreshGeometry(", " property string rewardMessage:")
        + section(qml, " function atmosphereDelta(", " property int sceneryPage:");
    const auto result = engine.evaluate(functions, "Main.qml");
    QVERIFY2(!result.isError(), qPrintable(result.toString()));
}

void WorldTests::init()
{
    cues = 0;
    state = engine.toScriptValue(QVariantMap{{"session", true}, {"alive", true}, {"level", 1},
                                            {"page", -1}, {"scene", 0}, {"traveling", false},
                                            {"inventory", false}, {"feet", 500}});
    globals.setProperty("s", state);
    globals.setProperty("geometryKey", -1);
    globals.setProperty("sceneryPage", -99);
    globals.setProperty("geometrySpans", engine.newArray());
    globals.setProperty("breakables", engine.newArray());
    globals.setProperty("broken", engine.newObject());
    globals.setProperty("lastDecorStrike", -1);
}

QJSValue WorldTests::call(const QString &name, const QJSValueList &args)
{
    auto result = globals.property(name).call(args);
    if (result.isError())
        qFatal("%s: %s", qPrintable(name), qPrintable(result.toString()));
    return result;
}

void WorldTests::localization()
{
    globals.setProperty("ukrainian", false);
    QCOMPARE(call("translate", {"Settings"}).toString(), "Settings");
    QCOMPARE(call("translate", {"Попелястий бродяга"}).toString(), "Ashen wanderer");
    globals.setProperty("ukrainian", true);
    QCOMPARE(call("translate", {"Settings"}).toString(), "Налаштування");
    QCOMPARE(call("translate", {"Old sword"}).toString(), "Старий меч");
    QCOMPARE(call("translate", {"Unknown value"}).toString(), "Unknown value");
    QCOMPARE(call("translate", {QJSValue::NullValue}).toString(), "");
    QCOMPARE(call("translateNotice", {"Loot: Ashguard armor + Emberfang sword (save failed)"}).toString(),
             "Здобич: Броня попелястої варти + Меч вогняного ікла (помилка збереження)");
    QCOMPARE(call("translateNotice", {"Save failed"}).toString(), "Не вдалося зберегти");
    globals.setProperty("ukrainian", false);
    QCOMPARE(call("translateNotice", {"Loot: Ashguard armor"}).toString(), "Loot: Ashguard armor");
}

void WorldTests::groundPlacement()
{
    const QList<int> residents{1480, 3690, 6200};
    const QList<int> crates{460, 780, 1050, 1760, 2180, 2830, 3500, 4050, 4920, 5480};
    QVariantList breakables;
    for (int x : crates)
        breakables.append(QVariantMap{{"x", x}});
    globals.setProperty("breakables", engine.toScriptValue(breakables));
    for (int i = 0; i < 3; ++i)
    {
        const int width = 6000 + i * 1000;
        const QList<int> items{180, 320, width / 2, width - 100};
        QVariantList objects;
        for (int x : items)
            objects.append(QVariantMap{{"x", x}, {"feet", 500}});
        state.setProperty("objects", engine.toScriptValue(objects));
        state.setProperty("level", i + 1);
        state.setProperty("worldWidth", width);
        state.setProperty("residentX", residents.at(i));
        state.setProperty("background", regions.at(i));
        call("rebuildScenery");
        const auto props = globals.property("groundScenery").toVariant().toList();
        QVERIFY(props.size() >= width / 185);
        double end = 0;
        bool hasDecor = false;
        for (const auto &entry : props)
        {
            const auto prop = entry.toMap();
            const double x = prop.value("x").toDouble();
            const double w = prop.value("w").toDouble();
            QVERIFY(x - w / 2 > end && x + w / 2 < width);
            end = x + w / 2;
            QVERIFY(std::abs(x - residents.at(i)) >= w / 2 + 43);
            for (int crate : crates)
                QVERIFY(std::abs(crate - x) >= w / 2 + 28);
            for (int item : items)
                QVERIFY(std::abs(item - x) >= w / 2 + 46);
            if (prop.value("lamp").toBool())
                continue;
            const auto name = prop.value("name").toString();
            hasDecor |= name.contains(QRegularExpression("citadel_decor2_part0|forest_decor2|outskirts_decor1|cathedral_decor0"));
            const auto size = globals.property("groundSizes").property(name);
            const int originalWidth = size.property(0).toInt();
            const int originalHeight = size.property(1).toInt();
            checkPng("assets/ground1664/" + name + ".png", originalWidth, originalHeight);
            QVERIFY(w <= originalWidth);
            QVERIFY(std::abs(w * originalHeight / originalWidth - prop.value("h").toDouble()) < 1e-8);
            if (name.startsWith("outskirts_decor2"))
                QVERIFY(w <= 52);
        }
        QVERIFY(hasDecor);
    }
    state.setProperty("level", 4);
    state.setProperty("background", "citadel");
    state.setProperty("worldWidth", 3000);
    state.setProperty("objects", engine.newArray());
    call("rebuildScenery");
    QCOMPARE(globals.property("groundScenery").property("length").toInt(), 0);
    state.setProperty("session", false);
    state.setProperty("level", 1);
    call("rebuildScenery");
    QCOMPARE(globals.property("groundScenery").property("length").toInt(), 0);
}

void WorldTests::attack(double position, int sequence, bool right, double progress)
{
    state.setProperty("attacking", true);
    state.setProperty("attackSequence", sequence);
    state.setProperty("attackProgress", progress);
    state.setProperty("attackRight", right);
    state.setProperty("px", position);
    call("updateScenery");
}

bool WorldTests::broken() const
{
    return globals.property("broken").property(0).toBool();
}

void WorldTests::sceneryAttacks()
{
    for (int level = 1; level <= 4; ++level)
    {
        state.setProperty("inventory", false);
        state.setProperty("level", level);
        const int width = level == 4 ? 3000 : 5000 + level * 1000;
        QVariantList spans;
        double start = 0;
        for (int i = 0; level < 4 && i < 3; ++i)
        {
            const double edge = 1250 + i * (width - 1800) / 3.0;
            spans.append(QVariantMap{{"start", start}, {"end", edge}});
            start = edge + 105;
        }
        spans.append(QVariantMap{{"start", start}, {"end", width}});
        globals.setProperty("geometrySpans", engine.toScriptValue(spans));
        call("resetScenery");
        const auto props = globals.property("breakables").toVariant().toList();
        QVERIFY(!props.isEmpty());
        for (const auto &prop : props)
        {
            const double center = prop.toMap().value("x").toDouble();
            bool supported = false;
            for (const auto &span : spans)
            {
                const auto floor = span.toMap();
                supported |= center - 35 > floor.value("start").toDouble()
                          && center + 35 < floor.value("end").toDouble();
            }
            QVERIFY(supported);
        }
        const double x = props.first().toMap().value("x").toDouble();
        attack(x - 40, 1, true, 0.4);
        QVERIFY(!broken());
        attack(x - 40, 1, false);
        QVERIFY(!broken());
        attack(x - 40, 2);
        QVERIFY(broken());
        call("resetScenery");
        state.setProperty("feet", 330);
        attack(x - 40, 1);
        QVERIFY(!broken());
        state.setProperty("feet", 500);
        attack(x + 40, 2, false);
        QVERIFY(broken());
        call("resetScenery");
        state.setProperty("skill", 2);
        attack(x - 180, 1);
        QVERIFY(broken());
        state.setProperty("skill", 0);
        call("resetScenery");
        state.setProperty("spin", true);
        state.setProperty("spinRadius", 125);
        attack(x + 110, 1);
        QVERIFY(broken());
        state.setProperty("spin", false);
        call("resetScenery");
        attack(x - 120, 1);
        QVERIFY(!broken());
        attack(x - 10, 1);
        QVERIFY(!broken());
        attack(x - 10, 2);
        QVERIFY(broken());
        call("resetScenery");
        QVERIFY(!broken());
        state.setProperty("inventory", true);
        attack(x - 40, 1);
        QVERIFY(!broken());
    }
}

void WorldTests::geometryUpdates()
{
    state.setProperty("platforms", engine.toScriptValue(QVariantList{
        QVariantMap{{"x", 300}, {"y", 400}, {"width", 150}}}));
    state.setProperty("floorSpans", engine.toScriptValue(QVariantList{
        QVariantMap{{"start", 0}, {"end", 6000}}}));
    state.setProperty("gaps", engine.newArray());
    call("handleState");
    QCOMPARE(globals.property("geometryKey").toInt(), 1);
    const auto geometry = globals.property("geometryPlatforms");
    const auto first = globals.property("breakables").property(0);
    QVERIFY(first.isObject());
    state.setProperty("px", first.property("x").toNumber() - 40);
    state.setProperty("attacking", true);
    state.setProperty("attackRight", true);
    state.setProperty("attackSequence", 1);
    state.setProperty("attackProgress", 0.45);
    call("handleState");
    QCOMPARE(cues, 0);
    state.setProperty("attackProgress", 0.46);
    call("handleState");
    QCOMPARE(cues, 1);
    QVERIFY(broken());
    call("handleState");
    QCOMPARE(cues, 1);
    QVERIFY(globals.property("geometryPlatforms").strictlyEquals(geometry));
    state.setProperty("page", 0);
    call("handleState");
    QVERIFY(!broken());
    state.setProperty("attacking", false);
    state.setProperty("page", -1);
    state.setProperty("level", 2);
    state.setProperty("platforms", engine.newArray());
    state.setProperty("floorSpans", engine.toScriptValue(QVariantList{
        QVariantMap{{"start", 0}, {"end", 7000}}}));
    call("handleState");
    QCOMPARE(globals.property("geometryKey").toInt(), 2);
    QCOMPARE(globals.property("geometryPlatforms").property("length").toInt(), 0);
    QVERIFY(!broken());
    state.setProperty("session", false);
    call("handleState");
    QCOMPARE(globals.property("geometryKey").toInt(), 0);
    QCOMPARE(globals.property("breakables").property("length").toInt(), 0);
}

void WorldTests::parallax()
{
    for (int world : {6500, 7500, 3500})
    {
        const int span = world - 1000;
        const auto progress = [&](double x) {
            return call("parallaxProgress", {x, world, 1000}).toNumber();
        };
        QCOMPARE(progress(-200), 0.0);
        QCOMPARE(progress(span + 200), 1.0);
        const QList<int> widths = world == 3500 ? QList<int>{2600, 3200, 3900}
                                                : QList<int>{3500, 4200, 5000};
        auto checkCamera = [&](double camera) {
            double previous = 1;
            for (int width : widths)
            {
                const double pos = call("parallaxOffset", {progress(camera), width, 1000}).toNumber();
                const double next = call("parallaxOffset", {progress(camera + 0.25), width, 1000}).toNumber();
                QVERIFY(pos <= 0 && pos + width >= 1000 - 1e-9);
                QVERIFY(next <= pos && pos - next < 1);
                QVERIFY(camera == 0 || pos < previous);
                previous = pos;
            }
        };
        for (int camera = 0; camera <= span; camera += 7)
            checkCamera(camera);
        checkCamera(100);
        checkCamera(span);
    }
    QCOMPARE(call("parallaxProgress", {0, 1000, 1000}).toNumber(), 0.0);
    QCOMPARE(call("parallaxProgress", {QJSValue(), QJSValue(), 1000}).toNumber(), 0.0);
    QCOMPARE(qml.count("x: win.parallaxOffset(stage.parallaxProgress, width, stage.width)"), 3);
    for (const QString id : {"parallaxMid", "parallaxNear"})
    {
        const auto block = section(qml, "id: " + id, "\n }");
        QVERIFY(block.contains("visible: panorama.visible && win.s.level !== 4"));
        QVERIFY(!block.contains("s.effects"));
        QVERIFY(block.contains("asynchronous: true"));
    }
    QVERIFY(!qml.contains("id: depth163"));
    QVERIFY(qml.contains("source: win.hdArt+win.s.background+\".png\""));
    for (const auto &region : regions)
    {
        const bool boss = region == "citadel";
        checkPng("assets/world167/" + region + "_mid.png", boss ? 2560 : 3360, 264, true);
        checkPng("assets/world167/" + region + "_near.png", boss ? 3120 : 4000, 480, true);
        checkPng("assets/hd/" + region + ".png", boss ? 5200 : 7000, 1540);
    }
}

void WorldTests::atmosphere()
{
    QCOMPARE(call("atmosphereDelta", {-0.1}).toNumber(), 0.0);
    QCOMPARE(call("atmosphereDelta", {0.3}).toNumber(), 0.05);
    QCOMPARE(call("atmosphereDelta", {1.0 / 60}).toNumber(), 1.0 / 60);
    for (int camera : {0, 600, 1000, 2500, 5000})
    {
        QVERIFY(call("isInView", {camera + 20, 200, 10, 40, -camera, -10, 0}).toBool());
        QVERIFY(!call("isInView", {camera + 1001, 0, 10, 40, -camera, 0, 0}).toBool());
        QVERIFY(call("isInView", {camera + 1001, 0, 10, 40, -camera, 0, 5}).toBool());
        QVERIFY(!call("isInView", {camera + 10, 600, 10, 40, -camera, 0, 0}).toBool());
    }
    const auto cmake = readText("CMakeLists.txt");
    for (const QString shader : {"paintedfire", "paintedsmoke", "forestwind", "cathedralwater", "landmarks"})
    {
        QVERIFY(readText(shader + ".frag").contains("void main("));
        QVERIFY(cmake.contains(shader + ".frag"));
    }
    QVERIFY(qml.contains("asynchronous: sheet.asyncLoad"));
    QVERIFY(qml.contains("asynchronous: true"));
    QVERIFY(qml.contains("if (win.atmosphereSlow >= 2) win.atmosphereLow = true"));
    QVERIFY(qml.contains("if (win.atmosphereFast >= 12) win.atmosphereLow = false"));
    for (const QString id : {"distantDust", "nearDust"})
    {
        const auto start = qml.indexOf("id: " + id);
        QVERIFY(start >= 0);
        const auto part = qml.mid(start, 850);
        QVERIFY(part.contains("fillMode: Image.Tile"));
        QVERIFY(part.contains("visible: panorama.visible && s.effects"));
    }
}

void WorldTests::backgroundTiles()
{
    QVERIFY(!qml.contains(QRegularExpression("loreSites163|lorePanel163|inspectWorld163|F - Inspect")));
    const auto keys = section(qml, "Item {id: keys;", "Item { id: stage;");
    QVERIFY(keys.contains("game.Key(event.key,true,event.isAutoRepeat)"));
    QVERIFY(!keys.contains("Qt.Key_F &&"));
    for (int period : {1024, 1100, 1600, 620})
    {
        const int extent = period == 620 ? 600 : 1000;
        for (int x = -10000; x < 10000; x += 17)
        {
            const double offset = call("wrapOffset", {x, period}).toNumber();
            QVERIFY(offset >= 0 && offset < period);
            QVERIFY(2 * period - offset >= extent);
        }
    }
    const auto fog = section(qml, "id: haze", "id: distantDust");
    const auto dust = section(qml, "id: distantDust", "id: worldViewport");
    QVERIFY(fog.contains("visible: panorama.visible && s.effects"));
    QVERIFY(dust.contains("visible: panorama.visible && s.effects"));
    QVERIFY(!(fog + dust).contains(QRegularExpression("visible:\\s*[^\\n]*reducedEffects")));
    QVERIFY(dust.contains("fillMode: Image.Tile"));
    for (const auto &region : regions)
        for (const QString suffix : {".jpg", "_depth.png", "_haze.png", "_dust_far.png", "_dust_near.png"})
            QVERIFY(QFileInfo("assets/world163/" + region + suffix).size() > 1000);
    const auto files = QDir().entryList({"*.qml"}, QDir::Files);
    for (const auto &file : files)
        QVERIFY(!readText(file).contains("tablet.png"));
}

void WorldTests::fallingParticles()
{
    QVERIFY(!qml.contains(QRegularExpression("liveFlames164|fireArt164|liveArt164|sites164|AnimatedSprite|roof_live\\.png|candle_live\\.png|F - Inspect")));
    QVERIFY(qml.contains("MYSTHEAVEN  /  1.0"));
    const auto wrap = globals.property("wrapOffset");
    const auto offset = [&](double x, int period) {
        return wrap.call({x, period}).toNumber();
    };
    for (int period : {1024, 640})
    {
        const int extent = period == 640 ? 600 : 1000;
        for (double x = -10000; x < 10000; x += 3.17)
        {
            const double value = offset(x, period);
            QVERIFY(value >= 0 && 2 * period - value >= extent);
            QVERIFY(std::abs(offset(x + period, period) - value) < 1e-8);
        }
    }
    constexpr double step = 1.0 / 60;
    for (int speed : {20, 14, 23, 36, 29, 41})
    {
        const auto position = [&](double t) {
            return -offset(-t * speed + 4 * std::sin(t * 0.5), 640);
        };
        for (double t = 0; t < 200; t += step)
        {
            const double delta = offset(position(t + step) - position(t), 640);
            QVERIFY(delta > 0 && delta < 1);
        }
    }
    QCOMPARE(qml.count("fillMode: Image.Tile\n    horizontalAlignment: Image.AlignLeft"), 2);
    QVERIFY(qml.contains("visible: panorama.visible && s.effects && opacity > 0"));
    QVERIFY(qml.contains("property bool cinematicEnabled: !win.economical"));
    for (const auto &region : regions)
        for (const QString suffix : {"far", "near"})
            checkPng("assets/world166/" + region + "_" + suffix + ".png", 1024, 640, true);
    QVERIFY(QFileInfo::exists("assets/world164/cathedral.jpg"));
}
