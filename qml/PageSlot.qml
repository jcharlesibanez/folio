import QtQuick
import QtQuick3D
import Folio 1.0

// One rendered page kept ready on the graphics card
Node {
    id: slot
    property alias path: data.path
    property alias page: data.page
    property alias aspect: data.aspect
    property alias pixels: data.pixels
    property alias region: data.region
    property alias priority: data.priority
    property alias marks: data.marks
    property alias markFirst: data.markFirst
    readonly property alias shownRegion: data.shownRegion
    readonly property alias tex: texture
    readonly property bool shown: data.shownPage > 0
    readonly property bool current: page > 0 && data.shownPage === page
    readonly property bool usable: current && shownRegion.width > 0
    property real ink: 0
    // Print fades in if it arrives late, and vanishes at once when the slot moves to another page
    onCurrentChanged: { fade.stop(); if (current) fade.start(); else ink = 0; }
    NumberAnimation { id: fade; target: slot; property: "ink"; to: 1; duration: 140 }
    Texture {
        id: texture
        textureData: PageTexture { id: data }
        generateMipmaps: true; mipFilter: Texture.Linear
        tilingModeHorizontal: Texture.ClampToEdge; tilingModeVertical: Texture.ClampToEdge
    }
}
