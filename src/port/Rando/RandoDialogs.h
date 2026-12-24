#ifndef RANDO_DIALOGS_H
#define RANDO_DIALOGS_H

#include <string>

#include "port/Rando/Types.h"

// A file in port/rando/lang for a dialog language, picked by its "language_name" (Language.h's names). A language
// without one gets en_US.json. Under "randomizer":
//
// - "dialogs": the lines to replace, by dialog asset. Only the id in front of the name is read. "0.2" is the third
//   line in the bottom box and "1.0" the first in the top box. null removes one of the words a line's ~ stands for.
// - "shared_lines": lines the randomizer adds, by key.
// - "items": a language's forms of an item's name, such as "RI_JIGGY_MUMBOS_MOUNTAIN": { "name": "PUZZLE" }. Optional.
//
// {name} is the item and {a} is the item with its article. A language pack translates a line, or an item's English
// form, through its string table.
//
// Beside "randomizer": "glyphs" gives the slot in the language's dialog font for each character the font keeps away
// from its ASCII place, as a slot number or the ASCII characters to write, and "line_start" the slots every line
// begins with.
namespace Rando {

namespace Dialogs {

// The dialog with the file's lines for that asset, or "" when the file doesn't replace it or its layout doesn't match.
std::string ReplaceLines(const char* dialog, int32_t asset, RandoItemId randoItemId);
// The file's line, not in font slots yet. A line break in it starts a new line of the box.
std::string GetSharedLine(const char* key, RandoItemId randoItemId);
// The dialog in which one speaker says a line in the bottom box, in the language's font slots.
std::string MakeSpokenDialog(char speaker, const std::string& line);

} // namespace Dialogs

} // namespace Rando

#endif // RANDO_DIALOGS_H
