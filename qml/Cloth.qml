import QtQuick3D
// Book cloth, dyed with baseColor
PrincipledMaterial {
    baseColor: "#8e0c0c"
    baseColorMap: Tex { file: "linen_grey.jpg" }
    normalMap: Tex { file: "rough_linen_nor.jpg" }
    normalStrength: 0.75
    roughness: 0.86
    specularAmount: 0.35
}
