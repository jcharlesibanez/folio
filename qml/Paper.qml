import QtQuick
import QtQuick3D

// Material for one face of a leaf
CustomMaterial {
    id: mat
    property var face                 // PageSlot being shown, or null for blank paper
    property var behind               // the other side of the leaf, for light showing through
    property var closeUp              // PageSlot-like sharp patch, or null
    property Texture blank

    property TextureInput pageMap: TextureInput { texture: mat.face && mat.face.shown ? mat.face.tex : mat.blank }
    property TextureInput backMap: TextureInput { texture: mat.behind && mat.behind.shown ? mat.behind.tex : mat.blank }
    property TextureInput detailMap: TextureInput { texture: mat.closeUp && mat.closeUp.usable ? mat.closeUp.tex : mat.blank }
    property TextureInput toothMap: TextureInput { texture: Tex { file: "paper_nor.png" } }
    property real ink: face ? face.ink : 0
    property real backInk: behind ? behind.ink : 0
    property real detail: closeUp && closeUp.usable ? 1 : 0
    property vector4d region: closeUp && closeUp.usable ? Qt.vector4d(closeUp.shownRegion.x, closeUp.shownRegion.y, closeUp.shownRegion.width, closeUp.shownRegion.height) : Qt.vector4d(0, 0, 1, 1)
    property real tooth: 0.45
    property real thin: 0
    property real even: 0
    property real dark: 0
    property real plain: 0             // 0 = unprinted paper is white, 1 = dark
    property color tint: "#c3c2c2"
    property color glow: "#dcd7ce"

    shadingMode: CustomMaterial.Shaded
    fragmentShader: "shaders/page.frag"
}
