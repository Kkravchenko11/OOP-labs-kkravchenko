import MystHeaven.GameMath
import QtQuick

// Keep the full source texture. Filtering happens at the output pixel density,
// without first rasterizing the scene into a low-resolution layer.
Item {
    id: art
    property alias source: original.source
    property alias sourceClipRect: original.sourceClipRect
    property alias texture: original
    property alias asynchronous: original.asynchronous
    property real sharpness: 0.58
    property int columns: 1
    property int rows: 1
    property int frameIndex: 0
    readonly property int column: frameIndex % columns
    readonly property int row: Math.floor(frameIndex / columns)
    clip: !filter.visible && (columns > 1 || rows > 1)
    Image {
        id: original
        x: -art.column * art.width
        y: -art.row * art.height
        width: art.width * art.columns
        height: art.height * art.rows
        visible: !filter.visible
        smooth: true
        fillMode: Image.Stretch
    }
    ShaderEffect {
        id: filter
        anchors.fill: parent
        visible: GraphicsInfo.api !== GraphicsInfo.Software && original.status === Image.Ready
                 && status !== ShaderEffect.Error
        property var source: original
        property vector2d texels: Qt.vector2d(Bounds.larger(1, original.sourceSize.width),
                                             Bounds.larger(1, original.sourceSize.height))
        property real amount: art.sharpness
        property vector4d cell: Qt.vector4d(art.column, art.row, art.columns, art.rows)
        fragmentShader: "detail.frag.qsb"
    }
}
