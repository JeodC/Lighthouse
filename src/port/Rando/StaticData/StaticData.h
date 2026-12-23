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

// A note, a blue egg or an extra life a map's setup places.
struct RandoStaticSpot {
    RandoCheckId randoCheckId;
    map_e mapId;
    int16_t position[3];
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

// Whether a file with these options places a check. A kind the game keeps an id for is placed in every file, so its
// totals have one source. Any other is the game's own while its shuffle is off. The Stop 'N' Swop items are placed in
// a hunt for them too.
inline bool IsPlacedBy(const int32_t* options, RandoCheckId randoCheckId) {
    const RandoStaticCheck& check = Checks[randoCheckId];
    if (check.randoOptionId == RO_MAX) {
        return false;
    }
    const bool isHunted =
        check.randoCheckType == RCTYPE_STOP_N_SWOP && options[RO_GAME_MODE] == RO_GAME_MODE_STOP_N_SWOP_HUNT;
    return IsShuffledBy(options, randoCheckId) || isHunted || check.randoCheckType == RCTYPE_JIGGY ||
           check.randoCheckType == RCTYPE_EMPTY_HONEYCOMB || check.randoCheckType == RCTYPE_MUMBO_TOKEN;
}

RandoCheckId GetCheckBySpot(int32_t mapId, int32_t x, int32_t y, int32_t z);
const RandoStaticSpot* GetSpot(RandoCheckId randoCheckId); // nullptr for a check the setup doesn't place
RandoCheckId GetCheckByDrop(int32_t mapId, int32_t bundleId, int32_t index, int32_t x, int32_t z);
RandoCheckId GetCheckByFlag(RandoCheckType randoCheckType, int32_t flag);
RandoCheckId GetCheckByKey(std::string_view key);
RandoItemId GetItemByKey(std::string_view key);
RandoOptionId GetOptionByName(std::string_view name);

} // namespace StaticData

} // namespace Rando

#endif // RANDO_STATIC_DATA_H
