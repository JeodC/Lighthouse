/*
 *  UseDialog keeps every dialog it hands the game. A language switch loads the
 *  open dialog again while its box still reads the first one
 *  (Localization/Relocalize.cpp).
 */

#include "DialogText.h"

#include <algorithm>
#include <cctype>
#include <unordered_set>

#include <spdlog/fmt/fmt.h>
#include "port/Rando/StaticData/StaticData.h"

namespace Rando {
constexpr char kCloseBox = 0x04;

std::string NameItem(RandoItemId randoItemId) {
    const StaticData::RandoStaticItem& item = StaticData::Items[randoItemId];
    std::string name = fmt::format("{}{}{}", item.article, *item.article ? " " : "", item.name);
    const size_t world = name.find(" - ");
    if (world != std::string::npos) {
        name.replace(world, 3, " for ");
    }
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return (char)std::toupper(c); });
    return name;
}

std::string MakeSpokenDialog(char speaker, const std::string& line) {
    std::string dialog;
    dialog += { 2, speaker, (char)(line.size() + 1) };
    dialog += line;
    dialog += { '\0', kCloseBox, 1, '\0' };
    dialog += { 1, kCloseBox, 1, '\0' };
    return dialog;
}

static std::unordered_set<std::string> sDialogs;

void UseDialog(OnDialogLoaded* event, const std::string& dialog) {
    if (dialog.empty()) {
        return;
    }
    event->result = (char*)sDialogs.insert(dialog).first->data();
    event->Event.Cancelled = true;
}

} // namespace Rando
