// ==========================================================================
//  heist.h
//  THE LOCKER HEIST - A detective game built with OOP principles
//  CL1004 Object Oriented Programming - Fall 2026
//
//  This header only declares things (enums, structs, exceptions, template,
//  classes). All the function bodies are written in heist.cpp and the game
//  is started from main.cpp.
// ==========================================================================

#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <string>
using namespace std;

// GameEngine is declared here so that Character can make it a friend class.
class GameEngine;


// ==========================================================================
//  ENUMERATIONS
//  Enums give readable names to fixed choices instead of magic numbers.
// ==========================================================================

// Tells us in which state the player is at the moment.
enum class GameState
{
    Menu,
    Playing,
    Won,
    Lost,
    Exit
};

// Options of the main menu. The numbers match what the player types.
enum class MenuChoice
{
    NewGame = 1,
    ViewScoreBoard = 2,
    About = 3,
    Rules = 4,
    Exit = 5
};

// Tells whether a letter belongs to the first word or the second word.
enum class WordRow
{
    Word1,
    Word2
};


// ==========================================================================
//  EXCEPTION CLASSES
//  One base class and many small derived classes. All of them are thrown
//  inside the game and are caught in main().
// ==========================================================================

// Base class of every exception of this game.
class GameException
{
protected:
    string message;
    bool fatal;

public:
    GameException(const string& text, bool isFatal = false)
    {
        message = "Game Error: " + text;
        fatal = isFatal;
    }

    virtual ~GameException()
    {
    }

    string getMessage() const
    {
        return message;
    }

    // A fatal exception means the game cannot continue (for example input closed).
    bool isFatal() const
    {
        return fatal;
    }
};

// Thrown when the player types something that is not allowed.
class InvalidInputException : public GameException
{
public:
    InvalidInputException(const string& text) : GameException(text)
    {
    }
};

// Thrown when a text file is missing or its content is damaged.
class FileException : public GameException
{
public:
    FileException(const string& text) : GameException(text)
    {
    }
};

// Thrown when a tile is added to a rack which has no free space.
class RackFullException : public GameException
{
public:
    RackFullException(const string& text) : GameException(text)
    {
    }
};

// Thrown when a tile is removed from a rack which has no tiles.
class RackEmptyException : public GameException
{
public:
    RackEmptyException(const string& text) : GameException(text)
    {
    }
};

// Thrown when a board position or an array index is outside its range.
class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(const string& text) : GameException(text)
    {
    }
};

// Thrown when we try to place a letter on a slot which is already filled.
class SlotFilledException : public GameException
{
public:
    SlotFilledException(const string& text) : GameException(text)
    {
    }
};

// Thrown when the letter does not match the expected letter of that position.
class InvalidLetterException : public GameException
{
public:
    InvalidLetterException(const string& text) : GameException(text)
    {
    }
};

// Thrown when the player wants to form a word but the row is not complete.
class WordNotCompleteException : public GameException
{
public:
    WordNotCompleteException(const string& text) : GameException(text)
    {
    }
};

// Thrown when the player types a wrong word.
class InvalidWordException : public GameException
{
public:
    InvalidWordException(const string& text) : GameException(text)
    {
    }
};

// Thrown when a person refuses the interview (credibility is too low).
class InterviewLockedException : public GameException
{
public:
    InterviewLockedException(const string& text) : GameException(text)
    {
    }
};

// Thrown when an accusation is wrong or is made without enough proof.
class AccusationException : public GameException
{
public:
    AccusationException(const string& text) : GameException(text)
    {
    }
};

// Thrown when the keyboard input stream is closed. The game must stop then.
class InputClosedException : public GameException
{
public:
    InputClosedException() : GameException("Input was closed, the game will stop.", true)
    {
    }
};


// ==========================================================================
//  STRUCTURES
//  Structs are used to group related data together so that we can pass and
//  reuse it easily in many classes.
// ==========================================================================

// One square of the Scrabble board (or one tile of a rack).
struct Tile
{
    char tileLetter;
    bool filled;

    Tile();
    Tile(char letter, bool isFilled);

    friend ostream& operator<<(ostream& out, const Tile& tile);
    friend istream& operator>>(istream& in, Tile& tile);
};

// A clue is a letter with its position. It carries data from a Location or
// a Character towards the Scrabble board.
struct Clue
{
    char clueLetter;
    int cluePosition;
    WordRow clueRow;

    Clue();
    Clue(char letter, int position, WordRow row);
};

// One of the seven places of the cottage.
struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;

    Location();
    Location(const string& name, char letter, int position);

    friend ostream& operator<<(ostream& out, const Location& location);
    friend istream& operator>>(istream& in, Location& location);
};

