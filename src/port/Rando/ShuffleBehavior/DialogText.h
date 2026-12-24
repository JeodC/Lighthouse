#ifndef RANDO_DIALOG_TEXT_H
#define RANDO_DIALOG_TEXT_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "port/Enhancements/Events/Hooks/Events.h"

namespace Rando {
constexpr char kBottlesSpeaks = (char)0x83;
constexpr char kCheatoSpeaks = (char)0xCF;
constexpr char kMumboSpeaks = (char)0x84;
constexpr char kCodeWord = 0x08; // one of the words the line before it shows for its ~

struct DialogLine {
    char command; // a speaker, or what the box does next
    std::string text;
};

// Text a character speaks, not a command to the box (gc/dialog.c's loadDialogStrings).
inline bool IsSpoken(const DialogLine& line) {
    return (uint8_t)line.command >= 0x20;
}

// A dialog asset's lines: the bottom box's, then the top box's.
using DialogLines = std::array<std::vector<DialogLine>, 2>;

DialogLines ParseDialog(const char* dialog);
// A line is cut to the 254 bytes its length byte can count.
std::string MakeDialog(const DialogLines& lines);
// One line from one speaker in the bottom box.
std::string MakeSpokenDialog(char speaker, const std::string& line);
// Gives the game a dialog in place of the one it loaded, for an OnDialogLoaded listener. "" keeps the game's.
void UseDialog(OnDialogLoaded* event, const std::string& dialog);

} // namespace Rando

#endif // RANDO_DIALOG_TEXT_H
