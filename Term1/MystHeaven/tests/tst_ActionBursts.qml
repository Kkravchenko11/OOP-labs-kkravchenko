import QtQuick
import QtTest
import ".."
Item {
    width: 1000; height: 600
    QtObject {
        id: player
        property bool counterReady: false
        property bool dodging: false
        property bool airDash: false
        property bool right: true
        property bool dodgeRight: true
        property real camera: 0
        property real px: 385
        property real feet: 500
        property int level: 3
    }
    ActionBursts { id: fx; gameState: player; seconds: 0; active: true; assets: Qt.resolvedUrl("../assets/").toString() }
    NearGround { camera: player.camera; level: player.level }
    TestCase {
        name: "ActionBursts"
        when: windowShown
        function test_contacts() {
            verify(fx.sparkStart < 0)
            player.counterReady = true
            compare(fx.sparkStart, 0)
            fx.seconds = 0.12
            wait(100)
            const x = fx.hit.x
            player.px += 70
            compare(fx.hit.x,x)
            player.dodging = true
            compare(fx.leafStart,0.12)
            const origin = fx.launch.x
            player.px += 80
            fx.seconds = 0.36
            wait(100)
            compare(fx.launch.x,origin)
            player.dodging = false
            player.airDash = true
            compare(fx.leafStart,0.36)
            fx.active = false
            verify(fx.sparkStart < 0 && fx.leafStart < 0)
        }
    }
}
