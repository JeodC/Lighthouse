/*
 *  The logic state and its sweep: what's reachable with a set of items, found
 *  by collecting regions, events and reachable items until nothing changes.
 *  This only works while no rule turns false from owning more.
 *
 *  A jigsaw picture asks for its cost plus the costs of the pictures before it
 *  in the lair's order (MiscBehavior/Spending.cpp), and Mumbo asks the same
 *  way for his transformations (5, 15, 30, 50 and 75 tokens). He casts a
 *  transformation the player owns, in that transformation's skull, once he has
 *  been paid there.
 *
 *  std::shuffle's order differs between standard libraries, and a seed has to
 *  place the same everywhere. Shuffle stands in for it.
 *
 *  With Between Molehills, the moves and the molehills that teach them form a
 *  separate pool. It's filled first, owning everything else, and the rest is
 *  filled around it.
 */

#include "Logic.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "port/Rando/Rando.h"
#include "port/Rando/StaticData/StaticData.h"

namespace Rando {
namespace Logic {
constexpr uint32_t kFillAttempts = 20;

struct Picture {
    level_e levelId;
    RandoEventId board;
    int16_t cost;
};

static constexpr Picture kPictures[] = {
    { LEVEL_1_MUMBOS_MOUNTAIN, RA_PUZZLE_BOARD_MUMBOS_MOUNTAIN, 1 },
    { LEVEL_2_TREASURE_TROVE_COVE, RA_PUZZLE_BOARD_TREASURE_TROVE_COVE, 2 },
    { LEVEL_3_CLANKERS_CAVERN, RA_PUZZLE_BOARD_CLANKERS_CAVERN, 5 },
    { LEVEL_4_BUBBLEGLOOP_SWAMP, RA_PUZZLE_BOARD_BUBBLEGLOOP_SWAMP, 7 },
    { LEVEL_5_FREEZEEZY_PEAK, RA_PUZZLE_BOARD_FREEZEEZY_PEAK, 8 },
    { LEVEL_7_GOBIS_VALLEY, RA_PUZZLE_BOARD_GOBIS_VALLEY, 9 },
    { LEVEL_A_MAD_MONSTER_MANSION, RA_PUZZLE_BOARD_MAD_MONSTER_MANSION, 10 },
    { LEVEL_9_RUSTY_BUCKET_BAY, RA_PUZZLE_BOARD_RUSTY_BUCKET_BAY, 12 },
    { LEVEL_8_CLICK_CLOCK_WOOD, RA_PUZZLE_BOARD_CLICK_CLOCK_WOOD, 15 },
    { LEVEL_6_LAIR, RA_PUZZLE_BOARD_GRUNTILDA, 25 },
};

struct Hut {
    transformation_e transId;
    RandoRegionId skull;
    int16_t cost;
};

static constexpr Hut kHuts[] = {
    { TRANSFORM_2_TERMITE, RR_MUMBOS_MOUNTAIN_INTERIOR_MUMBOS_SKULL, 5 },
    { TRANSFORM_5_CROC, RR_BUBBLEGLOOP_SWAMP_INTERIOR_MUMBOS_SKULL, 10 },
    { TRANSFORM_4_WALRUS, RR_FREEZEEZY_PEAK_INTERIOR_MUMBOS_SKULL, 15 },
    { TRANSFORM_3_PUMPKIN, RR_MAD_MONSTER_MANSION_INTERIOR_MUMBOS_SKULL, 20 },
    { TRANSFORM_6_BEE, RR_CLICK_CLOCK_WOOD_SPRING_INTERIOR_MUMBOS_SKULL, 25 },
};

bool CanBreakObject(const State& state, RandoEventId objectType) {
    switch (objectType) {
        case RA_BREAK_OBJECT_BOULDER:
        case RA_BREAK_OBJECT_GNAWTYS_BOULDER:
            return CAN_USE_ABILITY(ABILITY_0_BARGE) || CAN_USE_ABILITY(ABILITY_6_EGGS) ||
                   CAN_USE_ABILITY(ABILITY_2_BEAK_BUSTER) || CAN_USE_ABILITY(ABILITY_12_WONDERWING);
        case RA_BREAK_OBJECT_BRICK_WALL:
        case RA_BREAK_OBJECT_CELLAR_CASK:
        case RA_BREAK_OBJECT_WOODEN_DOOR:
            return CAN_USE_ABILITY(ABILITY_0_BARGE) || CAN_USE_ABILITY(ABILITY_12_WONDERWING) ||
                   CAN_USE_ABILITY(ABILITY_B_RATATAT_RAP) || CAN_USE_ABILITY(ABILITY_6_EGGS);
        case RA_BREAK_OBJECT_GRATE:
            return CAN_USE_ABILITY(ABILITY_6_EGGS) || CAN_USE_ABILITY(ABILITY_B_RATATAT_RAP);
        case RA_BREAK_OBJECT_ICE_BALL:
            return CAN_USE_ABILITY(ABILITY_0_BARGE) || CAN_USE_ABILITY(ABILITY_2_BEAK_BUSTER) ||
                   CAN_USE_ABILITY(ABILITY_6_EGGS) || CAN_USE_ABILITY(ABILITY_B_RATATAT_RAP) ||
                   CAN_USE_ABILITY(ABILITY_12_WONDERWING);
        case RA_BREAK_OBJECT_IRON_GATE:
            return CAN_USE_ABILITY(ABILITY_0_BARGE) || CAN_USE_ABILITY(ABILITY_12_WONDERWING) ||
                   CAN_USE_ABILITY(ABILITY_B_RATATAT_RAP);
        case RA_BREAK_OBJECT_WEB:
            return CAN_USE_ABILITY(ABILITY_6_EGGS);
        case RA_BREAK_OBJECT_WINDOWS:
            return CAN_USE_ABILITY(ABILITY_6_EGGS) || CAN_USE_ABILITY(ABILITY_12_WONDERWING) ||
                   CAN_USE_ABILITY(ABILITY_B_RATATAT_RAP);
        default:
            return false;
    }
}

bool CanKillEnemy(const State& state, enum actor_e enemyType) {
    switch (enemyType) {
        case ACTOR_124_SIR_SLUSH:
            return CAN_USE_ABILITY(ABILITY_1_BEAK_BOMB) && CAN_USE_ABILITY(ABILITY_9_FLIGHT);
        case ACTOR_29B_ZUBBA:
            return CAN_USE_ABILITY(ABILITY_0_BARGE) || CAN_USE_ABILITY(ABILITY_12_WONDERWING) ||
                   CAN_USE_ABILITY(ABILITY_B_RATATAT_RAP);
        default:
            return false;
    }
}

bool CanOpenWorld(const State& state, enum level_e levelId) {
    int32_t jiggies = 0;
    for (const Picture& picture : kPictures) {
        jiggies += picture.cost;
        if (picture.levelId == levelId) {
            return state.jiggies >= jiggies && state.events[picture.board];
        }
    }
    return false;
}

bool CanUseTransformation(const State& state, enum transformation_e transId) {
    for (const Hut& hut : kHuts) {
        if (hut.transId == transId) {
            return state.transformations[transId] && state.regions[hut.skull] && CAN_PAY_MUMBO(transId);
        }
    }
    return false;
}

int32_t GetTokenTotal(int32_t price) {
    int32_t tokens = 0;
    for (const Hut& hut : kHuts) {
        tokens += hut.cost;
        if (hut.cost == price) {
            return tokens;
        }
    }
    return price;
}

int32_t GetTransformationCost(enum transformation_e transId) {
    for (const Hut& hut : kHuts) {
        if (hut.transId == transId) {
            return GetTokenTotal(hut.cost);
        }
    }
    return 0;
}

void Shuffle(std::vector<RandoItemId>& items, std::mt19937& random) {
    for (size_t i = items.size(); i > 1; i--) {
        std::swap(items[i - 1], items[random() % i]);
    }
}

State GetStartState(const RandoSaveData& rando) {
    State state;
    state.abilities = (uint32_t)rando.randoSaveOptions[RO_STARTING_ABILITIES];
    state.abilities.set(ABILITY_A_HOLD_A_JUMP_HIGHER);
    state.abilities.set(ABILITY_13_1ST_NOTEDOOR);
    return state;
}

void Collect(State& state, RandoItemId randoItemId) {
    const StaticData::RandoStaticItem& item = StaticData::Items[randoItemId];
    switch (item.randoItemType) {
        case RITYPE_ABILITY:
            state.abilities.set(item.param);
            for (const auto& [lesson, other] : kTaughtWith) {
                if (lesson == item.param) {
                    state.abilities.set(other);
                }
            }
            break;
        case RITYPE_JIGGY:
            state.jiggies++;
            break;
        case RITYPE_JINJO:
            state.jinjos[item.levelId]++;
            break;
        case RITYPE_MUMBO_TOKEN:
            state.tokens++;
            break;
        case RITYPE_MUSIC_NOTE:
            state.notes++;
            break;
        case RITYPE_TRANSFORMATION:
            state.transformations.set(item.param);
            break;
        default:
            break;
    }
}

std::bitset<RC_MAX> Sweep(State& state, const Placement& placement, const std::bitset<RC_MAX>& counted) {
    std::bitset<RC_MAX> reached;
    std::bitset<RR_MAX> finished;
    state.regions.set(kStartRegion);
    for (bool changed = true; changed;) {
        changed = false;
        for (int32_t id = RR_UNKNOWN + 1; id < RR_MAX; id++) {
            if (!state.regions[id] || finished[id]) {
                continue;
            }
            const Region& region = Regions[id];
            bool isFinished = true;
            for (const ConnectionRule& connection : region.connections) {
                if (state.regions[connection.randoRegionId]) {
                    continue;
                }
                if (connection.rule(state)) {
                    state.regions.set(connection.randoRegionId);
                    changed = true;
                } else {
                    isFinished = false;
                }
            }
            for (const EventRule& event : region.events) {
                if (state.events[event.randoEventId]) {
                    continue;
                }
                if (event.rule(state)) {
                    state.events.set(event.randoEventId);
                    changed = true;
                } else {
                    isFinished = false;
                }
            }
            for (const CheckRule& check : region.checks) {
                if (reached[check.randoCheckId]) {
                    continue;
                }
                if (check.rule(state)) {
                    reached.set(check.randoCheckId);
                    if (counted[check.randoCheckId] && placement[check.randoCheckId] != RI_UNKNOWN) {
                        Collect(state, placement[check.randoCheckId]);
                    }
                    changed = true;
                } else {
                    isFinished = false;
                }
            }
            finished[id] = isFinished;
        }
    }
    return reached;
}

std::bitset<RC_MAX> GetStartChecks(const RandoSaveData& rando, enum level_e levelId) {
    State state = GetStartState(rando);
    Placement placement{};
    std::bitset<RC_MAX> inLevel;
    for (int32_t id = RC_UNKNOWN + 1; id < RC_MAX; id++) {
        const RandoItemId held = rando.randoSaveChecks[id].randoItemId;
        placement[id] = held != RI_UNKNOWN ? held : StaticData::Checks[id].randoItemId;
        inLevel[id] = StaticData::Checks[id].levelId == levelId;
    }
    return Sweep(state, placement, inLevel) & inLevel;
}

State GetReceivedState(const RandoSaveData& rando) {
    State state = GetStartState(rando);
    for (int32_t id = RC_UNKNOWN + 1; id < RC_MAX; id++) {
        const RandoSaveCheck& check = rando.randoSaveChecks[id];
        if (check.randoItemId != RI_UNKNOWN && check.received) {
            Collect(state, check.randoItemId);
        }
    }
    return state;
}

std::bitset<RC_MAX> GetChecksInLogic(const RandoSaveData& rando) {
    State state = GetReceivedState(rando);
    Placement placement{};
    std::bitset<RC_MAX> counted;
    for (int32_t id = RC_UNKNOWN + 1; id < RC_MAX; id++) {
        if (rando.randoSaveChecks[id].randoItemId == RI_UNKNOWN) {
            placement[id] = StaticData::Checks[id].randoItemId;
            counted.set(id);
        }
    }
    return Sweep(state, placement, counted);
}

void Generate(RandoSaveData* rando) {
    std::vector<RandoCheckId> checkPool;
    std::vector<RandoItemId> itemPool;
    GeneratePools(*rando, checkPool, itemPool);
    std::vector<RandoCheckId> molehills;
    std::vector<RandoItemId> moves;
    if (rando->randoSaveOptions[RO_SHUFFLE_MOLEHILLS] == RO_MOLEHILLS_BETWEEN_MOLEHILLS) {
        const auto firstMolehill = std::stable_partition(checkPool.begin(), checkPool.end(), [](RandoCheckId check) {
            return StaticData::Checks[check].randoCheckType != RCTYPE_MOLEHILL;
        });
        molehills.assign(firstMolehill, checkPool.end());
        checkPool.erase(firstMolehill, checkPool.end());
        const auto firstMove = std::stable_partition(itemPool.begin(), itemPool.end(), [](RandoItemId item) {
            return StaticData::Items[item].randoItemType != RITYPE_ABILITY;
        });
        moves.assign(firstMove, itemPool.end());
        itemPool.erase(firstMove, itemPool.end());
    }

    Placement vanilla{};
    for (int32_t id = RC_UNKNOWN + 1; id < RC_MAX; id++) {
        vanilla[id] = StaticData::Checks[id].randoItemId;
    }
    Placement placement = vanilla;
    if (rando->randoSaveOptions[RO_LOGIC] == RO_LOGIC_NO_LOGIC) {
        std::mt19937 random(Hash(rando->seed));
        ApplyNoLogic(molehills, moves, placement, random);
        ApplyNoLogic(checkPool, itemPool, placement, random);
    } else {
        const State start = GetStartState(*rando);
        State owningTheRest = start;
        for (const RandoItemId item : itemPool) {
            Collect(owningTheRest, item);
        }
        bool placed = false;
        for (uint32_t attempt = 0; attempt < kFillAttempts && !placed; attempt++) {
            std::mt19937 random(Hash(rando->seed) + attempt);
            placement = vanilla;
            for (const RandoCheckId check : checkPool) {
                placement[check] = RI_UNKNOWN;
            }
            placed = (molehills.empty() || ApplyGlitchlessLogic(owningTheRest, molehills, moves, placement, random)) &&
                     ApplyGlitchlessLogic(start, checkPool, itemPool, placement, random);
        }
        if (!placed) {
            throw std::runtime_error("The items couldn't be placed. Try another seed.");
        }
    }
    for (int32_t id = RC_UNKNOWN + 1; id < RC_MAX; id++) {
        const bool isPlaced = StaticData::IsPlacedBy(rando->randoSaveOptions, (RandoCheckId)id);
        rando->randoSaveChecks[id].randoItemId = isPlaced ? placement[id] : RI_UNKNOWN;
    }
}

} // namespace Logic

} // namespace Rando
