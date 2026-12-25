import QtQuick3D
Texture {
    property string file
    property real tile: 1
    source: file ? Qt.resolvedUrl("../assets/tex/" + file) : ""
    scaleU: tile; scaleV: tile
    generateMipmaps: true
    mipFilter: Texture.Linear
    tilingModeHorizontal: Texture.Repeat
    tilingModeVertical: Texture.Repeat
}
