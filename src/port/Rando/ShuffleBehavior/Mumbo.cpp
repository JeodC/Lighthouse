/*
 *  In rando, paying Mumbo is a check, and a transformation is an item. Mumbo
 *  marks a transformation paid with a file progress flag on the first cast,
 *  which is the check.
 *
 *  Mumbo's T. rex talk and his mistake don't happen in rando. The mistake's
 *  second cast would be refused for a transformation that isn't owned, and
 *  leave Banjo a washing machine.
 */

#include "port/Enhancements/Events/Hooks/Events.h"
#include "port/Rando/ItemQueue/ItemQueue.h"
#include "port/Rando/Rando.h"
#include "port/Rando/StaticData/StaticData.h"
#include "port/ShipInit.hpp"

#include "functions.h"

// Paying Mumbo is a check, and a transformation is an item. Mumbo marks a transformation paid with a file progress
// flag as he first casts it, and that flag is the check's. He stays as he is, and casts what's owned. Nothing is
// taken for it (MiscBehavior/Spending.cpp).
namespace Rando {

static RandoCheckId GetPaymentCheck(s32 transformation) {
    return StaticData::GetCheckByFlag(RCTYPE_MUMBO_PAYMENT,
                                      FILEPROG_90_PAID_TERMITE_COST + transformation - TRANSFORM_2_TERMITE);
}

static void RegisterMumbo_Init() {
    COND_HOOK(OnGameFlagSet, EVENT_PRIORITY_NORMAL, IS_RANDO, [](IEvent* event) {
        auto* ev = (OnGameFlagSet*)event;
        if (ev->flagSpace == ANCHOR_FLAGSPACE_FILE_PROGRESS && ev->length == 1 && ev->value) {
            ItemQueue::AddCheck(StaticData::GetCheckByFlag(RCTYPE_MUMBO_PAYMENT, ev->index));
        }
    });

    // He marks it paid after the cast. Paying for the magic his own hut holds casts it at once, as in the game.
    COND_VB_SHOULD(VB_MUMBO_RANDOM_EVENT, EVENT_PRIORITY_NORMAL, IS_RANDO, { *should = false; });

    COND_VB_SHOULD(VB_MUMBO_CAST, EVENT_PRIORITY_NORMAL, IS_RANDO, {
        const RandoCheckId check = GetPaymentCheck(va_arg(args, s32));
        if (!IsPlaced(check)) {
            return;
        }
        const RandoItemId own = StaticData::Checks[check].randoItemId;
        const bool isPayingForIt = !ItemQueue::IsEligible(check) && RANDO_SAVE_CHECKS[check].randoItemId == own;
        if (ItemQueue::GetReceivedCount(own) == 0 && !isPayingForIt) {
            *should = false;
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterMumbo_Init, { "IS_RANDO" });

} // namespace Rando
