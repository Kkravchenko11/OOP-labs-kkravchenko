import QtQuick
import QtTest
import ".."

Item {
    width: 1000
    height: 600
    Image {
        id: panorama
        x: 0; y: -170
        width: 3500; height: 770
        source: "../assets/hd/" + sky.background + ".png"
    }
    LivingSky {
        id: sky
        anchors.fill: parent
        background: "outskirts"
        horizon: panorama
        assets: Qt.resolvedUrl("../assets/").toString()
        economical: true
        seconds: 0
    }

    TestCase {
        name: "LivingSky"
        when: windowShown

        function changed(a, b, left, top, right, bottom) {
            let count = 0
            for (let x = left; x < right; x += 4)
                for (let y = top; y < bottom; y += 4)
                    if (Math.abs(a.red(x, y) - b.red(x, y)) > 4
                        || Math.abs(a.blue(x, y) - b.blue(x, y)) > 4)
                        ++count
            return count > 10
        }

        function cleanup() {
            panorama.x = 0
            sky.visible = true
            sky.background = "outskirts"
            sky.seconds = 0
        }

        function test_forestWind() {
            verify(!findChild(sky, "forestWind"))
            sky.background = "forest"
            tryCompare(panorama, "status", Image.Ready)
            const wind = findChild(sky, "forestWind")
            verify(wind && wind.visible)
            const leaf = findChild(wind, "forestLeaf")
            verify(leaf && leaf.visible)
            sky.seconds = 2
            const startY = leaf.y
            const startAngle = leaf.rotation
            sky.seconds = 3
            verify(leaf.y > startY)
            verify(leaf.rotation !== startAngle)
            const x = leaf.x
            const y = leaf.y
            panorama.x -= 20
            wait(50)
            verify(leaf.x < x - 20, "airborne leaves move independently of the panorama")
            compare(leaf.y, y)
            sky.visible = false
            tryVerify(() => !findChild(sky, "forestWind"))
            sky.visible = true
            verify(!!findChild(sky, "forestWind"))
            sky.background = "cathedral"
            tryVerify(() => !findChild(sky, "forestWind"))
        }

        function test_stationaryCamera() {
            tryCompare(panorama, "status", Image.Ready)
            compare(panorama.sourceSize.width, 7000)
            compare(panorama.sourceSize.height, 1540)
            sky.seconds = 0.2
            waitForRendering(sky)
            const first = grabImage(sky)
            sky.seconds = 1.4
            waitForRendering(sky)
            const next = grabImage(sky)
            verify(changed(first, next, 435, 90, 800, 245), "crows")
            verify(changed(first, next, 870, 180, 935, 220), "fire")
            verify(changed(first, next, 905, 85, 995, 150), "smoke")
            verify(changed(first, next, 30, 270, 780, 460), "mist")
            wait(100)
            verify(next.equals(grabImage(sky)), "a stopped clock freezes the background")
        }
    }
}
