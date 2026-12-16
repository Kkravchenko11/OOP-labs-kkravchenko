import QtQuick
import QtTest
import ".."

Item {
    width: 400
    height: 240
    Resident {
        id: npc
        x: 200
        y: 200
        assets: Qt.resolvedUrl("../assets/").toString()
        region: 3
        ukrainian: true
        seconds: 0
        playing: true
        facingLeft: true
        nearby: true
        line: 0
    }
    TestCase {
        name: "Resident"
        when: windowShown
        function visibleCaption() {
            return npc.children.filter(item => item.visible && item.text !== undefined)
                               .map(item => item.text).join(" ")
        }
        function test_raven() {
            compare(visibleCaption(), "F — Говорити")
            npc.line = 1
            compare(visibleCaption(), "Кар-кар")
            verify(!npc.speaking)
            npc.ukrainian = false
            compare(visibleCaption(), "Caw-caw")
            npc.line = 0
            compare(visibleCaption(), "F — Talk")
            npc.nearby = false
            compare(visibleCaption(), "")
        }
    }
}
