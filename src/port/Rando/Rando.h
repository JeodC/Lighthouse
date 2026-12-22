#ifndef RANDO_H
#define RANDO_H

#include <string>
#include <string_view>

#include "port/Rando/Types.h"
#include "port/ShipUtils.h"

#define IS_RANDO (Rando::SaveData() != nullptr)
#define RANDO_SAVE_CHECKS Rando::SaveData()->randoSaveChecks
// The file in play's seed as a number, for Anchor's rooms. 0 outside a rando file.
#define RANDO_SEED (IS_RANDO ? Ship_Hash(Rando::SaveData()->seed) : 0)

namespace Rando {

RandoSaveData* SaveData();
std::string NormalizeSeed(std::string_view text);

// False for a check no option can shuffle, and for RC_UNKNOWN.
inline bool IsPlaced(RandoCheckId randoCheckId) {
    return SaveData()->randoSaveChecks[randoCheckId].randoItemId != RI_UNKNOWN;
}

} // namespace Rando

#endif // RANDO_H
