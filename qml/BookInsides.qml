import QtQuick
import QtQuick3D
import Folio 1.0

// What you see once a book is open: endpapers, the two pages on top, and leaves in the air
Node {
    id: inside
    required property Book owner
    readonly property Book book: owner
    readonly property BookModel sim: owner.model

    // ---- page pictures ----
    // Two dozen pages are kept ready: the ones on show, the ones about to be, then their neighbours
    readonly property int room: 24
    property var held: new Array(24).fill(0)      // page in each slot
    property var where: ({})                      // page -> slot
    readonly property string scene: sim.landed + "," + sim.resting + "," + sim.goal + "," + book.pages
    onSceneChanged: plan()
    Component.onCompleted: plan()
    function plan() {
        const want = [], add = p => { if (p >= 1 && p <= book.pages && want.length < room && !want.includes(p)) want.push(p); };
        add(2 * sim.landed); add(2 * sim.resting + 1);
        for (let k = 0; k < air.count; ++k) { const a = air.objectAt(k); if (a) { add(a.frontPage); add(a.backPage); } }
        const ahead = sim.pagesAhead();
        for (let k = 0; k < Math.min(8, ahead.length); ++k) add(ahead[k]);
        for (let d = 0; d < room; ++d) { add(2 * sim.goal + 1 + d); add(2 * sim.goal - d); }
        const next = held.slice(), map = {};
        const missing = want.filter(p => !held.includes(p));
        for (let k = 0; k < room; ++k) if (!want.includes(next[k])) next[k] = missing.length ? missing.shift() : 0;
        for (let k = 0; k < room; ++k) if (next[k]) map[next[k]] = k;
        held = next;
        where = map;
    }
    function pic(p) { const k = where[p]; return k === undefined ? null : ring.objectAt(k); }

    Texture { id: whitePage; source: "../assets/tex/white.png" }
    component Pic: PageSlot {
        path: book.path
        aspect: book.w / book.h
        marks: page > 0 && book.text && book.text.version >= 0 ? book.text.marks(page) : []
        markFirst: page > 0 && book.text !== null && book.text.version >= 0 && book.text.holdsCurrent(page)
    }
    Repeater3D {
        id: ring
        model: inside.room
        Pic {
            page: inside.held[index]
            pixels: Math.round(book.pagePixels * Math.min(1.4, Math.sqrt(book.w / book.h / 0.75)))
            priority: 100 - Math.abs(page - 2 * sim.goal)
        }
    }
    Pic { id: leftSharp; pixels: book.sharpPixels; region: book.leftView; priority: 200
        page: book.sharpPixels > 0 && book.leftView.width > 0 && sim.landed > 0 ? leftTop.pageNumber : 0 }
    Pic { id: rightSharp; pixels: book.sharpPixels; region: book.rightView; priority: 200
        page: book.sharpPixels > 0 && book.rightView.width > 0 && rightTop.pageNumber <= book.pages ? rightTop.pageNumber : 0 }

    component Endpaper: PrincipledMaterial {
        baseColorMap: Tex { file: "endpaper.jpg" }
        normalMap: Tex { file: "paper_nor.png"; tile: 5 }
        normalStrength: 0.5; roughness: 0.5; specularAmount: 0.45
    }
    Model { visible: sim.open > 0; geometry: BookMesh { book: sim; part: BookMesh.FrontPaper } materials: Endpaper {} }
    Model { visible: sim.open > 0; geometry: BookMesh { book: sim; part: BookMesh.BackPaper } materials: Endpaper {} }

    Model {
        id: leftTop
        readonly property int pageNumber: 2 * sim.landed
        visible: sim.landed > 0
        geometry: BookMesh { book: sim; part: BookMesh.LeftPage }
        materials: Paper { blank: whitePage; even: book.even; dark: book.darkness; plain: book.dye; face: inside.pic(leftTop.pageNumber); closeUp: leftSharp }
    }
    Model {
        id: rightTop
        readonly property int pageNumber: 2 * sim.resting + 1
        visible: sim.resting < sim.sheets
        geometry: BookMesh { book: sim; part: BookMesh.RightPage }
        materials: Paper { blank: whitePage; even: book.even; dark: book.darkness; plain: book.dye; face: inside.pic(rightTop.pageNumber); closeUp: rightSharp }
    }

    // ---- leaves in the air ----
    Repeater3D {
        id: air
        model: 7
        Node {
            readonly property int frontPage: frontMesh.frontPage
            readonly property int backPage: frontMesh.backPage
            onFrontPageChanged: inside.plan()
            visible: frontMesh.sheet >= 0
            Model {
                geometry: BookMesh { id: frontMesh; book: sim; part: BookMesh.AirFront; slot: index }
                materials: Paper { blank: whitePage; even: book.even; dark: book.darkness; plain: book.dye; thin: 0.42; face: inside.pic(frontMesh.frontPage); behind: inside.pic(frontMesh.backPage) }
            }
            Model {
                geometry: BookMesh { id: backMesh; book: sim; part: BookMesh.AirBack; slot: index }
                materials: Paper { blank: whitePage; even: book.even; dark: book.darkness; plain: book.dye; thin: 0.42; face: inside.pic(backMesh.backPage); behind: inside.pic(backMesh.frontPage) }
            }
        }
    }
}
