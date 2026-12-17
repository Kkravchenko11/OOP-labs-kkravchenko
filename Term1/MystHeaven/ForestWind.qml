import MystHeaven.GameMath
pragma ComponentBehavior: Bound
import QtQuick

Item {
    id: wind
    objectName: "forestWind"
    required property real seconds
    required property Item horizon
    required property Item artwork

    // [crown x/y, radii, branch joint x/y] in the original 3500 x 770 art.
    // The tree by the bridge shares one fork across all three clusters.
    readonly property var tips: [
        [42,44,51,51,97,70], [349,39,62,52,414,59], [701,54,76,42,631,59],
        [753,148,53,34,706,113], [966,131,63,49,905,93], [1034,46,114,56,921,60],
        [83,230,53,73,91,184], [154,211,52,40,108,190], [234,342,34,61,220,288],
        [738,225,128,72,644,273,true],
        [909,301,86,49,920,353], [1451,290,82,51,1479,345], [1502,246,62,31,1456,297],
        [1623,269,55,68,1610,206], [1834,37,98,64,1900,88], [1993,28,40,39,1960,2],
        [2188,199,40,79,2182,119], [2281,222,78,58,2205,201], [2399,99,92,70,2490,74],
        [2506,115,65,57,2545,61], [2602,134,69,60,2668,93], [2693,43,70,50,2755,88],
        [2803,46,76,48,2885,73], [2900,224,75,51,2952,175], [3028,312,30,107,3015,210],
        [3185,39,78,49,3171,109], [3315,70,46,63,3360,32], [3201,411,64,45,3255,368]
    ]

    // A gust travels across the painting, independent of camera speed.
    function breeze(t: real, px: real): real {
        return Math.sin(1.64 * t - 0.006 * px) + 0.34 * Math.sin(2.83 * t - 0.012 * px)
    }

    Repeater {
        model: wind.GraphicsInfo.api !== GraphicsInfo.Software ? wind.tips : []
        delegate: ShaderEffect {
            required property var modelData
            width: modelData[2] * 2
            height: modelData[3] * 2
            x: wind.horizon.x + region.x
            y: wind.horizon.y + region.y
            visible: x + width > 0 && x < wind.width && y + height > 0 && y < wind.height
            property var source: wind.artwork
            property vector4d region: Qt.vector4d(modelData[0] - modelData[2],
                                                 modelData[1] - modelData[3], width, height)
            property vector2d pixelSize: Qt.vector2d(1 / wind.horizon.width, 1 / wind.horizon.height)
            property vector2d pivot: Qt.vector2d(modelData[4],modelData[5])
            property real forked: modelData[6] ? 1 : 0
            // The tips trail the heavier wood slightly as a gust passes.
            readonly property real t: visible ? wind.seconds - pivot.x*0.003 : 0
            property vector2d sway: Qt.vector2d(wind.breeze(t*0.68,0),
                                               wind.breeze(t*0.68-0.24,0))
            fragmentShader: "forestwind.frag.qsb"
        }
    }

    // A separate pass lets drifting leaves cross neighbouring crowns.
    Repeater {
        model: wind.tips.length * 3
        delegate: Canvas {
            id: leaf
            objectName: "forestLeaf"
            required property int index
            readonly property var tip: wind.tips[index % wind.tips.length]
            readonly property real seed: index * 2.39996
            readonly property real originX: tip[0] + tip[2] * 0.48 * Math.cos(seed)
            readonly property real originY: tip[1] + tip[3] * 0.32 * Math.sin(seed)
            // A leaf leaves the canopy's depth at release. Capture the camera
            // once per fall, even when its parent branch is off screen.
            readonly property real cycle: wind.seconds / (6.6 + 1.4 * Math.sin(seed)) + index * 0.41421
            readonly property int generation: Math.floor(cycle)
            property point release
            function detach() { release = Qt.point(wind.horizon.x,wind.horizon.y) }
            Component.onCompleted: detach()
            onGenerationChanged: detach()
            readonly property real age: cycle % 1
            readonly property real depth: (0.42+0.24*Math.cos(seed))*Bounds.smaller(1,age*4)
            readonly property real startX: wind.horizon.x + originX + (wind.horizon.x-release.x)*depth
            visible: startX > -270 && startX < wind.width + 80
            readonly property real t: visible ? wind.seconds : 0
            readonly property real flutter: t * (3.1 + 0.7 * Math.cos(seed)) + seed
            readonly property real drift: wind.breeze(t, originX)
            width: 32
            height: 20
            x: startX - width / 2 + 3 * drift + age * (135 + 63 * Math.sin(seed * 3))
               + Bounds.smaller(1, age * 6) * (19 * drift + 21 * Math.sin(flutter))
            y: wind.horizon.y + (wind.horizon.y-release.y)*depth + originY - height / 2 + age * (676 - originY)
               + 6 * Math.sin(2 * flutter)
            rotation: 26 + 54 * Math.cos(flutter) + 28 * drift + 180 * (index % 2)
            opacity: Bounds.smaller(1, age * 18, (1 - age) * 6) * (0.82 + 0.16 * Math.cos(seed))
            scale: 0.54 + 0.14 * Math.cos(seed)
            transform: Scale {
                origin.x: leaf.width / 2
                origin.y: leaf.height / 2
                yScale: 0.33 + 0.67 * Math.abs(Math.sin(leaf.flutter * 1.34))
            }

            // Paint once. Only scene graph transforms change during the fall.
            onPaint: {
                const c = getContext("2d")
                c.reset()
                c.fillStyle = "#790e24"
                c.beginPath()
                c.moveTo(1, 16); c.lineTo(7, 12); c.lineTo(5, 7)
                c.lineTo(10, 8); c.lineTo(12, 3); c.lineTo(16, 5)
                c.lineTo(30, 2); c.lineTo(24, 11); c.lineTo(26, 12)
                c.lineTo(18, 15); c.lineTo(19, 18); c.lineTo(9, 15)
                c.lineTo(7, 14); c.lineTo(2, 18); c.fill()
                c.fillStyle = index % 3 === 0 ? "#ff512b" : "#f51c2b"
                c.beginPath()
                c.moveTo(7, 13); c.lineTo(6, 8); c.lineTo(11, 9)
                c.lineTo(12, 4); c.lineTo(16, 6); c.lineTo(30, 2)
                c.quadraticCurveTo(20, 12, 7, 13); c.fill()
                c.strokeStyle = "#ff9662"
                c.lineWidth = 1.5
                c.beginPath()
                c.moveTo(6, 14); c.quadraticCurveTo(16, 12, 25, 6); c.stroke()
            }
        }
    }
}
