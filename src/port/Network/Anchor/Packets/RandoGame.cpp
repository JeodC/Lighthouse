#include "port/Network/Anchor/Anchor.h"
#include <nlohmann/json.hpp>
#include <libultraship/libultraship.h>
#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

#include "port/Rando/Rando.h"
#include "port/UI/Notification.h"

/**
 * REQUEST_RANDO_GAME / RANDO_GAME
 *
 * A player in a randomizer room who doesn't have its game asks the owner for it: the seed, the options and what every
 * check holds. The owner answers while playing the room's file, and sends the game to the whole room once that file
 * loads, for anyone who asked earlier. A new file a player then starts with Enable Rando on is that game.
 */

void Anchor::SendPacket_RequestRandoGame() {
    nlohmann::json payload;
    payload["type"] = REQUEST_RANDO_GAME;
    payload["targetClientId"] = roomState.ownerClientId;
    payload["quiet"] = true;

    SendJsonToRemote(payload);
}

// To one player, or to the whole room for targetClientId 0. The file select also loads the file under its cursor.
void Anchor::SendPacket_RandoGame(uint32_t targetClientId) {
    if (!IsSaveLoaded() || !IS_RANDO || ownClientId != roomState.ownerClientId ||
        (int32_t)RANDO_SEED != roomState.seed) {
        return;
    }

    const RandoSaveData& rando = *Rando::SaveData();
    std::vector<int32_t> items;
    for (const RandoSaveCheck& check : rando.randoSaveChecks) {
        items.push_back(check.randoItemId);
    }
    nlohmann::json payload;
    payload["type"] = RANDO_GAME;
    if (targetClientId != 0) {
        payload["targetClientId"] = targetClientId;
    }
    payload["quiet"] = true;
    payload["seed"] = rando.seed;
    payload["options"] = std::vector<int32_t>(std::begin(rando.randoSaveOptions), std::end(rando.randoSaveOptions));
    // In the check table's order, which a client of this version shares.
    payload["items"] = items;

    SendJsonToRemote(payload);
}

void Anchor::HandlePacket_RequestRandoGame(nlohmann::json& payload) {
    SendPacket_RandoGame(payload.value("clientId", 0u));
}

void Anchor::HandlePacket_RandoGame(nlohmann::json& payload) {
    const auto options = payload.at("options").get<std::vector<int32_t>>();
    const auto items = payload.at("items").get<std::vector<int32_t>>();
    const std::string seed = Rando::NormalizeSeed(payload.at("seed").get<std::string>());
    if (seed.empty() || options.size() != RO_MAX || items.size() != RC_MAX) {
        return;
    }

    RandoSaveData game = {};
    seed.copy(game.seed, sizeof(game.seed) - 1);
    std::copy(options.begin(), options.end(), game.randoSaveOptions);
    for (size_t id = 0; id < items.size(); id++) {
        if (items[id] < RI_UNKNOWN || items[id] >= RI_MAX) {
            return;
        }
        game.randoSaveChecks[id].randoItemId = (RandoItemId)items[id];
    }
    // Only the game the room is set to, and once.
    const uint32_t hash = Rando::GetPlacementHash(game);
    if (ownClientId == roomState.ownerClientId || (int32_t)hash != roomState.seed || hash == Rando::GetRoomGameHash()) {
        return;
    }
    Rando::SetRoomGame(&game);
    // A player in a file is told when they start a new one.
    if (!IsSaveLoaded()) {
        Notification::Emit({
            .message = "A new randomizer file will use this room's seed",
        });
    }
}
