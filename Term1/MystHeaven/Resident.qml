import MystHeaven.GameMath
import QtQuick

Item {
    id: npc
    required property string assets
    required property int region
    required property bool ukrainian
    required property real seconds
    required property bool playing
    required property bool facingLeft
    required property bool nearby
    required property int line
    readonly property bool speaking: line > 0 && !raven
    visible: playing && region >= 1 && region <= 3 && x > -200 && x < 1200
    readonly property bool cawing: playing && raven && line > 0
    property real age: 0
    NumberAnimation on age {
        running: npc.cawing
        from: 0
        to: 1.1
        duration: 1100
    }
    readonly property bool raven: region === 3
    readonly property bool calling: cawing && (age < 0.45 || (age > 0.69 && age < 1.1))

    Image {
        width: npc.raven ? 25 : 50
        height: 12
        x: -width/2
        y: -5
        source: npc.assets+"lighting145/contact.png"
    }
    Item {
        id: actor
        // The hero's idle silhouette occupies 300 of 390 pixels at height 108.
        // Align the soles, not the transparent padding, with the floor.
        readonly property rect crop: npc.region === 1 ? Qt.rect(60, 8, 496, 1000)
                                    : npc.region === 2 ? Qt.rect(590, 8, 368, 1000)
                                    : Qt.rect(1118, 288, 336, 720)
        readonly property real unit: npc.raven ? 64/690 : (108*300/390)/980
        readonly property real centre: npc.region === 1 ? 215 : npc.raven ? 177 : 190
        property real breath: visible ? Math.sin(npc.seconds*2.35) : 0
        transform: Scale {
            xScale: npc.facingLeft ? -1 : 1
            yScale: 1 + 0.007*actor.breath + (npc.calling ? 0.024 : 0)
        }
        SharpImage {
            x: -actor.centre*actor.unit
            y: 1 - (npc.raven ? 705 : 990)*actor.unit
            width: actor.crop.width*actor.unit
            height: actor.crop.height*actor.unit
            source: npc.visible ? npc.assets+"hd/residents.png" : ""
            // Resample the 1536 x 1024 sheet to the hero's texel density.
            // Qt applies sourceClipRect after sourceSize.
            texture.sourceSize: Qt.size(384,256)
            sourceClipRect: Qt.rect(Math.round(actor.crop.x/4),actor.crop.y/4,
                                    actor.crop.width/4,actor.crop.height/4)
            sharpness: 0.88
        }
    }

    // Keep just a fine outline behind each glyph, including on bright sky.
    component Caption: Text {
        renderType: Text.CurveRendering
        horizontalAlignment: Text.AlignHCenter
        style: Text.Outline
        styleColor: "#160e1b"
        font.weight: Font.Medium
        font.pixelSize: 13
        color: "#fff3da"
    }
    Column {
        id: dialogue
        visible: npc.speaking && npc.nearby
        width: 324
        x: Bounds.larger(12-npc.x, -width/2)
        y: -103-height
        spacing: 3
        Caption {
            width: dialogue.width
            color: "#ffda90"
            font.family: "Georgia"
            font.pixelSize: 14
            font.weight: Font.DemiBold
            text: npc.region===1 ? (npc.ukrainian?"Старий коваль":"Old blacksmith") : (npc.ukrainian?"Останній монах":"Last monk")
        }
        Caption {
            width: dialogue.width
            wrapMode: Text.WordWrap
            text: npc.region===1 ? (npc.ukrainian
                ? ["Я кував дзвони для столиці. У ніч падіння всі сім задзвонили самі.","Король розбив печатку. На світанку від міста лишився попіл, а в горні ще жевріло вугілля."]
                : ["I cast the bells of the capital. On the night of the Fall, all seven rang on their own.","The king broke the seal. By dawn the city was ash. The coals in my forge were still warm."])[npc.line===2?1:0]
                : (npc.ukrainian ? ["Сім богів замкнули Безодню в Серці Небес. Кожен удар Серця тримає двері зачиненими.","Тепер чуєш другий удар? Це пульс хранителя. Без живого серця печатка не встоїть."]
                : ["Seven gods locked the Abyss inside the Heart of Heaven. Each beat holds the door shut.","Hear that second beat? The keeper’s pulse. Without a living heart the seal will fail."])[npc.line===2?1:0]
        }
    }
    Caption {
        visible: npc.nearby && (npc.line === 0 || npc.cawing)
        x: -width/2
        y: npc.raven ? -90 : -111
        color: "#ffedc7"
        text: npc.cawing ? (npc.ukrainian ? "Кар-кар" : "Caw-caw")
                         : (npc.ukrainian ? "F — Говорити" : "F — Talk")
    }
}
