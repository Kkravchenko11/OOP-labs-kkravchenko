import QtTest
import MystHeaven.GameMath

TestCase {
    name: "Bounds"

    function test_animationLimits() {
        compare(Bounds.min(1, 0.25), 0.25)
        compare(Bounds.min(1, 0.75, 0.5), 0.5)
        compare(Bounds.min(1, 0.75, 0.5, 0.125), 0.125)
        compare(Bounds.max(0, -0.5), 0)
        compare(Bounds.max(0, -0.5, 0.75), 0.75)
    }
}
