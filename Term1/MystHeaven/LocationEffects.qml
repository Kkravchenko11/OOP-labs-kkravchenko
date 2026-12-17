import MystHeaven.GameMath
pragma ComponentBehavior: Bound
import QtQuick

Item {
    id: fx
    required property string background
    required property Item horizon
    required property Item artwork
    required property real seconds
    required property string assets
    required property bool economical

    // [effect, left, top, width, height] on the unscaled paintings.
    readonly property var patches: ({
        outskirts: [[0,786,529,87,83], [0,927,528,109,91], [0,1333,564,76,68],
                    [0,2274,208,98,81], [0,2429,531,82,82], [0,2688,527,77,66],
                    [0,3191,237,83,105], [0,3319,450,159,116]],
        cathedral: [[1,560,115,620,539], [1,930,51,580,555], [1,2360,100,625,448]],
        forest: [[2,0,471,157,200], [2,510,588,535,135], [2,1126,520,373,126],
                 [2,1551,484,176,186], [2,1854,398,565,267], [2,2650,502,456,165],
                 [2,3029,475,447,206],
                 // The top centre of each lamp region is the fixed chain link.
                 [3,469.5,337,56,81], [3,566.5,122,56,63], [3,1686.5,279,56,72]],
        citadel: [[4,127,178,100,158], [4,655,95,132,176], [4,787,145,145,329],
                  [4,1161,135,153,346], [4,1481,120,161,374], [4,1653,0,296,482],
                  [4,1963,117,153,375], [4,2281,134,139,345]]
    })
    Repeater {
        model: fx.GraphicsInfo.api !== GraphicsInfo.Software ? (fx.patches[fx.background] || []) : []
        delegate: ShaderEffect {
            required property var modelData
            property real kind: modelData[0]
            property var source: fx.artwork
            property real time: visible ? fx.seconds : 0
            property vector4d region: Qt.vector4d(modelData[1],modelData[2],width,height)
            property vector2d pixelSize: Qt.vector2d(1/fx.horizon.width,1/fx.horizon.height)
            x: fx.horizon.x + region.x
            y: fx.horizon.y + region.y
            width: modelData[3]
            height: modelData[4]
            visible: x < fx.width && x+width > 0 && y < fx.height && y+height > 0
            fragmentShader: "landmarks.frag.qsb"
        }
    }

    // A few charred rafters break loose at different times along the skyline.
    Repeater {
        model: fx.background === "outskirts" ? [[945,442,31],[1360,574,28],[2357,238,32],
                                                [2412,460,-27],[3348,208,23]] : []
        delegate: Item {
            id: rafter
            required property var modelData
            required property int index
            x: fx.horizon.x + modelData[0]
            y: fx.horizon.y + modelData[1]
            visible: x > -120 && x < fx.width+120
            readonly property real phase: visible ? (fx.seconds + index*3.7 + 9) % (11+index*0.6) : 0
            readonly property real fall: Bounds.larger(0, Bounds.smaller(1, (phase-0.65)/1.35))
            Canvas {
                width: 84; height: 12
                transformOrigin: Item.Left
                rotation: rafter.modelData[2] + rafter.fall*113
                x: -rafter.fall*35
                y: 178*rafter.fall*rafter.fall
                opacity: Bounds.smaller(1,rafter.phase*4, (1-rafter.fall)*3)
                onPaint: {
                    const c = getContext("2d")
                    c.reset()
                    c.fillStyle = "#201421"
                    c.fillRect(0,2,81,8)
                    for (let i=0; i<21; ++i) {
                        c.fillStyle = i%4 ? "#9e3723" : "#ffb349"
                        c.fillRect(4*i,2+(i%3),4,1.8)
                        c.fillStyle = "#603337"
                        c.fillRect(4*i,6+i%2,3,1)
                    }
                }
            }
            Repeater {
                model: 9
                delegate: Rectangle {
                    required property int index
                    readonly property real a: rafter.fall
                    width: 1.8; height: 2.7
                    x: 24 + Math.sin(index*7)*74*a
                    y: 12 + 125*a*a - a*(index*13)
                    color: index%2 ? "#ff7a23" : "#ffe378"
                    opacity: Math.sin(a*Math.PI)
                }
            }
        }
    }

    // Drips and their rings share one impact time at a clear spot in the pool.
    Repeater {
        model: fx.background === "cathedral" ? [[438,674],[526,690],[638,683],[806,676],
                                                [935,690],[1012,665],[1204,702],[1310,717],[1512,726]] : []
        delegate: Item {
            id: leak
            required property var modelData
            required property int index
            x: fx.horizon.x + modelData[0]
            y: fx.horizon.y + modelData[1]
            visible: x > -45 && x < fx.width+45 && y > 0
            readonly property real age: visible ? (fx.seconds + index*1.63) % (2.8+index*0.18) : 0
            Rectangle {
                width: 1.5; height: 3+10*leak.age; radius: 1
                y: (leak.age*leak.age-1)*515-height
                color: "#b5edff"
                opacity: leak.age < 1 ? 0.78*leak.age : 0
            }
            Repeater {
                model: 2
                delegate: Rectangle {
                    required property int index
                    id: ring
                    readonly property real a: (leak.age-1-index*0.19)/1.05
                    visible: a > 0 && a < 1
                    width: 7+63*Bounds.larger(0,a)
                    height: width
                    x: -width/2; y: -height/2; radius: width/2
                    transform: Scale { origin.y: ring.height/2; yScale: 0.21 }
                    color: "transparent"
                    border.color: "#b0efff"; border.width: 2
                    opacity: 0.9*Bounds.larger(0,1-a)
                }
            }
        }
    }

    Repeater {
        model: fx.background === "forest" ? [[77,440],[630,535],[1267,421],[1870,559],
                                             [2051,435],[2592,544],[3014,606],[3336,362]] : []
        delegate: Item {
            id: watcher
            required property var modelData
            required property int index
            x: fx.horizon.x+modelData[0]
            y: fx.horizon.y+modelData[1]
            visible: x > -24 && x < fx.width+24
            readonly property real age: visible ? (fx.seconds+index*3.9) % (7.2+index*0.28) : 0
            opacity: Bounds.larger(0, Bounds.smaller(1, age*2, (3.9-age)*1.6, Math.abs(age-2.1)*10))
            Image {
                width: 57; height: 35; x: -28; y: -17
                source: fx.assets + "lighting145/halo_blood.png"
                opacity: 0.68
            }
            Repeater {
                model: 2
                delegate: Rectangle {
                    required property int index
                    x: index*10-7; y: -1
                    width: 4.5; height: 1.9; radius: 1
                    rotation: index ? -15 : 15
                    color: "#ff6c48"
                }
            }
        }
    }

    // Nearby airborne particles have less parallax than the architecture.
    Repeater {
        model: fx.background === "outskirts" ? (fx.economical ? 42 : 68)
             : fx.background === "cathedral" ? (fx.economical ? 15 : 23)
             : fx.background === "citadel" ? 14 : 0
        delegate: Item {
            id: mote
            required property int index
            readonly property bool fly: fx.background === "cathedral"
            readonly property bool rock: fx.background === "citadel"
            readonly property bool ember: fx.background === "outskirts" && index%3 === 0
            readonly property real seed: index*2.39996
            readonly property real t: fx.seconds
            readonly property real age: (t / ((rock ? 4.3 : 8.5) + 2*Math.sin(seed)) + index*0.61803)%1
            readonly property real spread: fx.width+160
            x: ((index*177.7+fx.horizon.x*0.66+(rock ? 12 : 105)*age)%spread+spread)%spread-80
               + (rock ? 6 : 33)*Math.sin(t*1.6+seed)
            y: fly ? 265+146*Math.sin(seed)+32*Math.cos(t*1.24+seed)
               : ember ? 520-age*285 : rock ? -18+720*age*age : age*640-20
            opacity: fly ? 0.2+0.79*Math.pow(Math.sin(seed+1.7*t),4)
                         : Bounds.smaller(1,age*6,(1-age)*5)*(rock ? 0.91 : ember ? 1 : 0.69)
            Image {
                visible: mote.fly || mote.ember
                anchors.centerIn: parent
                width: mote.fly ? 30 : 18; height: width
                source: visible ? fx.assets+"lighting145/halo_"+(mote.fly ? "cold" : "warm")+".png" : ""
            }
            Canvas {
                visible: mote.rock
                anchors.centerIn: parent
                width: 16; height: 20
                rotation: 460*mote.age+mote.index*74
                scale: 0.34+0.055*(mote.index%8)
                onPaint: {
                    const c = getContext("2d")
                    c.reset()
                    c.fillStyle = "#211824"
                    c.beginPath()
                    c.moveTo(1,5); c.lineTo(12,1); c.lineTo(15,6)
                    c.lineTo(8,19); c.lineTo(2,15); c.fill()
                    c.fillStyle = "#815356"
                    c.beginPath()
                    c.moveTo(1,5); c.lineTo(12,1); c.lineTo(9,8); c.fill()
                    c.fillStyle = "#443040"
                    c.beginPath()
                    c.moveTo(1,5); c.lineTo(9,8); c.lineTo(8,19); c.lineTo(2,15); c.fill()
                }
            }
            Rectangle {
                visible: !mote.rock
                anchors.centerIn: parent
                width: 1.8+mote.index%3*0.5
                height: mote.fly ? width : 1.4
                rotation: 360*mote.age+mote.index*74
                radius: mote.fly ? width/2 : 0
                color: mote.fly ? "#affff0" : mote.ember ? "#ffae48" : "#eadbd0"
            }
        }
    }
    Rectangle {
        anchors.fill: parent
        visible: fx.background === "citadel"
        color: "#d6d6ff"
        opacity: visible ? 0.13*Math.exp(-((fx.seconds+5.1)%7.6)*8) : 0
    }
}
