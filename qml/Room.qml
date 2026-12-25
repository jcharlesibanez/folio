import QtQuick
import QtQuick3D
import Folio 1.0

// Wall, and the window with the rose wallpaper outside
Node {
    id: room
    property Item videoItem           // set while the live wallpaper is playing
    property string still: "file://" + homeDir + "/Pictures/wall.png"
    property real glow: 1

    readonly property real wz: -62                    // face of the wall
    readonly property real x0: -74; readonly property real x1: 74
    readonly property real y0: 7; readonly property real y1: 96
    readonly property real mid: (x0 + x1) / 2

    component Wall: Model {
        materials: PrincipledMaterial {
            baseColor: "#9a3a30"
            baseColorMap: Tex { file: "painted_plaster_wall_diff.jpg" }
            normalMap: Tex { file: "painted_plaster_wall_nor.jpg" }
            normalStrength: 1.0
            roughness: 0.85
        }
    }
    Wall { position: Qt.vector3d((-220 + room.x0) / 2, 110, room.wz - 10); geometry: RoundedBox { size: Qt.vector3d(220 + room.x0, 420, 20); radius: 0.6; texSize: 130 } }
    Wall { position: Qt.vector3d((220 + room.x1) / 2, 110, room.wz - 10); geometry: RoundedBox { size: Qt.vector3d(220 - room.x1, 420, 20); radius: 0.6; texSize: 130 } }
    Wall { position: Qt.vector3d(room.mid, room.y0 - 60, room.wz - 10); geometry: RoundedBox { size: Qt.vector3d(room.x1 - room.x0 + 2, 120, 20); radius: 0.6; texSize: 130 } }
    Wall { position: Qt.vector3d(room.mid, room.y1 + 110, room.wz - 10); geometry: RoundedBox { size: Qt.vector3d(room.x1 - room.x0 + 2, 220, 20); radius: 0.6; texSize: 130 } }
    // side walls
    Wall { position: Qt.vector3d(-190, 110, 60); geometry: RoundedBox { size: Qt.vector3d(20, 420, 260); radius: 0.6; texSize: 130 } }
    Wall { position: Qt.vector3d(190, 110, 60); geometry: RoundedBox { size: Qt.vector3d(20, 420, 260); radius: 0.6; texSize: 130 } }

    component Wood: PrincipledMaterial {
        baseColor: "#6a4a44"
        baseColorMap: Tex { file: "dark_wood_diff.jpg" }
        normalMap: Tex { file: "dark_wood_nor.jpg" }
        roughness: 0.42; clearcoatAmount: 0.4; clearcoatRoughnessAmount: 0.25
    }
    Model { // sill
        position: Qt.vector3d(room.mid, room.y0 - 0.6, room.wz - 1); materials: Wood {}
        geometry: RoundedBox { size: Qt.vector3d(room.x1 - room.x0 + 10, 2.4, 13); radius: 0.7; texSize: 120 }
    }
    Repeater3D { // uprights
        model: [room.x0 + 2, room.mid - 25, room.mid + 25, room.x1 - 2]
        Model { required property real modelData; required property int index
            position: Qt.vector3d(modelData, (room.y0 + room.y1) / 2, room.wz - 8); materials: Wood {}
            geometry: RoundedBox { size: Qt.vector3d(index === 0 || index === 3 ? 5 : 2.6, room.y1 - room.y0, 4); radius: 0.5; texSize: 120 } }
    }
    Repeater3D { // rails
        model: [room.y0 + 2, room.y0 + 41, room.y1 - 2]
        Model { required property real modelData; required property int index
            position: Qt.vector3d(room.mid, modelData, room.wz - 8.05); materials: Wood {}
            geometry: RoundedBox { size: Qt.vector3d(room.x1 - room.x0, index === 1 ? 2.4 : 4.4, 3.8); radius: 0.5; texSize: 120 } }
    }

    // Outside
    Model {
        id: outside
        position: Qt.vector3d(0, 38, -112)
        eulerRotation.x: 90
        geometry: Sheet { size: Qt.vector2d(256, 160) }
        castsShadows: false; receivesShadows: false
        materials: PrincipledMaterial {
            lighting: PrincipledMaterial.NoLighting
            baseColor: Qt.rgba(1.5 * room.glow, 1.5 * room.glow, 1.5 * room.glow, 1)
            baseColorMap: room.videoItem ? moving : fixed
        }
    }
    Texture { id: moving; sourceItem: room.videoItem; generateMipmaps: false }
    Texture { id: fixed; source: room.still; generateMipmaps: true; mipFilter: Texture.Linear }
}
