#ifndef RANDO_SPOTS_H
#define RANDO_SPOTS_H

#include "port/Rando/Types.h"

#include "functions.h"

namespace Rando {

// The level's Jinjo of a color (a Jinjo item's param).
RandoCheckId GetJinjoCheck(int32_t levelId, int32_t color);
// The check an actor is the spot of, RC_UNKNOWN for any other actor.
RandoCheckId GetCheckOf(Actor* actor);
// A bit per color (a Jinjo item's param) of the level's Jinjos owned.
s32 GetOwnedJinjos(int32_t levelId);

} // namespace Rando

#endif // RANDO_SPOTS_H
