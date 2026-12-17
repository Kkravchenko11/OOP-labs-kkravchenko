import MystHeaven.GameMath
pragma ComponentBehavior: Bound
import QtQuick

Item {
    id: sky
    required property real seconds
    required property string background
    required property Item horizon
    property Item artwork: horizon
    readonly property bool cathedral: background === "cathedral"
    required property string assets
    required property bool economical

    // The scene graph moves the flock and mist every frame. Only update the
    // small painted textures at film rate, never a full-screen canvas.
    readonly property int frame: visible ? Math.floor(seconds * (economical ? 24 : 36)) : 0
    readonly property var sources: ({
        // x, y in the original panorama, size, amount of smoke
        outskirts: [[901, 385, 0.68, 0.95], [993, 503, 1.1, 1], [1378, 621, 0.55, 0.85],
                    [824, 591, 0.38, 0], [965, 601, 0.51, 0], [1469, 447, 0.52, 0],
                    [1851, 502, 0.18, 0], [2270, 224, 0.48, 0.8], [2424, 259, 0.8, 1],
                    [2428, 486, 0.78, 1], [2730, 312, 0.48, 0.75], [3336, 177, 0.74, 1],
                    [3397, 230, 0.86, 1]],
        cathedral: [[54, 546, 0.19, 0], [378, 327, 0.14, 0], [562, 573, 0.23, 0.15],
                    [1344, 621, 0.21, 0], [1719, 582, 0.23, 0.1], [2176, 220, 0.16, 0],
                    [2465, 342, 0.14, 0], [2978, 395, 0.15, 0], [3391, 398, 0.17, 0]],
        forest: [[238, 423, 0.2, 0.1], [1035, 497, 0.19, 0], [1234, 417, 0.68, 0.75]],
        citadel: [[42, 572, 0.86, 1], [299, 509, 0.23, 0.1], [724, 465, 0.68, 0.9],
                  [1050, 604, 0.28, 0.12], [1184, 533, 0.24, 0], [1463, 491, 0.26, 0],
                  [1624, 501, 0.22, 0], [1976, 495, 0.22, 0], [2147, 492, 0.26, 0],
                  [2418, 535, 0.25, 0]]
    })

    Loader {
        anchors.fill: parent
        active: sky.visible && sky.background === "forest"
        sourceComponent: ForestWind {
            seconds: sky.seconds
            horizon: sky.horizon
            artwork: sky.artwork
        }
    }

    // Only the flooded nave on the left of the cathedral contains water.
    // Sample the panorama directly, before the actors, mist and dust.
    ShaderEffect {
        id: water
        objectName: "cathedralWater"
        x: sky.horizon.x + 178
        y: sky.horizon.y + 630
        width: 1564
        height: 140
        visible: sky.cathedral && GraphicsInfo.api !== GraphicsInfo.Software
                 && x + width > 0 && x < sky.width && y < sky.height
        property var source: sky.artwork
        property real time: visible ? sky.seconds : 0
        property vector4d region: Qt.vector4d(178, 630, width, height)
        property vector2d pixelSize: Qt.vector2d(1 / sky.horizon.width, 1 / sky.horizon.height)
        fragmentShader: "cathedralwater.frag.qsb"
    }

    Loader {
        anchors.fill: parent
        active: sky.visible
        sourceComponent: LocationEffects {
            horizon: sky.horizon
            artwork: sky.artwork
            background: sky.background
            seconds: sky.seconds
            economical: sky.economical
            assets: sky.assets
        }
    }

    // Start just above the roofline and follow each existing plume to its
    // tip. All distances use the panorama's logical 3500 x 770 coordinates.
    // [start x, start y, horizontal drift, rise, maximum radius]
    readonly property var smokePaths: [
        [899, 369, 79, 149, 60], [1005, 477, 141, 220, 72],
        [1031, 479, 62, 94, 29], [1379, 546, 78, 128, 35],
        [2264, 215, 45, 82, 26], [2422, 241, 70, 114, 38],
        [2424, 466, 88, 164, 49], [2726, 300, 48, 95, 34],
        [2720, 563, 42, 110, 31], [3329, 166, 112, 185, 53],
        [3386, 209, 18, 81, 24]
    ]
    Repeater {
        model: sky.visible && sky.background === "outskirts"
               && sky.GraphicsInfo.api !== GraphicsInfo.Software ? sky.smokePaths : []
        delegate: ShaderEffect {
            id: plume
            required property var modelData
            readonly property real radius: modelData[4]
            width: modelData[2] + 2 * radius
            height: modelData[3]
            x: sky.horizon.x + modelData[0] - radius
            y: sky.horizon.y + modelData[1] - height
            visible: x + width > 0 && x < sky.width && y + height > 0 && y < sky.height
            property var source: sky.artwork
            property real time: visible ? sky.seconds + modelData[0] * 0.031 : 0
            property vector4d region: Qt.vector4d(modelData[0] - radius, modelData[1] - height,
                                                 width, height)
            property vector2d pixelSize: Qt.vector2d(1 / sky.horizon.width, 1 / sky.horizon.height)
            fragmentShader: "paintedsmoke.frag.qsb"
        }
    }

    Repeater {
        model: sky.visible ? (sky.sources[sky.background] || []) : []
        delegate: Item {
            id: hearth
            required property var modelData
            readonly property real size: modelData[2]
            readonly property real smoke: modelData[3]
            x: sky.horizon.x + modelData[0]
            y: sky.horizon.y + modelData[1]
            visible: x > -165 && x < sky.width + 85 && y > -70 && y < sky.height + 260
            readonly property real t: visible ? sky.seconds + modelData[0] * 0.037 : 0

            Image {
                source: sky.assets + (sky.cathedral ? "lighting145/halo_cold.png" : "lighting145/halo_warm.png")
                width: 60 + 204 * hearth.size
                height: width
                x: -width / 2
                y: -height * 0.56
                opacity: 0.18 + 0.08 * Math.sin(hearth.t * 7.1) + 0.05 * Math.sin(hearth.t * 14.5)
            }

            Canvas {
                visible: hearth.smoke > 0
                // The local origin of the flame is (52, 214). Smoke spreads
                // downwind to the right, so the texture is asymmetric.
                width: Math.ceil(194 * hearth.size)
                height: Math.ceil(224 * hearth.size)
                x: -52 * hearth.size
                y: -214 * hearth.size
                readonly property int tick: visible ? sky.frame : -1
                onTickChanged: if (tick >= 0) requestPaint()
                onPaint: {
                    const c = getContext("2d")
                    c.reset()
                    c.scale(hearth.size, hearth.size)
                    c.translate(52, 214)
                    const t = hearth.t
                    // On software renderers there is no texture shader.
                    if (sky.background === "outskirts" && sky.GraphicsInfo.api === GraphicsInfo.Software) {
                        // Older billows drift farther, expand and fade into the sky.
                        for (let i = 0; i < 13; ++i) {
                            const age = (t * 0.31 + i / 13) % 1
                            const x = age * 87 + (4 + age * 11) * Math.sin(i * 4.6 + age * 8)
                            const y = -16 - age * 171
                            const r = 17 + age * 42 + 5 * Math.cos(i * 1.7)
                            const puff = c.createRadialGradient(x, y, 0, x, y, r)
                            puff.addColorStop(0, "#261d31")
                            puff.addColorStop(0.55, "#ad33293e")
                            puff.addColorStop(1, "#0033293e")
                            c.globalAlpha = hearth.smoke * (1 - age) * Bounds.smaller(1, age * 8) * 0.46
                            c.fillStyle = puff
                            c.fillRect(x - r, y - r, 2 * r, 2 * r)
                        }
                    }
                    for (let n = 0; n < 12; ++n) {
                        const life = (t * (0.54 + n * 0.022) + n * 0.618) % 1
                        c.fillStyle = sky.cathedral ? "#83deff" : n % 3 ? "#ff7935" : "#ffd397"
                        c.globalAlpha = (1 - life) * (0.7 + 0.3 * Math.sin(t * 14 + n))
                        c.fillRect(48 * life + 18 * Math.sin(n * 7 + life * 5),
                                   -12 - life * (79 + n * 5), 1.2, 1.5 + n % 3 * 0.45)
                    }
                }
            }

            ShaderEffect {
                visible: GraphicsInfo.api !== GraphicsInfo.Software
                width: 152 * hearth.size
                height: 130 * hearth.size
                x: -width / 2
                y: -height * 0.68
                property var source: sky.artwork
                property real campfire: 0
                property real cold: sky.cathedral ? 1 : 0
                property real time: hearth.t
                property vector4d region: Qt.vector4d(hearth.modelData[0] + x, hearth.modelData[1] + y,
                                                      width, height)
                property vector2d pixelSize: Qt.vector2d(1 / sky.horizon.width, 1 / sky.horizon.height)
                fragmentShader: "paintedfire.frag.qsb"
            }
        }
    }

    // Wrap only when the whole flock has cleared the viewport. Travel is
    // independent of the player, with a smaller contribution from the camera.
    Canvas {
        id: flock
        width: 264
        height: 130
        readonly property real travel: sky.seconds * 116 - sky.horizon.x * 0.73 + 395
        x: sky.width - travel % (sky.width + width + 100)
        y: 115 + (sky.horizon.y + 170) * 0.65 + 42 * Math.sin(travel * 0.005)
           + 19 * Math.sin(sky.seconds * 1.3)
        visible: x + width > 0 && x < sky.width
        readonly property int tick: visible ? sky.frame : -1
        onTickChanged: if (tick >= 0) requestPaint()

        function wing(c, lift, wrist, reach) {
            c.beginPath()
            c.moveTo(-4, 0)
            c.quadraticCurveTo(-9, wrist * 0.7, -5, wrist)
            c.lineTo(reach, lift)
            c.lineTo(reach - 3, lift * 0.75)
            c.lineTo(reach + 1, lift * 0.9)
            c.lineTo(reach - 2, lift * 0.57)
            c.lineTo(reach, lift * 0.67)
            c.quadraticCurveTo(6, wrist * 0.73, 5, 1)
            c.closePath()
            c.fill()
        }

        onPaint: {
            const c = getContext("2d")
            c.reset()
            const t = sky.seconds
            const birds = [[26, 67, 1.02], [64, 39, 0.76], [91, 87, 1.14],
                           [129, 56, 0.88], [169, 31, 0.69], [185, 95, 0.96], [230, 54, 0.72]]
            for (let i = 0; i < birds.length; ++i) {
                const bird = birds[i]
                const phase = t * (18 + i * 0.69) + i * 3.7
                const beat = Bounds.smaller(1, Bounds.larger(0, 0.9 + 1.7 * Math.sin(t * 2.1 + i)))
                const lift = -5 + beat * 14 * Math.sin(phase)
                const wrist = -4 + beat * 7 * Math.sin(phase + 0.83)
                c.save()
                c.translate(bird[0] + 10 * Math.sin(t * 1.3 + i),
                            bird[1] + 9 * Math.cos(t * 1.72 + i * 4) + lift * 0.1)
                c.scale(bird[2], bird[2])
                c.rotate(0.12 * Math.sin(t * 2.6 + i))
                c.globalAlpha = 0.59 + 0.29 * bird[2]
                c.fillStyle = "#292033"
                wing(c, lift * 0.85 - 2, wrist - 1, 3)
                c.fillStyle = "#120f1c"
                c.beginPath()
                c.moveTo(-15, 0)
                c.lineTo(-10, -2)
                c.quadraticCurveTo(-8, -5, -5, -2)
                c.lineTo(5, -1)
                c.lineTo(14, -4)
                c.lineTo(13, 1)
                c.quadraticCurveTo(0, 5, -9, 1)
                c.fill()
                wing(c, lift + 3, wrist + 2, 13)
                c.restore()
            }
        }
    }

    Repeater {
        model: sky.visible ? 3 : 0
        delegate: Image {
            required property int index
            source: sky.assets + "atmosphere/mist.png"
            width: 720 + index * 100
            height: 155 + index * 15
            readonly property real drift: sky.seconds * (39 + index * 11) + sky.horizon.x * 1.17
            readonly property real span: sky.width + width
            x: ((drift + 490 + index * 610) % span + span) % span - width
            y: 225 + 49 * index + (sky.horizon.y + 170) * 0.78
               + 17 * Math.sin(sky.seconds * 0.74 + 2 * index)
            opacity: 0.82 + 0.15 * Math.sin(sky.seconds + index)
            mirror: index === 1
        }
    }
}
