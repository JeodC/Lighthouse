#ifndef RANDO_SPOTS_H
#define RANDO_SPOTS_H

#include "port/Rando/Types.h"

#include "functions.h"

namespace Rando {

// The level's Jinjo of a color (a Jinjo item's param).
RandoCheckId GetJinjoCheck(int32_t levelId, int32_t color);
// The check an actor is the spot of, RC_UNKNOWN for any other actor.
RandoCheckId GetCheckOf(Actor* actor);
// The check a pickup's prop is the spot of: a sprite prop or an actor's prop.
RandoCheckId GetCheckOf(const Prop* prop);
// What a check's spot shows: what it holds, or for a trap another shuffled check's item, the same one every time.
RandoItemId GetShownItem(RandoCheckId randoCheckId);
// Takes a collected check's pickup out of the map in play.
void RemoveSpot(RandoCheckId randoCheckId);
// Whether a spot shows an item that doesn't look like its vanilla one.
bool ShowsAnotherItem(RandoCheckId randoCheckId);
// For a spot being collected. When it showed another item, plays that item's sparkles or a Jinjo's flight and
// returns true.
bool PlayShownItemCollected(RandoCheckId randoCheckId, const f32 position[3]);
// A Jinjo that jumps and flies off from where a spot showed one. GetCheckOf gives RC_UNKNOWN for it.
void FlyJinjoOff(RandoItemId jinjo, const f32 position[3]);
bool IsFlyingOff(Actor* actor);
// A bit per color (a Jinjo item's param) of the level's Jinjos owned.
s32 GetOwnedJinjos(int32_t levelId);
// The check of a note, blue egg, extra life or honeycomb actor.
RandoCheckId GetPickupCheck(Actor* actor);
// The spot of a check that doesn't have one in the map: an extra life's actor that falls from where it's spawned,
// drawn as what the check holds. nullptr when the spawn fails.
Actor* SpawnFallingSpot(RandoCheckId randoCheckId, f32 position[3]);
// Whether a sprite prop's sprite is a note's or a blue egg's.
bool IsPickupSprite(s32 sprite);
// Cheato's reminder of a code, for one found away from him.
void ShowCheatReminder(RandoItemId cheat);

} // namespace Rando

#endif // RANDO_SPOTS_H
