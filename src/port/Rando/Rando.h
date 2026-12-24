#ifndef RANDO_H
#define RANDO_H

#include <cstdint>
#include <string>
#include <string_view>

#include "port/Rando/Types.h"

#define IS_RANDO (Rando::SaveData() != nullptr)
#define RANDO_SAVE_CHECKS Rando::SaveData()->randoSaveChecks
#define RANDO_SAVE_OPTIONS Rando::SaveData()->randoSaveOptions
// GetPlacementHash of the file in play, for Anchor's rooms. 0 outside a rando file.
#define RANDO_SEED (IS_RANDO ? Rando::GetPlacementHash() : 0)

namespace Rando {

RandoSaveData* SaveData();
std::string NormalizeSeed(std::string_view text);

// What the file placed at a check (RandoSaveCheck::randoItemId). RI_UNKNOWN for RC_UNKNOWN.
inline RandoItemId GetHeldItem(RandoCheckId randoCheckId) {
    return SaveData()->randoSaveChecks[randoCheckId].randoItemId;
}

inline bool IsPlaced(RandoCheckId randoCheckId) {
    return GetHeldItem(randoCheckId) != RI_UNKNOWN;
}

bool IsShuffled(RandoCheckId randoCheckId);
// A hash of a game's seed and what every check holds.
uint32_t GetPlacementHash(const RandoSaveData& rando);
uint32_t GetPlacementHash();
// The Anchor room's game, or nullptr for none. A new rando file copies it instead of using the menu's seed and
// settings.
void SetRoomGame(const RandoSaveData* game);
// GetPlacementHash of the room's game, or 0 without one.
uint32_t GetRoomGameHash();

// FNV-1a. std::hash differs between standard libraries.
inline uint32_t Hash(std::string_view text) {
    uint32_t hash = 2166136261u;
    for (const char c : text) {
        hash = (hash ^ (uint8_t)c) * 16777619u;
    }
    return hash;
}

} // namespace Rando

#endif // RANDO_H
