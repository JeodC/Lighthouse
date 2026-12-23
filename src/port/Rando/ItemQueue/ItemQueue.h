#ifndef RANDO_ITEM_QUEUE_H
#define RANDO_ITEM_QUEUE_H

#include <cstdint>
#include <vector>

#include "port/Rando/Types.h"

namespace Rando {

namespace ItemQueue {

int32_t GetReceivedCount(RandoItemType randoItemType, int32_t levelId);
int32_t GetReceivedCount(RandoItemId randoItemId);
// For the render thread, which passes the save it started drawing.
bool IsEligible(const RandoSaveData& rando, RandoCheckId randoCheckId);
bool IsEligible(RandoCheckId randoCheckId);
void AddCheck(RandoCheckId randoCheckId);
void RequeueMissedItems();
// Collecting a check's spot gives what it holds. Clearing it, from the Save Editor, doesn't take the item back.
void SetCollected(RandoCheckId randoCheckId, bool collected);

// Marks a check collected and gives its item quietly: no jig, texts or fanfare. A trap is skipped.
void AdoptCheck(RandoCheckId randoCheckId);
// True while the queue gives an item.
bool IsGiving();
// This file's collected checks, a bit per check in RandoCheckId's order, for the team's save.
std::vector<uint8_t> GetTeamChecks();
// Takes the team's: gives the file what they hold and it hasn't received, and takes back what it received from a
// check the team doesn't have. A check with a game flag goes by the flag, which the team's save sets first.
void SetTeamChecks(const std::vector<uint8_t>& collected);
// kind = AnchorCollectibleSpace: a jiggy's, empty honeycomb's or Mumbo token's check, or RC_UNKNOWN.
RandoCheckId GetCheckByCollectible(int32_t kind, int32_t id);

} // namespace ItemQueue

} // namespace Rando

#endif // RANDO_ITEM_QUEUE_H
