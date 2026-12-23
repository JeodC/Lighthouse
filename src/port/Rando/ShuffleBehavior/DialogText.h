#ifndef RANDO_DIALOG_TEXT_H
#define RANDO_DIALOG_TEXT_H

#include <string>

#include "port/Enhancements/Events/Hooks/Events.h"
#include "port/Rando/Types.h"

namespace Rando {

// The randomizer's lines. {} is the item, as NameItem gives it.
constexpr const char* kBottlesLessonLine = "THIS MOLEHILL HAD {} IN IT. IT'S YOURS!";
constexpr const char* kBottlesRefresherLine = "YOU'VE ALREADY HAD {} FROM THIS MOLEHILL.";

// Speakers (gc/zoombox.h's portraits, from 0x80 up in a dialog).
constexpr char kBottlesSpeaks = (char)0x83;

std::string NameItem(RandoItemId randoItemId);
std::string MakeSpokenDialog(char speaker, const std::string& line);
// Gives the game a dialog in place of the one it loaded, for an OnDialogLoaded listener. "" keeps the game's.
void UseDialog(OnDialogLoaded* event, const std::string& dialog);

} // namespace Rando

#endif // RANDO_DIALOG_TEXT_H
