#ifndef RANDO_STATIC_DATA_H
#define RANDO_STATIC_DATA_H

#include <string_view>

#include "port/Rando/Types.h"

extern "C" {
#include "enums.h"
}

namespace Rando {

namespace StaticData {

struct RandoStaticCheck {
    RandoCheckId randoCheckId;
    const char* key; // the id as text, for saves
    const char* name;
    RandoCheckType randoCheckType;
    int32_t flag; // its jiggy, empty honeycomb or Mumbo token id, a Jinjo's level << 4 | color + 1, or 0
    level_e levelId;
    RandoItemId randoItemId;     // vanilla
    RandoOptionId randoOptionId; // RO_MAX when nothing shuffles it
};

struct RandoStaticItem {
    RandoItemId randoItemId;
    const char* key;
    const char* article;
    const char* name;
    RandoItemType randoItemType;
    level_e levelId; // the world whose total it counts toward, or 0
    int32_t param;   // by type: Jinjo color, ability or Stop 'N' Swop item
};

struct RandoStaticOption {
    RandoOptionId randoOptionId;
    const char* name;
    const char* cvar;
    int32_t defaultValue;
};

extern const RandoStaticCheck Checks[RC_MAX];
extern const RandoStaticItem Items[RI_MAX];
extern const RandoStaticOption Options[RO_MAX];

// Whether a file with these options shuffles a check.
inline bool IsShuffledBy(const int32_t* options, RandoCheckId randoCheckId) {
    const RandoOptionId option = Checks[randoCheckId].randoOptionId;
    return option != RO_MAX && options[option] != RO_GENERIC_OFF;
}

RandoCheckId GetCheckByFlag(RandoCheckType randoCheckType, int32_t flag);
RandoCheckId GetCheckByKey(std::string_view key);
RandoItemId GetItemByKey(std::string_view key);
RandoOptionId GetOptionByName(std::string_view name);

} // namespace StaticData

} // namespace Rando

#endif // RANDO_STATIC_DATA_H
