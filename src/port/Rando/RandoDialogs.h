#ifndef RANDO_DIALOGS_H
#define RANDO_DIALOGS_H

#include <string>

#include "port/Rando/Types.h"

// port/rando/lang/en_US.json, under "randomizer":
//
// - "dialogs": the lines to replace, by dialog asset. Only the id in front of the name is read. "0.2" is the third
//   line in the bottom box and "1.0" the first in the top box. null removes one of the words a line's ~ stands for.
// - "shared_lines": lines the randomizer adds, by key.
// - "items": a language's forms of an item's name, such as "RI_JIGGY_MUMBOS_MOUNTAIN": { "name": "PUZZLE" }. Optional.
//
// {name} is the item and {a} is the item with its article. A language pack translates a line, or an item's English
// form, through its string table.
namespace Rando {

namespace Dialogs {

// The dialog with the file's lines for that asset, or "" when the file doesn't replace it or its layout doesn't match.
std::string ReplaceLines(const char* dialog, int32_t asset, RandoItemId randoItemId);
std::string GetSharedLine(const char* key, RandoItemId randoItemId);

} // namespace Dialogs

} // namespace Rando

#endif // RANDO_DIALOGS_H