// Equality operators used to compare letters that come from clue.txt.
bool operator==(const Tile& first, const Tile& second);
bool operator==(const Clue& first, const Clue& second);
bool operator!=(const Clue& first, const Clue& second);


// ==========================================================================
//  SMALL HELPER FUNCTIONS (text and file work)
//  We do not use the STL, so these are our own simple versions.
// ==========================================================================

string trimText(const string& text);
string toUpperText(const string& text);
char toUpperChar(char letter);
string underscoresToSpaces(const string& text);
string numberToText(int value);
int convertToInt(const string& text, bool& ok);
int splitLine(const string& line, char separator, string parts[], int maxParts);
int readFileLines(const string& fileName, string lines[], int maxLines);
string getTodayDate();


// ==========================================================================
//  TEMPLATE CLASS: DynamicArray<T>
//  A generic array which owns heap memory. Cottage, Scrabble and TileRack
//  use it instead of raw new/delete code.
// ==========================================================================

template <typename T>
class DynamicArray
{
private:
    T* data;
    int capacity;

public:
    // Empty array with no memory.
    DynamicArray()
    {
        data = nullptr;
        capacity = 0;
    }

    // Array of the given size. Every element gets its default value.
    explicit DynamicArray(int size)
    {
        data = nullptr;
        capacity = 0;

        if (size > 0)
        {
            data = new T[size]();
            capacity = size;
        }
    }

    // Copy constructor makes a deep copy (new memory, same values).
    DynamicArray(const DynamicArray<T>& other)
    {
        capacity = other.capacity;
        data = nullptr;

        if (capacity > 0)
        {
            data = new T[capacity];

            for (int i = 0; i < capacity; i++)
            {
                data[i] = other.data[i];
            }
        }
    }

    // Assignment operator also makes a deep copy.
    DynamicArray<T>& operator=(const DynamicArray<T>& other)
    {
        if (this == &other)
        {
            return *this;
        }

        delete[] data;
        data = nullptr;
        capacity = other.capacity;

        if (capacity > 0)
        {
            data = new T[capacity];

            for (int i = 0; i < capacity; i++)
            {
                data[i] = other.data[i];
            }
        }

        return *this;
    }

    // Destructor gives the memory back.
    ~DynamicArray()
    {
        delete[] data;
    }

    // Access with range checking. A wrong index throws an exception.
    T& operator[](int index)
    {
        if (index < 0 || index >= capacity)
        {
            throw InvalidPositionException("Array index " + numberToText(index) + " is out of range.");
        }

        return data[index];
    }

    const T& operator[](int index) const
    {
        if (index < 0 || index >= capacity)
        {
            throw InvalidPositionException("Array index " + numberToText(index) + " is out of range.");
        }

        return data[index];
    }

    int getCapacity() const
    {
        return capacity;
    }
};


// ==========================================================================
//  TILE RACK
//  The detective keeps collected letters in racks.
// ==========================================================================

class TileRack
{
private:
    DynamicArray<Tile> tiles;
    DynamicArray<int> positions;
    int tileCount;
    int rackCapacity;

    // ---- Old raw DMA version (kept as comment, replaced by DynamicArray) ----
    // Tile* tiles;
    // int* positions;

    // Helper of operator+ : copies the tiles of another rack in board order.
    void appendInPositionOrder(const TileRack& source);

public:
    TileRack();
    explicit TileRack(int capacity);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    void addTile(char letter, int position);
    Tile removeTile(int index);
    bool isFull() const;
    bool isEmpty() const;
    int getCount() const;
    int getCapacity() const;
    char getLetterAt(int index) const;
    int getPositionAt(int index) const;
    string getLetters() const;
    void display() const;

    // Merges two racks into one clue and puts a space between them.
    TileRack operator+(const TileRack& other) const;
};


// ==========================================================================
//  COTTAGE
//  Holds the seven locations. Cottage has an aggregation relation with the
//  array of Location structs.
// ==========================================================================

class Cottage
{
private:
    DynamicArray<Location> locations;
    int locationCount;

    // ---- Old raw DMA version (kept as comment, replaced by DynamicArray) ----
    // Location* locations;

public:
    static const int TOTAL_LOCATIONS = 7;

    Cottage();
    explicit Cottage(int count);
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    void setLocation(int index, const string& name, char letter, int boardPosition);
    int getLocationCount() const;
    string getLocationName(int index) const;
    bool isSearched(int index) const;
    Clue getClue(int index) const;
    Clue searchLocation(int index);
    void displayLocations() const;
};


// ==========================================================================
//  SCRABBLE
//  The board has two rows. Row 1 has 7 slots (Word 1) and row 2 has 8
//  slots (Word 2). It is a jagged structure built with DynamicArray.
// ==========================================================================

class Scrabble
{
private:
    DynamicArray<Tile> rowOne;
    DynamicArray<Tile> rowTwo;
    string targetWordOne;
    string targetWordTwo;
    bool wordOneSolved;
    bool wordTwoSolved;

