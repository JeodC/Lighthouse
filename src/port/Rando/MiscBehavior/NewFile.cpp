/*
 *  A file always starts with the held jump and the note door lesson. Bottles
 *  offers his tutorial until a Spiral Mountain move is known, and the note
 *  door lesson would interrupt at the first note door.
 */

#include "port/Enhancements/Events/Hooks/Events.h"
#include "port/Rando/Rando.h"
#include "port/ShipInit.hpp"

#include "functions.h"

namespace Rando {
static void RegisterNewFile_Init() {
    COND_HOOK(OnNewGame, EVENT_PRIORITY_NORMAL, IS_RANDO, [](IEvent* event) {
        player_unlockAbility(ABILITY_A_HOLD_A_JUMP_HIGHER);
        player_unlockAbility(ABILITY_13_1ST_NOTEDOOR);
    });
}

static RegisterShipInitFunc initFunc(RegisterNewFile_Init, { "IS_RANDO" });

} // namespace Rando
