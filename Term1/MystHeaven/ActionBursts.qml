import MystHeaven.GameMath
pragma ComponentBehavior: Bound
import QtQuick

Item {
    id: fx
    required property var gameState
    required property string assets
    required property real seconds
    required property bool active
    readonly property bool reflected: !!gameState.counterReady
    readonly property bool dash: !!gameState.airDash || !!gameState.dodging
    property real sparkStart: -10
    property real leafStart: -10
    property point hit
    property point launch
    property int direction: 1
    property int travel: 1

    onReflectedChanged: if (active && reflected) {
        direction = gameState.right ? 1 : -1
        hit = Qt.point(gameState.px + direction*31,gameState.feet-55)
        sparkStart = seconds
    }
    onDashChanged: if (active && dash) {
        travel = (gameState.airDash ? gameState.right : gameState.dodgeRight) ? 1 : -1
        launch = Qt.point(gameState.px,gameState.feet-(gameState.airDash ? 24 : 4))
        leafStart = seconds
    }
    onActiveChanged: if (!active) { sparkStart = -10; leafStart = -10 }

    Item {
        id: sparks
        x: fx.hit.x-fx.gameState.camera; y: fx.hit.y
        readonly property real t: fx.seconds-fx.sparkStart
        visible: fx.active && t < 0.43
        Image {
            anchors.centerIn: parent
            width: 141; height: width
            source: visible ? fx.assets+"lighting145/halo_gold.png" : ""
            opacity: Bounds.larger(0,1-sparks.t*4.2)
        }
        Rectangle {
            width: 23; height: 23; radius: 12
            anchors.centerIn: parent; color: "#fffcca"
            scale: Bounds.larger(0,1-sparks.t*10)
        }
        Repeater {
            model: sparks.visible ? 24 : 0
            delegate: Rectangle {
                required property int index
                readonly property real a: index*2.4
                readonly property real vx: fx.direction*(66+Math.cos(a)*(135+index%6*48))
                readonly property real vy: Math.sin(a)*(138+index%5*52)-90
                readonly property real t: sparks.t
                x: vx*t; y: vy*t+485*t*t
                rotation: Math.atan2(vy+970*t,vx)*180/Math.PI
                width: (15+index%10)*opacity; height: index%3 ? 2.1 : 3
                radius: 1
                color: index%3 ? "#ffca58" : "#fffde4"
                opacity: Bounds.smaller(1,Bounds.larger(0,1.55-t/(0.18+index%5*0.024)))
            }
        }
    }
    Item {
        id: leaves
        x: fx.launch.x-fx.gameState.camera; y: fx.launch.y
        readonly property real t: fx.seconds-fx.leafStart
        visible: fx.active && t < 0.85
        Repeater {
            model: leaves.visible ? 13 : 0
            delegate: Canvas {
                id: blade
                required property int index
                readonly property real t: Bounds.larger(0,leaves.t-index%4*0.032)
                readonly property real a: index*2.4
                width: 30; height: 16
                scale: 0.34+index%5*0.062
                x: -15+fx.travel*(index%4*15+(Math.cos(a)*146-48)*t+12*Math.sin(8*t+a))
                y: -8-(95+index%6*34)*t+310*t*t
                opacity: Bounds.smaller(1,t*32,Bounds.larger(0,(0.72-t)*5),Bounds.larger(0,-y/8))
                rotation: index*74+t*(index%2 ? -410 : 350)
                transform: Scale { origin.y: 8; yScale: 0.26+0.74*Math.abs(Math.cos(blade.a+blade.t*11)) }
                onPaint: {
                    const c=getContext("2d")
                    c.reset()
                    c.fillStyle = ["#d4692f","#6299a4","#fb3521","#c09051"][fx.gameState.level-1]
                    c.beginPath(); c.moveTo(1,12); c.lineTo(6,5); c.lineTo(11,6)
                    c.lineTo(14,2); c.lineTo(29,1); c.lineTo(22,10); c.lineTo(23,12)
                    c.lineTo(14,15); c.closePath(); c.fill()
                    c.fillStyle="#800f081d"; c.beginPath(); c.moveTo(2,12)
                    c.lineTo(28,2); c.lineTo(18,13); c.lineTo(14,15); c.fill()
                    c.strokeStyle="#f9c07c"; c.beginPath(); c.moveTo(2,12); c.lineTo(20,6); c.stroke()
                }
            }
        }
    }
}
