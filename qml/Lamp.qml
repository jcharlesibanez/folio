import QtQuick
import QtQuick3D
import Folio 1.0

// Black enamel desk lamp. Origin: centre of the base, on the table.
Node {
    id: lamp
    property vector3d head: Qt.vector3d(31, 41, 13)       // top of the shade
    property vector3d tilt: Qt.vector3d(-13, 0, 17)
    property real power: 1
    property bool shadows: true
    property real cone: 128
    property real sbias: 0.35
    property real sfar: 160
    property real spcf: 1.1
    property real warmth: 0.35                            // 0 = white, 1 = candle
    // white -> warm white -> amber
    readonly property color glow: warmth < 0.35 ? mix("#ffffff", "#ffe3c2", warmth / 0.35) : mix("#ffe3c2", "#ff9a45", (warmth - 0.35) / 0.65)
    function mix(a, b, t) { a = Qt.color(a); b = Qt.color(b); return Qt.rgba(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, 1); }
    readonly property alias shade: shadeNode


    // dome from the rim (radius r, height -12.05) up to the collar
    function dome(r, top, n, down) {
        const o = [];
        for (let k = 0; k <= n; ++k) {
            const a = Math.PI / 2 * k / n * 0.86;
            o.push([r * Math.cos(a), -12.05 + (top + 12.05) * Math.sin(a) / Math.sin(Math.PI / 2 * 0.86)]);
        }
        return down ? o.reverse() : o;
    }

    component Enamel: PrincipledMaterial {
        baseColor: "#0d0909"; roughness: 0.34; specularAmount: 0.7
        clearcoatAmount: 1; clearcoatRoughnessAmount: 0.10
        roughnessMap: Tex { file: "smudge.png"; tile: 2 }
    }
    component Brass: PrincipledMaterial {
        baseColor: "#c98f45"; metalness: 1; roughness: 0.42
        roughnessMap: Tex { file: "smudge.png"; tile: 3 }
    }

    Model {
        geometry: Lathe { segments: 96; crease: 40
            profile: [[0, 0], [9.2, 0], [9.5, 0.15], [9.6, 0.5], [9.55, 1.0], [9.2, 1.35], [8.6, 1.5], [4.0, 1.85], [2.2, 2.2], [1.7, 2.8], [1.5, 3.6], [0, 3.6]] }
        materials: Enamel {}
    }
    Model {
        geometry: Lathe { crease: 40; profile: [[9.62, 0.55], [9.78, 0.62], [9.78, 0.80], [9.62, 0.88]] }
        materials: Brass {}
    }
    Model { // collar
        y: 3.5
        geometry: Lathe { crease: 40; profile: [[0, 0], [1.25, 0], [1.35, 0.1], [1.35, 0.9], [1.25, 1.0], [0.75, 1.1], [0.7, 1.6], [0, 1.6]] }
        materials: Brass {}
    }
    Model { // gooseneck
        geometry: Tube {
            radius: 0.55; sides: 28; steps: 24
            path: [[0, 4, 0], [0, 18, 0], [0.4, 31, 0.1], [4.5, 43, 1.8], [14, 50, 5.6], [25, 48.5, 10.4], [lamp.head.x, lamp.head.y, lamp.head.z]]
        }
        materials: Enamel {}
    }
    Node {
        id: shadeNode
        position: lamp.head
        eulerRotation: lamp.tilt
        Model { // outside
            geometry: Lathe { segments: 96; crease: 38
                profile: [[11.0, -12.4], [11.12, -12.3]].concat(lamp.dome(11.05, -3.0, 28, false), [[2.42, -2.8], [2.4, 0.2], [2.2, 0.5], [1.0, 0.8], [0.6, 1.4], [0, 1.4]]) }
            materials: Enamel {}
        }
        Model { // rim
            geometry: Lathe { segments: 96; crease: 60; smooth: false
                profile: [[11.0, -12.5], [11.25, -12.45], [11.3, -12.25], [11.15, -12.05]] }
            materials: Brass {}
        }
        Model { // inside, lit by the bulb
            castsShadows: false
            geometry: Lathe { segments: 96; crease: 60
                profile: [[0, -3.75]].concat(lamp.dome(10.8, -3.75, 24, true), [[11.0, -12.5]]) }
            materials: PrincipledMaterial {
                baseColor: "#fff0dc"; roughness: 0.6
                emissiveFactor: Qt.vector3d(1.0 * 1.7 * lamp.power, 0.62 * 1.7 * lamp.power, 0.30 * 1.7 * lamp.power)
            }
        }
        Model { // bulb
            castsShadows: false; receivesShadows: false
            geometry: Lathe { smooth: true; profile: [[0, -11.2], [1.6, -10.9], [2.8, -9.8], [3.0, -8.4], [2.3, -6.9], [1.4, -5.6], [1.3, -4.0]] }
            materials: PrincipledMaterial { lighting: PrincipledMaterial.NoLighting; baseColor: Qt.rgba(1, 0.85, 0.62, 1); emissiveFactor: Qt.vector3d(9 * lamp.power, 6.6 * lamp.power, 3.9 * lamp.power) }
        }
        SpotLight {
            y: -11.7
            eulerRotation.x: -90
            color: lamp.glow
            brightness: 3.5 * lamp.power
            coneAngle: lamp.cone; innerConeAngle: 70
            castsShadow: lamp.shadows; use32BitShadowmap: true
            shadowMapQuality: Light.ShadowMapQualityUltra
            shadowMapFar: lamp.sfar
            shadowBias: lamp.sbias
            shadowFactor: 100
            softShadowQuality: Light.PCF32
            pcfFactor: lamp.spcf
        }
    }
}
