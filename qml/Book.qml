import QtQuick
import QtQuick3D
import Folio 1.0

// A quarter-bound hardback, closed or open. Origin: under the spine edge of the pages, on the table.
Node {
    id: book
    property string path
    property color cloth: "#8a0b0b"
    property string title
    property string error
    property int pages: 0
    property size pageCm: Qt.size(21.59, 27.94)
    property real coverPixels: 1600
    readonly property alias model: sim
    readonly property var insides: loader.item

    // Real page size, kept to something that fits the desk
    readonly property real fit: Math.min(1, 34 / Math.max(pageCm.width, pageCm.height, 1))
    readonly property real w: pageCm.width * fit
    readonly property real h: pageCm.height * fit
    readonly property real block: Math.max(0.55, Math.min(5.5, 0.45 + pages * 0.0085))
    readonly property real board: 0.30
    readonly property real over: 0.32          // covers overhang the pages
    readonly property real thick: block + 2 * board
    readonly property real strip: Math.min(3.0, w * 0.16)

    BookModel { id: sim; width: book.w; height: book.h; block: book.block; pages: book.pages }

    // ---- opening ----
    property bool wantOpen: false
    readonly property bool isOpen: wantOpen && sim.open > 0.999
    property real openness: wantOpen ? 1 : 0
    Behavior on openness { NumberAnimation { duration: 1150; easing.type: Easing.InOutCubic } }
    onOpennessChanged: sim.open = openness
    // Pages are only drawn for a book that is open
    readonly property bool live: wantOpen || openness > 0

    property bool dark: false                    // light print on dark paper
    property real darkness: dark ? 1 : 0
    Behavior on darkness { NumberAnimation { duration: 350; easing.type: Easing.InOutQuad } }
    // What the paper itself looks like where nothing is printed: the page edges at the sides, and pages still being drawn
    property bool darkPaper: false
    property color edgeDye: "white"
    property color ribbon: "#a80808"
    property real dye: darkPaper ? 1 : 0
    Behavior on dye { NumberAnimation { duration: 350; easing.type: Easing.InOutQuad } }
    readonly property real edgeDark: dye + darkness - 2 * dye * darkness   // swapping light and dark swaps the paper too
    property real even: 0                        // 0 = lit by the lamp only, 1 = evenly lit
    property PdfText text: null                  // search hits to mark

    // Sharp patches over what you can see when leaning in; Main says which part
    property rect leftView: Qt.rect(0, 0, 0, 0)
    property rect rightView: Qt.rect(0, 0, 0, 0)
    property int sharpPixels: 0
    property int pagePixels: 1240

    // ---- turning ----
    readonly property alias goal: sim.goal
    function turnTo(sheet) {
        const to = Math.max(0, Math.min(sim.sheets, sheet));
        if (to === sim.goal || sim.grabbed) return false;
        sim.goal = to;
        return true;
    }
    function turn(n) { return turnTo(sim.goal + n); }
    FrameAnimation { running: sim.moving; onTriggered: sim.advance(frameTime) }
    // the pages you will be looking at once everything has landed
    readonly property int leftPage: 2 * sim.goal >= 1 && 2 * sim.goal <= pages ? 2 * sim.goal : 0
    readonly property int rightPage: 2 * sim.goal + 1 <= pages ? 2 * sim.goal + 1 : 0

    // ---- covers ----
    component Board: Model {
        castsShadows: true
        geometry: RoundedBox { size: Qt.vector3d(book.w + book.over - 0.55, book.board, book.h + 2 * book.over); radius: 0.11; segments: 4; texSize: 27 }
        materials: Cloth { baseColor: book.cloth }
        x: 0.55 + (book.w + book.over - 0.55) / 2
    }
    Node {
        position: sim.backPos; eulerRotation.z: sim.backAngle
        Board { y: -book.board / 2 }
        // Ribbon marker, tucked in before the back cover
        Model {
            geometry: Tube {
                radius: 0.30; radius2: 0.022; sides: 12; steps: 14; up: Qt.vector3d(0, 1, 0)
                path: [[0.6, 0.03, -book.h / 2 + 0.3], [book.w * 0.26, 0.03, 0], [book.w * 0.42, 0.03, book.h / 2 - 3], [book.w * 0.42, 0.03, book.h / 2 + 0.25],
                       [book.w * 0.425, -0.02, book.h / 2 + 0.75], [book.w * 0.44, -0.24, book.h / 2 + 1.7],
                       [book.w * 0.47, -0.27, book.h / 2 + 3.4], [book.w * 0.485, -0.26, book.h / 2 + 5.0]]
            }
            materials: PrincipledMaterial { baseColor: book.ribbon; roughness: 0.42; specularAmount: 0.7; cullMode: Material.NoCulling }
        }
    }
    Node {
        position: sim.frontPos; eulerRotation.z: sim.frontAngle
        Board { y: book.board / 2 }
        // The printed paper on the front board: page one of the PDF. Not drawn once it is face down.
        Model {
            visible: sim.frontAngle < 170
            x: book.strip + (book.w + book.over - book.strip - 0.01) / 2
            y: book.board + 0.012
            geometry: RoundedBox { size: Qt.vector3d(book.w + book.over - book.strip - 0.02, 0.03, book.h + 2 * book.over - 0.02); radius: 0.012; segments: 1; texSize: 10 }
            materials: PrincipledMaterial { baseColor: "#d8cfbd"; roughness: 0.7 }
        }
        Model {
            readonly property real pw: book.w + book.over - book.strip - 0.04
            visible: sim.frontAngle < 170
            x: book.strip + 0.01 + pw / 2
            y: book.board + 0.0285
            castsShadows: false
                geometry: Sheet { size: Qt.vector2d(book.w + book.over - book.strip - 0.04, book.h + 2 * book.over - 0.06) }
            materials: PrincipledMaterial {
                baseColor: "#a39d93"
                baseColorMap: Texture {
                    flipV: true
                    textureData: CoverTexture {
                        path: book.path
                        title: book.title
                        blank: book.error !== ""
                        pixels: book.coverPixels
                        aspect: (book.w + book.over - book.strip - 0.04) / (book.h + 2 * book.over - 0.06)
                    }
                    generateMipmaps: true; mipFilter: Texture.Linear
                }
                normalMap: Tex { file: "paper_nor.png"; tile: 5 }
                normalStrength: 0.6
                roughness: 0.62
                clearcoatAmount: 0.10; clearcoatRoughnessAmount: 0.42
            }
        }
    }
    Model { geometry: BookMesh { book: sim; part: BookMesh.Cloth } materials: Cloth { baseColor: book.cloth } }
    // Head and tail bands
    Node {
        position: sim.backPos; eulerRotation.z: sim.spineAngle
        scale.x: sim.spineRound
        Repeater3D {
            model: 2
            Model {
                z: (index ? 1 : -1) * (book.h / 2 + 0.06)
                geometry: Tube { radius: 0.085; sides: 10; steps: 8
                    path: {
                        const b = Math.min(0.75, 0.25 + book.block * 0.16) - 0.17, o = [];
                        for (let k = 0; k <= 8; ++k) {
                            const a = -Math.PI / 2 + Math.PI * k / 8;
                            o.push([-0.02 - b * Math.cos(a), book.block / 2 + (book.block / 2 - 0.07) * Math.sin(a), 0]);
                        }
                        return o;
                    } }
                materials: PrincipledMaterial { baseColor: Qt.rgba(0.85 - 0.60 * book.edgeDark, 0.79 - 0.75 * book.edgeDark, 0.66 - 0.62 * book.edgeDark, 1); roughness: 0.7 }
            }
        }
    }

    // ---- insides ----
    component Edges: PrincipledMaterial {
        baseColor: Qt.rgba(book.edgeDye.r * (1 - 0.82 * book.edgeDark), book.edgeDye.g * (1 - 0.85 * book.edgeDark), book.edgeDye.b * (1 - 0.85 * book.edgeDark), 1)
        baseColorMap: Tex { file: "edges_diff.png" }
        normalMap: Tex { file: "edges_nor.png" }
        normalStrength: 0.7; roughness: 0.9; specularAmount: 0.2
    }
    Model { visible: sim.landed > 0 || sim.moving; geometry: BookMesh { book: sim; part: BookMesh.LeftStack } materials: Edges {} }
    Model { geometry: BookMesh { book: sim; part: BookMesh.RightStack } materials: Edges {} }

    Loader3D {
        id: loader
        readonly property Book host: book
        active: book.live
        sourceComponent: BookInsides { owner: loader.host }
    }
}
