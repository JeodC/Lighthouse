#ifndef RANDO_SPOTS_H
#define RANDO_SPOTS_H

#include "port/Rando/Types.h"

#include "functions.h"

namespace Rando {

// The level's Jinjo of a color (a Jinjo item's param).
RandoCheckId GetJinjoCheck(int32_t levelId, int32_t color);
// The check an actor is the spot of, RC_UNKNOWN for any other actor.
RandoCheckId GetCheckOf(Actor* actor);
// What a check's spot shows: what it holds, or for a trap another shuffled check's item, the same one every time.
RandoItemId GetShownItem(RandoCheckId randoCheckId);
// Takes a collected check's pickup out of the map in play.
void RemoveSpot(RandoCheckId randoCheckId);
// A bit per color (a Jinjo item's param) of the level's Jinjos owned.
s32 GetOwnedJinjos(int32_t levelId);
// The check of a note, blue egg, extra life or honeycomb actor.
RandoCheckId GetPickupCheck(Actor* actor);
// Whether a sprite prop's sprite is a note's or a blue egg's.
bool IsPickupSprite(s32 sprite);

} // namespace Rando

#endif // RANDO_SPOTS_H