    // ---- Old raw DMA version (jagged array, kept as comment) ----
    // Tile** rows;

    DynamicArray<Tile>& getRow(WordRow row);
    const DynamicArray<Tile>& getRow(WordRow row) const;
    string getTarget(WordRow row) const;
    int getRowSize(WordRow row) const;

public:
    static const int ROW_ONE_SIZE = 7;
    static const int ROW_TWO_SIZE = 8;

    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void loadTargetWords(const string& wordOne, const string& wordTwo);
    void placeLetter(const Clue& clue);
    bool isRowComplete(WordRow row) const;
    bool isSolved(WordRow row) const;
    bool bothSolved() const;
    string getBoardWord(WordRow row) const;
    bool verifyWord(WordRow row, const string& typedWord);
    void displayBoard() const;

    friend ostream& operator<<(ostream& out, const Scrabble& scrabble);
    friend istream& operator>>(istream& in, Scrabble& scrabble);
};


// ==========================================================================
//  CHARACTER HIERARCHY
//
//  Character (abstract)
//    +-- Victim
//    +-- Detective
//    +-- Suspect (abstract)
//          +-- BusinessRelations --- Partner, PA
//          +-- HouseHelp ----------- Cook, Guard, Servant
//          +-- CloseRelations ------ Child, PA
//
//  PA inherits from both BusinessRelations and CloseRelations. That makes a
//  diamond, which is solved by virtual inheritance of Suspect.
// ==========================================================================

// Abstract base class of all people in the game.
class Character
{
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewed;

public:
    Character();
    Character(const string& name, const string& role, const string& nation);
    virtual ~Character();

    // Every derived class must write its own display function.
    virtual void display(ostream& out) const = 0;

    // Minimum credibility needed to interview this person.
    virtual int requiredCredibility() const;

    // Letter and position that this person gives in an interview.
    virtual Clue getClue() const;

    // Only the Suspect branch of the hierarchy answers true.
    virtual bool isSuspect() const;

    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool getIsCulprit() const;
    bool hasBeenInterviewed() const;

    friend ostream& operator<<(ostream& out, const Character& person);
    friend istream& operator>>(istream& in, Character& person);

    // The game engine is allowed to change culprit and interview flags.
    friend class GameEngine;
};

// The business owner. He is interviewed but he is not a suspect.
class Victim : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Victim(const string& name, const string& role, const string& nation, char letter, int position);
    void display(ostream& out) const override;
    int requiredCredibility() const override;
    Clue getClue() const override;
};

// The player. Stores credibility, turns and the racks of collected letters.
class Detective : public Character
{
private:
    int credibility;
    int turns;
    TileRack wordOneRack;
    TileRack wordTwoRack;

public:
    Detective();
    Detective(const string& name, const string& nation, int startCredibility);
    ~Detective();

    void display(ostream& out) const override;
    int getCredibility() const;
    int getTurns() const;
    void reduceCredibility(int amount);
    void incrementTurns();
    void collectClue(const Clue& clue);
    const TileRack& getWordOneRack() const;
    const TileRack& getWordTwoRack() const;
};

// Parent of all seven suspects. Still abstract because display is not written here.
class Suspect : public Character
{
public:
    Suspect(const string& name, const string& role, const string& nation);
    bool isSuspect() const override;
    virtual string getCategory() const = 0;
};

// Suspects who are linked with the owner's business. Suspect is a virtual base.
class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations(const string& name, const string& role, const string& nation);
    string getCategory() const override;
};

// Suspects who live or work in the house.
class HouseHelp : public Suspect
{
public:
    HouseHelp(const string& name, const string& role, const string& nation);
    string getCategory() const override;
};

// Suspects who are family. Suspect is a virtual base here too.
class CloseRelations : virtual public Suspect
{
public:
    CloseRelations(const string& name, const string& role, const string& nation);
    string getCategory() const override;
};

// Business partner 1 or 2.
class Partner : public BusinessRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Partner(const string& name, const string& role, const string& nation, char letter, int position);
    void display(ostream& out) const override;
    int requiredCredibility() const override;
    Clue getClue() const override;
};

// Personal assistant. This class creates the diamond problem.
class PA : public BusinessRelations, public CloseRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    PA(const string& name, const string& role, const string& nation, char letter, int position);
    void display(ostream& out) const override;
    int requiredCredibility() const override;
    Clue getClue() const override;
    string getCategory() const override;
};

class Cook : public HouseHelp
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Cook(const string& name, const string& role, const string& nation, char letter, int position);
    void display(ostream& out) const override;
    Clue getClue() const override;
};

