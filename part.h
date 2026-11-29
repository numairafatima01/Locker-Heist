// =====================================================================
//  heist.h  -  Header file of THE LOCKER HEIST
//  CL1004 Object Oriented Programming - Semester Project (BCS 3, Fall 26)
//  This file only DECLARES things (interface). The definitions live in
//  heist.cpp and the driver (main) lives in main.cpp.
// =====================================================================
#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <string>
using namespace std;

// =====================================================================
//  ENUMERATIONS
//  Enums give readable names to fixed sets of values, so we utilize
//  them instead of "magic numbers" like 0, 1, 2 in the game logic.
// =====================================================================

// WordRow tells us which of the two Scrabble rows a letter belongs to.
// WORD_1 is built from locations (7 letters), WORD_2 from people (8 letters).
enum WordRow { WORD_1 = 0, WORD_2 = 1 };

// GameState stores where the player currently is inside the program.
// We utilize it to decide which menu the engine must show next.
enum GameState { GAME_MENU, GAME_PLAYING, GAME_WON, GAME_LOST, GAME_EXIT };

// MenuChoice names the five options of the Main Menu.
// Utilizing an enum makes the switch statement easy to read.
enum MenuChoice { MENU_NEW_GAME = 1, MENU_SCOREBOARD, MENU_ABOUT, MENU_RULES, MENU_EXIT };

// =====================================================================
//  STRUCTURES
//  Structs are used to improve code reusability: one small data carrier
//  can be utilized by many classes (Cottage, Scrabble, TileRack...).
// =====================================================================

// Tile is one slot of the Scrabble board / one letter in a rack.
// "filled" tells us whether a letter has been placed in that slot.
struct Tile {
    char tileLetter;
    bool filled;
    Tile();
    Tile(char letter, bool isFilled);
    friend bool operator==(const Tile& a, const Tile& b);
    friend ostream& operator<<(ostream& out, const Tile& t);
    friend istream& operator>>(istream& in, Tile& t);
};

// Clue is a carrier: it moves one letter + its board position from a
// Location or a Character to the Scrabble board and the TileRack.
struct Clue {
    char clueLetter;
    int cluePosition;
    WordRow clueRow;
    Clue();
    Clue(char letter, int position, WordRow row);
    friend bool operator==(const Clue& a, const Clue& b);
};

// Location describes one of the seven rooms of the cottage (Word 1).
// locSearchFlag remembers whether the detective already searched it.
struct Location {
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;
    Location();
    friend ostream& operator<<(ostream& out, const Location& loc);
    friend istream& operator>>(istream& in, Location& loc);
};
