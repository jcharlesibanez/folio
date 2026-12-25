import QtQuick
import QtQuick3D
import Folio 1.0

Node {
    id: props
    property real bookWidth: 21       // the pen keeps clear of an open book
    component Petal: PrincipledMaterial {
        baseColor: "#a90a12"; roughness: 0.58; specularAmount: 0.45
        emissiveFactor: Qt.vector3d(0.018, 0, 0)
    }

    // ---- a rose in a small black bottle ----
    Node {
        position: Qt.vector3d(47, 0, -25)
        Model {
            geometry: Lathe { segments: 80; smooth: true; crease: 80
                profile: [[0, 0.05], [3.4, 0.05], [4.5, 0.9], [5.0, 3.0], [4.75, 6.0], [3.4, 8.8], [1.9, 11.0], [1.45, 13.0], [1.55, 14.4], [1.95, 15.1], [1.75, 15.2], [1.3, 14.2], [1.15, 12]] }
            materials: PrincipledMaterial { baseColor: "#0a0606"; roughness: 0.22; clearcoatAmount: 1; clearcoatRoughnessAmount: 0.05
                roughnessMap: Tex { file: "smudge.png"; tile: 1.5 } }
        }
        Model {
            geometry: Tube { radius: 0.24; sides: 14; steps: 16; path: [[0.4, 9, 0], [0.1, 15, 0], [-0.8, 21, 0.4], [-2.4, 27.5, 1.6]] }
            materials: PrincipledMaterial { baseColor: "#1d3315"; roughness: 0.55 }
        }
        component RoseLeaf: Model {
            geometry: Leaf { length: 6.2; width: 3.6; droop: 1.8 }
            materials: PrincipledMaterial { baseColor: "#1a3a16"; roughness: 0.42; specularAmount: 0.6 }
        }
        RoseLeaf { position: Qt.vector3d(-0.3, 18.5, 0.2); eulerRotation: Qt.vector3d(-22, 115, 0) }
        RoseLeaf { position: Qt.vector3d(-0.9, 21.8, 0.5); eulerRotation: Qt.vector3d(-28, -62, 0); scale: Qt.vector3d(0.85, 0.85, 0.85) }
        RoseLeaf { position: Qt.vector3d(0.0, 16.8, 0.1); eulerRotation: Qt.vector3d(-12, 20, 0); scale: Qt.vector3d(0.9, 0.9, 0.9) }
        Node {
            position: Qt.vector3d(-2.4, 27.2, 1.6)
            eulerRotation: Qt.vector3d(26, 0, 20)
            Model { geometry: Rose { petals: 30; radius: 3.5; seed: 11 } materials: Petal {} }
            Repeater3D { // sepals
                model: 5
                Model { eulerRotation: Qt.vector3d(18, index * 72, 0); geometry: Leaf { length: 3.2; width: 0.9; droop: 1.2 }
                    materials: PrincipledMaterial { baseColor: "#21401a"; roughness: 0.5 } }
            }
        }
    }
    // fallen petals
    Repeater3D {
        model: [[36.5, -17, 40, 3], [33.2, -23.5, 160, 8], [40.5, -13.2, 265, 14]]
        Model {
            required property var modelData
            position: Qt.vector3d(modelData[0], 0.02, modelData[1])
            eulerRotation.y: modelData[2]
            geometry: Rose { single: true; radius: 2.5; seed: modelData[3] }
            materials: Petal {}
        }
    }

    // ---- coffee ----
    Node {
        position: Qt.vector3d(44, 0, 3)
        Model {
            geometry: Lathe { segments: 96; crease: 40
                profile: [[0, 0.3], [2.9, 0.3], [3.0, 0], [3.35, 0], [3.7, 0.25], [4.05, 0.9], [4.2, 2.0], [4.22, 9.0], [4.18, 9.35], [4.02, 9.45], [3.86, 9.35], [3.8, 9.0], [3.78, 2.0], [3.4, 1.0], [0, 0.8]] }
            materials: Glaze {}
        }
        Model {
            geometry: Tube { radius: 0.62; radius2: 0.42; sides: 20; steps: 14; up: Qt.vector3d(0, 0, 1)
                path: [[3.9, 7.9, 0], [5.6, 8.1, 0], [7.0, 6.9, 0], [7.1, 4.9, 0], [6.0, 3.2, 0], [3.9, 2.5, 0]] }
            materials: Glaze {}
        }
        Model { y: 7.9; geometry: Lathe { crease: 60; profile: [[3.8, 0.10], [3.6, 0.02], [0, 0]] }
            materials: PrincipledMaterial { baseColor: "#160803"; roughness: 0.06; specularAmount: 0.8 } }
        eulerRotation.y: -32
    }
    component Glaze: PrincipledMaterial {
        baseColor: "#8c0f0e"; roughness: 0.32; clearcoatAmount: 1; clearcoatRoughnessAmount: 0.06
        roughnessMap: Tex { file: "smudge.png"; tile: 2 }
    }

    // ---- fountain pen ----
    Node {
        position: Qt.vector3d(Math.max(27.5, props.bookWidth + 5), 1.03, 15); eulerRotation: Qt.vector3d(90, 0, -24)
        component Resin: PrincipledMaterial { baseColor: "#0b0707"; roughness: 0.16; clearcoatAmount: 1; clearcoatRoughnessAmount: 0.04 }
        component Gold: PrincipledMaterial { baseColor: "#d9a452"; metalness: 1; roughness: 0.24 }
        Model { geometry: Lathe { segments: 48; crease: 40; profile: [[0, -7.0], [0.35, -6.95], [0.47, -6.7], [0.56, -5], [0.60, -1], [0.60, 0]] } materials: Resin {} }
        Model { geometry: Lathe { segments: 48; crease: 40; profile: [[0.6, 0], [0.70, 0.02], [0.70, 5.6], [0.62, 6.5], [0.42, 6.85], [0, 6.95]] } materials: Resin {} }
        Model { geometry: Lathe { segments: 48; crease: 40; profile: [[0.6, -0.02], [0.725, 0.0], [0.725, 0.35], [0.70, 0.37]] } materials: Gold {} }
        Model { geometry: Lathe { segments: 48; crease: 40; profile: [[0.70, 0.6], [0.72, 0.62], [0.72, 0.72], [0.70, 0.74]] } materials: Gold {} }
        Model { geometry: Tube { radius: 0.17; radius2: 0.06; sides: 12; steps: 10; taper: 0.75; up: Qt.vector3d(1, 0, 0)
                path: [[0, 6.6, -0.55], [0, 6.5, -0.86], [0, 5.6, -0.95], [0, 3, -0.88], [0, 1.4, -0.80]] } materials: Gold {} }
    }
}