class Guard : public HouseHelp
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Guard(const string& name, const string& role, const string& nation, char letter, int position);
    void display(ostream& out) const override;
    Clue getClue() const override;
};

class Servant : public HouseHelp
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Servant(const string& name, const string& role, const string& nation, char letter, int position);
    void display(ostream& out) const override;
    Clue getClue() const override;
};

// The teenage child of the owner.
class Child : public CloseRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Child(const string& name, const string& role, const string& nation, char letter, int position);
    void display(ostream& out) const override;
    int requiredCredibility() const override;
    Clue getClue() const override;
};


// ==========================================================================
//  GAME RULES  (reads rules.txt)
// ==========================================================================

class GameRules
{
private:
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    string winCondition;
    string loseCondition;

public:
    static const int DEFAULT_MAX_TURNS = 25;
    static const int DEFAULT_CREDIBILITY = 100;
    static const int DEFAULT_TURN_PENALTY = 5;
    static const int DEFAULT_WORD_PENALTY = 10;

    GameRules();
    void setDefaults();
    bool loadFromFile(const string& fileName);
    void display() const;

    int getMaxTurns() const;
    int getStartingCredibility() const;
    int getWrongTurnPenalty() const;
    int getWrongWordPenalty() const;
};


// ==========================================================================
//  SCORE BOARD  (reads and appends leader/scoreBoard.txt)
// ==========================================================================

class ScoreBoard
{
private:
    string fileName;

public:
    ScoreBoard(const string& file);
    void addScore(const string& detectiveName, const string& result, int credibility,
                  int turnsLeft, const string& culprit);
    void displayScores() const;
};


// ==========================================================================
//  USER INTERFACE HELPERS
//  Box drawing, clearing the screen and safe keyboard input.
// ==========================================================================

class UserInterface
{
private:
    static const int BOX_WIDTH = 64;

    static const char* const TOP_LEFT;
    static const char* const TOP_RIGHT;
    static const char* const BOTTOM_LEFT;
    static const char* const BOTTOM_RIGHT;
    static const char* const HORIZONTAL;
    static const char* const VERTICAL;
    static const char* const MIDDLE_LEFT;
    static const char* const MIDDLE_RIGHT;

    static string repeatText(const string& piece, int times);

public:
    static void prepareConsole();
    static void clearScreen();
    static void pauseScreen();

    static void boxTop();
    static void boxMiddle();
    static void boxBottom();
    static void boxLine(const string& text);
    static void boxCenter(const string& text);

    static string readLine(const string& prompt);
    static int readNumber(const string& prompt, int low, int high);
    static bool readYesNo(const string& prompt);
};


// ==========================================================================
//  GAME ENGINE  (Singleton)
//  Runs the whole game. It owns Detective, Cottage, Scrabble and a TileRack
//  (composition) and only uses the ScoreBoard (association).
// ==========================================================================

class GameEngine
{
private:
    static const int SUSPECT_COUNT = 7;
    static const int PEOPLE_COUNT = 8;
    static const int MAX_FILE_LINES = 30;

    static GameEngine* instance;

    // Composition: these objects live and die with the engine.
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack clueRack;
    GameRules rules;

    // Association: the score board is created outside and only used here.
    ScoreBoard* scoreBoard;

    // All eight people of the party (victim and seven suspects).
    Character** people;
    int peopleCount;

    GameState state;
    string culpritRole;
    string culpritName;
    bool culpritRevealed;

    // Raw text read from the data files, kept until the game world is built.
    string rawClues[SUSPECT_COUNT][3];
    string rawLocations[SUSPECT_COUNT][9];
    string rawCharacters[PEOPLE_COUNT][12];

    // The constructor is private so only one engine can exist.
    GameEngine(ScoreBoard* board);
    GameEngine(const GameEngine& other) = delete;
    GameEngine& operator=(const GameEngine& other) = delete;
    ~GameEngine();

    // File reading
    void readClueFile();
    void readLocationsFile();
    void readCharactersFile();

    // Building the game world
    Character* createCharacter(const string& role, const string& name, const string& nation,
                               char letter, int position);
    void buildWorld(int culpritIndex);
    void clearPeople();
    string askDetectiveName();

    // Menus
    void showMainMenu() const;
    void handleMainChoice(MenuChoice choice);
    void showAbout() const;
    void showStatus() const;
    void showGameMenu() const;
    void showCharacterMenu() const;

    // Game actions
    void playOneTurn();
    void visitLocation();
    void interviewPerson();
    void formWord();
    void accuseSuspect();
    void quitGame();
    void revealCulprit();
    void penalize(int amount);

    // Game flow
    void startNewGame();
    void checkEndConditions();
    void finishGame();

public:
    static GameEngine* getInstance(ScoreBoard* board);
    static void destroyInstance();

    void showWelcome() const;
    bool runStep();
};

#endif
