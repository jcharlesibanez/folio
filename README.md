# ps: this is all vibecoded w claude :(
# Folio
Read PDFs as books on a 3D desk.

    folio file.pdf ...    put PDFs on the desk and open the first
    folio                 the desk as you left it

`~/.local/bin/folio` links to `run.sh`. If Folio is already open, the PDFs go to that window.
Also: `Super+O` (in `~/.config/hypr/hyprland.lua`), Folio in wofi, and right-click a PDF in Dolphin, "Open in Folio".
The terminal you typed it in closes once the desk is on screen, unless there is an error to read or another job running in it.

## Keys (`?` or `F1` shows them all)
**Desk:** `h j k l` choose a book, `Enter` open, `o` add a PDF (or drop one on the window), `x` take it off the desk
(the file stays where it is), `u` put it back, `q` quit. The desk holds 24 books.

**Book:** `h l` turn (hold for more), `j k` chapters (ten pages if there are none), `12g` go to page 12, `gg` `G` first and last page,
`/` search, `n N` next and previous match, `i` swap light and dark, `s` one page at a time, `- +` lean in, `q` or `Esc` back to the desk.
Leaning in: `h j k l` move, `H J K L` turn, `0` the whole spread.

**Console:** `:` or `;` (or `/` on the desk) opens it; it lists what fits as you type, `Tab` completes, `↑` brings back earlier ones.
`dark others` makes the page edges dark for a PDF that is already dark (`light others` undoes it), `others`, `cover` and `ribbon` take a colour,
`lamp 130`, `page 12`, `find words`, `reset book` and so on. Changes to a book are remembered with it. New commands go in `commandList` in `qml/Main.qml`.

**Mouse:** click a book to choose it and again to open it; drag a page to turn it, click its outer edge, or scroll; double-click to lean in,
then drag to move; Ctrl+scroll zooms at the pointer.

**Room:** `Tab` opens the panel (`j k` choose, `h l` change, `Backspace` reset one, `R` reset all). Without it: `[ ]` lamp, `, .` warmth,
`{ }` window glow, `< >` room light, arrows look around, Shift+arrows move the seat, PgUp/PgDn seat height, `v` next view, `0` back to your seat.

Everything is kept in `~/.local/state/folio`: `room.ini` for the room, `books.json` for the desk and your place in each book. Passwords are never saved.

## Code
- `src/` C++: PDF reading, meshes, screenshot mode. `qml/` the scene. `tools/make-textures.py` rebuilds generated textures.
- `desktop/` originals of the wofi entry, Dolphin menu and icon, installed in `~/.local/share/{applications,kio/servicemenus,icons/hicolor/scalable/apps}`.
- Build: `qmake6 -o build.mk folio.pro && make -f build.mk -j8`
- `./shot.sh out.png[:prop=value,...]` renders a picture without opening a window; see `src/shot.cpp` for props, `room.*` settings and simulated keys.
- `.deps/` holds an unpacked copy of Arch's `qt6-quick3d`; it can go once the system package is installed (then rebuild).

Photo textures (dark_wood, leather_red_03, rough_linen, painted_plaster_wall) are CC0 from polyhaven.com.
- `src/library.*` is the list of books and your place in each; `qml/DeskBook.qml` moves a book between its pile and the mat, `qml/BookInsides.qml` draws the pages of the open one.
- `src/book.*` is the book itself: how the spine, covers and leaves bend. `tests/run.sh` checks it with random page turning.
- `ONE=1 ./shot.sh spec...` takes several pictures in one run, each carrying on from the last.
