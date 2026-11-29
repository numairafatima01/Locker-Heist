// =====================================================================
//  heist.cpp  -  Implementation file of THE LOCKER HEIST
//  Every function declared in heist.h is defined here.
//  Each function has a short comment (2 lines) above it.
// =====================================================================
#define _CRT_SECURE_NO_WARNINGS   // lets Visual Studio accept localtime()

#include "heist.h"
#include <fstream>
#include <cstdlib>
#include <ctime>

// =====================================================================
//  STRUCTS
// =====================================================================

// Default constructor makes an empty (unfilled) tile.
// A blank space means "no letter yet".
Tile::Tile() : tileLetter(' '), filled(false) {}

// Constructor that sets the letter and the filled flag directly.
// Used when we build a tile from the player's typed word.
Tile::Tile(char letter, bool isFilled) : tileLetter(letter), filled(isFilled) {}

// Two tiles are equal when their letters are equal.
// We utilize this to compare typed letters with the clue.txt letters.
bool operator==(const Tile& a, const Tile& b) {
    return a.tileLetter == b.tileLetter;
}

// Prints a tile like [A] or [ ] when it is empty.
// Used by the Scrabble board display.
ostream& operator<<(ostream& out, const Tile& t) {
    out << "[" << (t.filled ? t.tileLetter : ' ') << "]";
    return out;
}

// Reads a single letter from the stream into the tile.
// The tile becomes filled after a successful read.
istream& operator>>(istream& in, Tile& t) {
    char letter;
    if (in >> letter) {
        t.tileLetter = letter;
        t.filled = true;
    }
    return in;
}

// Default clue holds a '?' letter at position 0.
// It means "this person has no clue" (e.g. the Detective).
Clue::Clue() : clueLetter('?'), cluePosition(0), clueRow(WORD_2) {}

// Builds a clue from a letter, a board position and a row.
// This is the data that travels to the Scrabble board.
Clue::Clue(char letter, int position, WordRow row) : clueLetter(letter), cluePosition(position), clueRow(row) {}

// Two clues are equal if letter, position and row all match.
// Overloaded so clue letters can be compared directly.
bool operator==(const Clue& a, const Clue& b) {
    return a.clueLetter == b.clueLetter && a.cluePosition == b.cluePosition && a.clueRow == b.clueRow;
}

// Default location is empty and not searched yet.
// The real values are filled when locations.txt is read.
Location::Location() : locName(""), letterClueLoc('?'), boardPosLoc(0), locRow(WORD_1), locSearchFlag(false) {}

// Prints a location as: name (letter, position).
// Useful for debugging and for showing a clue again.
ostream& operator<<(ostream& out, const Location& loc) {
    out << loc.locName << " (letter " << loc.letterClueLoc << ", position " << loc.boardPosLoc << ")";
    return out;
}

// Reads name, letter and position of a location from a stream.
// Friend function: it can reach the members directly.
istream& operator>>(istream& in, Location& loc) {
    in >> loc.locName >> loc.letterClueLoc >> loc.boardPosLoc;
    return in;
}
