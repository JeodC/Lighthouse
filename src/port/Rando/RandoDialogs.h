#ifndef RANDO_DIALOGS_H
#define RANDO_DIALOGS_H

#include <string>

#include "port/Rando/Types.h"

// port/rando/lang/en_US.json, under "randomizer":
//
// - "shared_lines": lines the randomizer adds, by key.
// - "items": a language's forms of an item's name, such as "RI_JIGGY_MUMBOS_MOUNTAIN": { "name": "PUZZLE" }. Optional.
//
// {name} is the item and {a} is the item with its article. A language pack translates a line, or an item's English
// form, through its string table.
namespace Rando {

namespace Dialogs {

std::string GetSharedLine(const char* key, RandoItemId randoItemId);

} // namespace Dialogs

} // namespace Rando

#endif // RANDO_DIALOGS_H
