#ifndef RANDO_H
#define RANDO_H

#include <string>
#include <string_view>

#include "port/Rando/Types.h"
#include "port/ShipUtils.h"

#define IS_RANDO (Rando::SaveData() != nullptr)
// The file in play's seed as a number, for Anchor's rooms. 0 outside a rando file.
#define RANDO_SEED (IS_RANDO ? Ship_Hash(Rando::SaveData()->seed) : 0)

namespace Rando {

RandoSaveData* SaveData();
std::string NormalizeSeed(std::string_view text);

} // namespace Rando

#endif // RANDO_H
