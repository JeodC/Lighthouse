/*
 *  What a check's spot is and how it looks: the check an actor belongs to, the
 *  item a spot shows, and taking a collected check's spot out of the map.
 *
 *  A spot that waits is drawn as what it holds. A trap is drawn as the item of
 *  another shuffled check, the same one every time.
 */

#include "Spots.h"

#include "port/Enhancements/Events/Hooks/Events.h"
#include "port/Rando/DrawItem/DrawItem.h"
#include "port/Rando/ItemQueue/ItemQueue.h"
#include "port/Rando/Rando.h"
#include "port/Rando/StaticData/StaticData.h"
#include "port/ShipInit.hpp"

extern "C" {
Cube* cubeList_GetCubeAtPosition_s32(s32 position[3]);
extern ActorArray* suBaddieActorArray;
}

namespace Rando {
constexpr int32_t kDisguiseStride = 7919;

static RandoCheckId GetEggCheck() {
    switch (gsworld_getMap()) {
        case MAP_1D_MMM_CELLAR:
            return RC_MMM_SNS_CYAN_EGG;
        case MAP_61_CCW_WINTER_NABNUTS_HOUSE:
            return RC_CCW_SNS_YELLOW_EGG;
        case MAP_2C_MMM_BATHROOM:
            return RC_MMM_SNS_GREEN_EGG;
        case MAP_3F_RBB_CAPTAINS_CABIN:
            return RC_RBB_SNS_RED_EGG;
        case MAP_92_GV_SNS_CHAMBER:
            return RC_GV_SNS_BLUE_EGG;
        case MAP_8F_TTC_SHARKFOOD_ISLAND:
            return RC_TTC_SNS_PINK_EGG;
        default:
            return RC_UNKNOWN;
    }
}

RandoCheckId GetJinjoCheck(int32_t levelId, int32_t color) {
    return StaticData::GetCheckByFlag(RCTYPE_JINJO, levelId << 4 | (color + 1));
}

RandoCheckId GetCheckOf(Actor* actor) {
    switch (actor->marker->id) {
        case MARKER_52_JIGGY:
            return StaticData::GetCheckByFlag(RCTYPE_JIGGY, chjiggy_getJiggyId(actor));
        case MARKER_53_EMPTY_HONEYCOMB:
            return StaticData::GetCheckByFlag(RCTYPE_EMPTY_HONEYCOMB, func_802CA1C4(actor));
        case MARKER_39_MUMBO_TOKEN:
            return StaticData::GetCheckByFlag(RCTYPE_MUMBO_TOKEN, func_802E0CB0(actor));
        case MARKER_169_SNS_EGG:
            return GetEggCheck();
        case MARKER_168_ICE_KEY:
            return RC_FP_SNS_ICE_KEY;
        case MARKER_5A_JINJO_BLUE:
        case MARKER_5B_JINJO_GREEN:
        case MARKER_5C_JINJO_ORANGE:
        case MARKER_5D_JINJO_PINK:
        case MARKER_5E_JINJO_YELLOW:
            return GetJinjoCheck(level_get(), actor->marker->id - MARKER_5A_JINJO_BLUE);
        case MARKER_5F_MUSIC_NOTE:
        case MARKER_60_BLUE_EGG_COLLECTIBLE:
        case MARKER_61_EXTRA_LIFE:
        case MARKER_55_HONEYCOMB:
            return GetPickupCheck(actor);
        default:
            return RC_UNKNOWN;
    }
}

RandoItemId GetShownItem(RandoCheckId randoCheckId) {
    const RandoItemId held = RANDO_SAVE_CHECKS[randoCheckId].randoItemId;
    if (StaticData::Items[held].randoItemType != RITYPE_TRAP) {
        return held;
    }
    for (int32_t i = 0; i < RC_MAX; i++) {
        const RandoCheckId other = (RandoCheckId)((randoCheckId * kDisguiseStride + i) % RC_MAX);
        const RandoItemId item = RANDO_SAVE_CHECKS[other].randoItemId;
        if (IsShuffled(other) && StaticData::Items[item].randoItemType != RITYPE_TRAP && CanDrawItem(item)) {
            return item;
        }
    }
    return held;
}

void RemoveSpot(RandoCheckId randoCheckId) {
    if (suBaddieActorArray != nullptr) {
        for (Actor* actor = suBaddieActorArray->data; actor < suBaddieActorArray->data + suBaddieActorArray->cnt;
             actor++) {
            if (actor->marker != nullptr && GetCheckOf(actor) == randoCheckId) {
                marker_despawn(actor->marker);
            }
        }
    }
    const StaticData::RandoStaticSpot* spot = StaticData::GetSpot(randoCheckId);
    if (spot == nullptr || spot->mapId != gsworld_getMap()) {
        return;
    }
    s32 position[3] = { spot->position[0], spot->position[1], spot->position[2] };
    Cube* cube = cubeList_GetCubeAtPosition_s32(position);
    if (cube == nullptr) {
        return;
    }
    for (Prop* prop = cube->prop2Ptr; prop < cube->prop2Ptr + cube->prop2Cnt; prop++) {
        if (!prop->isActorProp && !prop->isModelProp &&
            IsPickupSprite(prop->spriteProp.spriteId + SPRITE_ASSET_OFFSET) &&
            prop->spriteProp.position_x == spot->position[0] && prop->spriteProp.position_y == spot->position[1] &&
            prop->spriteProp.position_z == spot->position[2]) {
            prop->spriteProp.isNotFeatherEggOrNote = false;
        }
    }
}

static void RegisterSpots_Init() {
    COND_VB_SHOULD(VB_DRAW_ACTOR_MODEL, EVENT_PRIORITY_NORMAL, IS_RANDO, {
        Actor* actor = marker_getActor(va_arg(args, ActorMarker*));
        Gfx** gfx = va_arg(args, Gfx**);
        Mtx** mtx = va_arg(args, Mtx**);
        const RandoCheckId check = GetCheckOf(actor);
        if (IsPlaced(check) && !ItemQueue::IsEligible(check)) {
            const RandoItemId item = GetShownItem(check);
            if (!LooksTheSame(item, StaticData::Checks[check].randoItemId) && CanDrawItem(item)) {
                DrawItem(item, actor, gfx, mtx);
                *should = false;
            }
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterSpots_Init, { "IS_RANDO" });

} // namespace Rando
