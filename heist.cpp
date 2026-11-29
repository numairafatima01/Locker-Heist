// ==========================================================================
//  heist.cpp
//  THE LOCKER HEIST - function definitions of everything declared in heist.h
// ==========================================================================

#define _CRT_SECURE_NO_WARNINGS

#include "heist.h"
#include <fstream>
#include <cstdlib>
#include <ctime>

// On Windows we need windows.h for SetConsoleOutputCP, which switches the
// console to UTF-8 so that the box characters are drawn correctly.
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif


// ==========================================================================
//  SMALL HELPER FUNCTIONS
// ==========================================================================

// Tells if a character is a space, tab or line ending.
static bool isWhiteSpace(char letter)
{
    if (letter == ' ')
    {
        return true;
    }

    if (letter == '\t')
    {
        return true;
    }

    if (letter == '\r')
    {
        return true;
    }

    if (letter == '\n')
    {
        return true;
    }

    return false;
}

// Removes spaces and line endings from both sides of a text.
string trimText(const string& text)
{
    int start = 0;
    int end = (int)text.length() - 1;

    while (start <= end && isWhiteSpace(text[start]))
    {
        start++;
    }

    while (end >= start && isWhiteSpace(text[end]))
    {
        end--;
    }

    if (start > end)
    {
        return "";
    }

    return text.substr(start, end - start + 1);
}

// Changes one small letter into a capital letter.
char toUpperChar(char letter)
{
    if (letter >= 'a' && letter <= 'z')
    {
        return (char)(letter - 'a' + 'A');
    }

    return letter;
}

// Changes a whole text into capital letters.
string toUpperText(const string& text)
{
    string result = text;

    for (int i = 0; i < (int)result.length(); i++)
    {
        result[i] = toUpperChar(result[i]);
    }

    return result;
}

// Replaces every underscore with a space. Example: Bedroom_1 becomes Bedroom 1.
string underscoresToSpaces(const string& text)
{
    string result = text;

    for (int i = 0; i < (int)result.length(); i++)
    {
        if (result[i] == '_')
        {
            result[i] = ' ';
        }
    }

    return result;
}

// Converts a number into text (we do not use to_string).
string numberToText(int value)
{
    if (value == 0)
    {
        return "0";
    }

    bool negative = false;

    if (value < 0)
    {
        negative = true;
        value = -value;
    }

    string digits = "";

    while (value > 0)
    {
        char digit = (char)('0' + (value % 10));
        digits = digit + digits;
        value = value / 10;
    }

    if (negative)
    {
        digits = "-" + digits;
    }

    return digits;
}

// Converts text into a number. The flag "ok" tells if the text was a valid number.
int convertToInt(const string& text, bool& ok)
{
    ok = false;
    string clean = trimText(text);

    if (clean.length() == 0)
    {
        return 0;
    }

    int index = 0;
    bool negative = false;

    if (clean[0] == '-')
    {
        negative = true;
        index = 1;
    }

    if (index >= (int)clean.length())
    {
        return 0;
    }

    int value = 0;

    while (index < (int)clean.length())
    {
        if (clean[index] < '0' || clean[index] > '9')
        {
            return 0;
        }

        value = value * 10 + (clean[index] - '0');

        // Very big numbers are not needed in this game.
        if (value > 100000)
        {
            return 0;
        }

        index++;
    }

    ok = true;

    if (negative)
    {
        value = -value;
    }

    return value;
}

// Breaks one line at every separator character (like | or =).
// It returns how many fields were found. Only maxParts fields are stored.
int splitLine(const string& line, char separator, string parts[], int maxParts)
{
    int count = 0;
    string current = "";

    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == separator)
        {
            if (count < maxParts)
            {
                parts[count] = trimText(current);
            }

            count++;
            current = "";
        }
        else
        {
            current = current + line[i];
        }
    }

    if (count < maxParts)
    {
        parts[count] = trimText(current);
    }

    count++;
    return count;
}

// Looks for a data file in the current folder first. If it is not there, it
// also tries up to three parent folders (useful when the program runs from
// a Debug or build folder). If nothing is found, the plain name is returned.
static string findDataFile(const string& fileName)
{
    string prefixes[4] = { "", "../", "../../", "../../../" };

    for (int i = 0; i < 4; i++)
    {
        string path = prefixes[i] + fileName;
        ifstream test(path.c_str());

        if (test.is_open())
        {
            return path;
        }
    }

    return fileName;
}

// Reads all non-empty lines of a file into the array. A missing or empty
// file (or a file with too many lines) is treated as corrupted.
int readFileLines(const string& fileName, string lines[], int maxLines)
{
    ifstream file(findDataFile(fileName).c_str());

    if (!file.is_open())
    {
        throw FileException("File not found: " + fileName + " (keep it in the folder from which the program runs)");
    }

    int count = 0;
    string line;

    while (getline(file, line))
    {
        line = trimText(line);

        if (line.length() == 0)
        {
            continue;
        }

        if (count >= maxLines)
        {
            throw FileException("File is corrupted (too many lines): " + fileName);
        }

        lines[count] = line;
        count++;
    }

    if (count == 0)
    {
        throw FileException("File is empty or corrupted: " + fileName);
    }

    return count;
}

// Gives today's date in dd-mm-yy format.
string getTodayDate()
{
    time_t now = time(0);
    tm* localTime = localtime(&now);

    char buffer[16];
    strftime(buffer, sizeof(buffer), "%d-%m-%y", localTime);

    return string(buffer);
}


// ==========================================================================
//  STRUCTURES: Tile, Clue, Location
// ==========================================================================

// Empty tile with no letter.
Tile::Tile()
{
    tileLetter = ' ';
    filled = false;
}

// Tile with a given letter.
Tile::Tile(char letter, bool isFilled)
{
    tileLetter = letter;
    filled = isFilled;
}

// Prints a tile as [A] or [ ].
ostream& operator<<(ostream& out, const Tile& tile)
{
    if (tile.filled)
    {
        out << "[" << tile.tileLetter << "]";
    }
    else
    {
        out << "[ ]";
    }

    return out;
}

// Reads one letter from the keyboard into a tile.
istream& operator>>(istream& in, Tile& tile)
{
    char letter;
    in >> letter;

    if (in)
    {
        tile.tileLetter = toUpperChar(letter);
        tile.filled = true;
    }

    return in;
}

Clue::Clue()
{
    clueLetter = ' ';
    cluePosition = 0;
    clueRow = WordRow::Word1;
}

Clue::Clue(char letter, int position, WordRow row)
{
    clueLetter = letter;
    cluePosition = position;
    clueRow = row;
}

Location::Location()
{
    locName = "";
    letterClueLoc = ' ';
    boardPosLoc = 0;
    locRow = WordRow::Word1;
    locSearchFlag = false;
}

Location::Location(const string& name, char letter, int position)
{
    locName = name;
    letterClueLoc = letter;
    boardPosLoc = position;
    locRow = WordRow::Word1;
    locSearchFlag = false;
}

// Prints a location with its search status.
ostream& operator<<(ostream& out, const Location& location)
{
    out << location.locName;

    if (location.locSearchFlag)
    {
        out << " - Searched";
    }
    else
    {
        out << " - NOT Searched";
    }

    return out;
}

// Reads name, letter and position of a location from the keyboard.
istream& operator>>(istream& in, Location& location)
{
    in >> location.locName;
    in >> location.letterClueLoc;
    in >> location.boardPosLoc;
    return in;
}

// Two tiles are equal when they show the same letter.
bool operator==(const Tile& first, const Tile& second)
{
    return first.tileLetter == second.tileLetter;
}

// Two clues are equal when letter, position and row are all the same.
bool operator==(const Clue& first, const Clue& second)
{
    if (first.clueLetter != second.clueLetter)
    {
        return false;
    }

    if (first.cluePosition != second.cluePosition)
    {
        return false;
    }

    if (first.clueRow != second.clueRow)
    {
        return false;
    }

    return true;
}

bool operator!=(const Clue& first, const Clue& second)
{
    return !(first == second);
}


// ==========================================================================
//  TILE RACK
// ==========================================================================

// Rack with no space (used before a real rack is assigned).
TileRack::TileRack() : tiles(0), positions(0)
{
    tileCount = 0;
    rackCapacity = 0;
}

// Rack that can store "capacity" tiles.
TileRack::TileRack(int capacity) : tiles(capacity), positions(capacity)
{
    tileCount = 0;
    rackCapacity = capacity;
}

// Copy constructor. The DynamicArray members make deep copies by themselves.
TileRack::TileRack(const TileRack& other) : tiles(other.tiles), positions(other.positions)
{
    tileCount = other.tileCount;
    rackCapacity = other.rackCapacity;
}

// Assignment operator, also a deep copy.
TileRack& TileRack::operator=(const TileRack& other)
{
    if (this != &other)
    {
        tiles = other.tiles;
        positions = other.positions;
        tileCount = other.tileCount;
        rackCapacity = other.rackCapacity;
    }

    return *this;
}

// Nothing to delete by hand because DynamicArray frees its own memory.
TileRack::~TileRack()
{
}

/*  ---- Old raw DMA version of TileRack (replaced by DynamicArray) ----

TileRack::TileRack(int capacity)
{
    tiles = new Tile[capacity];
    positions = new int[capacity];
    tileCount = 0;
    rackCapacity = capacity;
}

TileRack::TileRack(const TileRack& other)
{
    rackCapacity = other.rackCapacity;
    tileCount = other.tileCount;
    tiles = new Tile[rackCapacity];
    positions = new int[rackCapacity];

    for (int i = 0; i < rackCapacity; i++)
    {
        tiles[i] = other.tiles[i];
        positions[i] = other.positions[i];
    }
}

TileRack::~TileRack()
{
    delete[] tiles;
    delete[] positions;
}
*/

// Adds a letter and its board position. A full rack throws an exception.
void TileRack::addTile(char letter, int position)
{
    if (tileCount >= rackCapacity)
    {
        throw RackFullException("The rack is full, no more letters can be stored.");
    }

    tiles[tileCount] = Tile(letter, true);
    positions[tileCount] = position;
    tileCount++;
}

// Removes the tile at the given index and shifts the others to the left.
Tile TileRack::removeTile(int index)
{
    if (tileCount == 0)
    {
        throw RackEmptyException("The rack is empty, there is nothing to remove.");
    }

    if (index < 0 || index >= tileCount)
    {
        throw InvalidPositionException("There is no tile at index " + numberToText(index) + ".");
    }

    Tile removed = tiles[index];

    for (int i = index; i < tileCount - 1; i++)
    {
        tiles[i] = tiles[i + 1];
        positions[i] = positions[i + 1];
    }

    tileCount--;
    return removed;
}

bool TileRack::isFull() const
{
    return tileCount >= rackCapacity;
}

bool TileRack::isEmpty() const
{
    return tileCount == 0;
}

int TileRack::getCount() const
{
    return tileCount;
}

int TileRack::getCapacity() const
{
    return rackCapacity;
}

// Gives the letter stored at an index of the rack.
char TileRack::getLetterAt(int index) const
{
    if (index < 0 || index >= tileCount)
    {
        throw InvalidPositionException("There is no tile at index " + numberToText(index) + ".");
    }

    return tiles[index].tileLetter;
}

// Gives the board position of the letter stored at an index of the rack.
int TileRack::getPositionAt(int index) const
{
    if (index < 0 || index >= tileCount)
    {
        throw InvalidPositionException("There is no tile at index " + numberToText(index) + ".");
    }

    return positions[index];
}

// Joins all letters of the rack into one text.
string TileRack::getLetters() const
{
    string result = "";

    for (int i = 0; i < tileCount; i++)
    {
        result = result + tiles[i].tileLetter;
    }

    return result;
}

// Shows every letter with its board position, like [A@3] [P@1].
void TileRack::display() const
{
    if (tileCount == 0)
    {
        cout << "(empty)";
        return;
    }

    for (int i = 0; i < tileCount; i++)
    {
        cout << "[" << tiles[i].tileLetter << "@" << positions[i] << "] ";
    }
}

// Copies the tiles of another rack, sorted by their board position.
void TileRack::appendInPositionOrder(const TileRack& source)
{
    for (int wanted = 1; wanted <= source.rackCapacity; wanted++)
    {
        for (int i = 0; i < source.tileCount; i++)
        {
            if (source.positions[i] == wanted)
            {
                addTile(source.tiles[i].tileLetter, tileCount + 1);
            }
        }
    }
}

// Merges two racks into one new rack with a space between them.
// The result is used as the final clue (for example: LOOTERS HERITAGE).
TileRack TileRack::operator+(const TileRack& other) const
{
    TileRack merged(rackCapacity + other.rackCapacity + 1);

    merged.appendInPositionOrder(*this);
    merged.addTile(' ', merged.tileCount + 1);
    merged.appendInPositionOrder(other);

    return merged;
}


// ==========================================================================
//  COTTAGE
// ==========================================================================

// Cottage with no locations yet.
Cottage::Cottage() : locations(0)
{
    locationCount = 0;
}

// Cottage with space for "count" locations.
Cottage::Cottage(int count) : locations(count)
{
    locationCount = count;
}

// Copy constructor (deep copy through DynamicArray).
Cottage::Cottage(const Cottage& other) : locations(other.locations)
{
    locationCount = other.locationCount;
}

// Assignment operator (deep copy).
Cottage& Cottage::operator=(const Cottage& other)
{
    if (this != &other)
    {
        locations = other.locations;
        locationCount = other.locationCount;
    }

    return *this;
}

// DynamicArray deletes the locations, so nothing is written here.
Cottage::~Cottage()
{
}

/*  ---- Old raw DMA version of Cottage (replaced by DynamicArray<Location>) ----

Cottage::Cottage(int count)
{
    locationCount = count;
    locations = new Location[locationCount];
}

Cottage::Cottage(const Cottage& other)
{
    locationCount = other.locationCount;
    locations = new Location[locationCount];

    for (int i = 0; i < locationCount; i++)
    {
        locations[i] = other.locations[i];
    }
}

Cottage& Cottage::operator=(const Cottage& other)
{
    if (this != &other)
    {
        delete[] locations;
        locationCount = other.locationCount;
        locations = new Location[locationCount];

        for (int i = 0; i < locationCount; i++)
        {
            locations[i] = other.locations[i];
        }
    }

    return *this;
}

Cottage::~Cottage()
{
    delete[] locations;
}
*/

// Fills one location of the cottage with its data.
void Cottage::setLocation(int index, const string& name, char letter, int boardPosition)
{
    if (index < 0 || index >= locationCount)
    {
        throw InvalidPositionException("There is no location number " + numberToText(index + 1) + ".");
    }

    locations[index] = Location(name, letter, boardPosition);
}

int Cottage::getLocationCount() const
{
    return locationCount;
}

string Cottage::getLocationName(int index) const
{
    if (index < 0 || index >= locationCount)
    {
        throw InvalidPositionException("There is no location number " + numberToText(index + 1) + ".");
    }

    return locations[index].locName;
}

// Tells if the detective has already searched this location.
bool Cottage::isSearched(int index) const
{
    if (index < 0 || index >= locationCount)
    {
        throw InvalidPositionException("There is no location number " + numberToText(index + 1) + ".");
    }

    return locations[index].locSearchFlag;
}

// Gives the clue of a location without changing the search flag.
Clue Cottage::getClue(int index) const
{
    if (index < 0 || index >= locationCount)
    {
        throw InvalidPositionException("There is no location number " + numberToText(index + 1) + ".");
    }

    return Clue(locations[index].letterClueLoc, locations[index].boardPosLoc, locations[index].locRow);
}

// Searches a location: marks it as searched and returns its clue.
Clue Cottage::searchLocation(int index)
{
    Clue clue = getClue(index);
    locations[index].locSearchFlag = true;
    return clue;
}

// Prints the location menu with the search status of each place.
void Cottage::displayLocations() const
{
    UserInterface::boxTop();
    UserInterface::boxCenter("LOCATION MENU");
    UserInterface::boxMiddle();

    for (int i = 0; i < locationCount; i++)
    {
        string status;

        if (locations[i].locSearchFlag)
        {
            status = "Searched";
        }
        else
        {
            status = "NOT Searched";
        }

        UserInterface::boxLine("[" + numberToText(i + 1) + "] " + locations[i].locName + " - " + status);
    }

    UserInterface::boxBottom();
}


// ==========================================================================
//  SCRABBLE
// ==========================================================================

// Empty board with 7 slots in row one and 8 slots in row two.
Scrabble::Scrabble() : rowOne(ROW_ONE_SIZE), rowTwo(ROW_TWO_SIZE)
{
    targetWordOne = "";
    targetWordTwo = "";
    wordOneSolved = false;
    wordTwoSolved = false;
}

// Copy constructor (deep copy of both rows).
Scrabble::Scrabble(const Scrabble& other) : rowOne(other.rowOne), rowTwo(other.rowTwo)
{
    targetWordOne = other.targetWordOne;
    targetWordTwo = other.targetWordTwo;
    wordOneSolved = other.wordOneSolved;
    wordTwoSolved = other.wordTwoSolved;
}

// Assignment operator (deep copy of both rows).
Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if (this != &other)
    {
        rowOne = other.rowOne;
        rowTwo = other.rowTwo;
        targetWordOne = other.targetWordOne;
        targetWordTwo = other.targetWordTwo;
        wordOneSolved = other.wordOneSolved;
        wordTwoSolved = other.wordTwoSolved;
    }

    return *this;
}

Scrabble::~Scrabble()
{
}

/*  ---- Old raw DMA version of Scrabble (jagged array, replaced by DynamicArray<Tile>) ----

Scrabble::Scrabble()
{
    rows = new Tile*[2];
    rows[0] = new Tile[ROW_ONE_SIZE];
    rows[1] = new Tile[ROW_TWO_SIZE];
}

Scrabble::Scrabble(const Scrabble& other)
{
    rows = new Tile*[2];
    rows[0] = new Tile[ROW_ONE_SIZE];
    rows[1] = new Tile[ROW_TWO_SIZE];

    for (int i = 0; i < ROW_ONE_SIZE; i++)
    {
        rows[0][i] = other.rows[0][i];
    }

    for (int i = 0; i < ROW_TWO_SIZE; i++)
    {
        rows[1][i] = other.rows[1][i];
    }
}

Scrabble::~Scrabble()
{
    delete[] rows[0];
    delete[] rows[1];
    delete[] rows;
}
*/

// Gives the row (as a changeable array) for Word 1 or Word 2.
DynamicArray<Tile>& Scrabble::getRow(WordRow row)
{
    if (row == WordRow::Word1)
    {
        return rowOne;
    }

    return rowTwo;
}

// Same as above but for read-only use.
const DynamicArray<Tile>& Scrabble::getRow(WordRow row) const
{
    if (row == WordRow::Word1)
    {
        return rowOne;
    }

    return rowTwo;
}

string Scrabble::getTarget(WordRow row) const
{
    if (row == WordRow::Word1)
    {
        return targetWordOne;
    }

    return targetWordTwo;
}

int Scrabble::getRowSize(WordRow row) const
{
    if (row == WordRow::Word1)
    {
        return ROW_ONE_SIZE;
    }

    return ROW_TWO_SIZE;
}

// Stores the two correct words (read from clue.txt). Their length must be 7 and 8.
void Scrabble::loadTargetWords(const string& wordOne, const string& wordTwo)
{
    if ((int)wordOne.length() != ROW_ONE_SIZE)
    {
        throw InvalidWordException("Word 1 must have exactly 7 letters.");
    }

    if ((int)wordTwo.length() != ROW_TWO_SIZE)
    {
        throw InvalidWordException("Word 2 must have exactly 8 letters.");
    }

    targetWordOne = toUpperText(wordOne);
    targetWordTwo = toUpperText(wordTwo);
}

// Places a letter on the board at its position. It checks the position,
// the letter and whether the slot is already filled.
void Scrabble::placeLetter(const Clue& clue)
{
    int size = getRowSize(clue.clueRow);

    // Check 1: position must be inside the row
    if (clue.cluePosition < 1 || clue.cluePosition > size)
    {
        throw InvalidPositionException("Position " + numberToText(clue.cluePosition) + " does not exist on this row.");
    }

    // Check 2: the letter must be the expected letter of that position
    string target = getTarget(clue.clueRow);

    if ((int)target.length() != size)
    {
        throw InvalidWordException("The target words are not loaded yet.");
    }

    Clue expected(target[clue.cluePosition - 1], clue.cluePosition, clue.clueRow);

    if (clue != expected)
    {
        throw InvalidLetterException("Letter " + string(1, clue.clueLetter) + " does not belong at position "
                                     + numberToText(clue.cluePosition) + ".");
    }

    // Check 3: the slot must be empty
    DynamicArray<Tile>& row = getRow(clue.clueRow);

    if (row[clue.cluePosition - 1].filled)
    {
        throw SlotFilledException("Position " + numberToText(clue.cluePosition) + " is already filled.");
    }

    row[clue.cluePosition - 1] = Tile(clue.clueLetter, true);
}

// A row is complete when all of its slots are filled.
bool Scrabble::isRowComplete(WordRow row) const
{
    const DynamicArray<Tile>& tilesOfRow = getRow(row);
    int size = getRowSize(row);

    for (int i = 0; i < size; i++)
    {
        if (!tilesOfRow[i].filled)
        {
            return false;
        }
    }

    return true;
}

bool Scrabble::isSolved(WordRow row) const
{
    if (row == WordRow::Word1)
    {
        return wordOneSolved;
    }

    return wordTwoSolved;
}

bool Scrabble::bothSolved() const
{
    return wordOneSolved && wordTwoSolved;
}

// Reads the letters of a row from the board. Empty slots are shown as '_'.
string Scrabble::getBoardWord(WordRow row) const
{
    const DynamicArray<Tile>& tilesOfRow = getRow(row);
    int size = getRowSize(row);
    string word = "";

    for (int i = 0; i < size; i++)
    {
        if (tilesOfRow[i].filled)
        {
            word = word + tilesOfRow[i].tileLetter;
        }
        else
        {
            word = word + '_';
        }
    }

    return word;
}

// Checks the word typed by the detective. Returns true and marks the row
// as solved when the word is correct.
bool Scrabble::verifyWord(WordRow row, const string& typedWord)
{
    if (!isRowComplete(row))
    {
        throw WordNotCompleteException("This row is not complete yet. Collect all its letters first.");
    }

    if (typedWord != getTarget(row))
    {
        return false;
    }

    if (row == WordRow::Word1)
    {
        wordOneSolved = true;
    }
    else
    {
        wordTwoSolved = true;
    }

    return true;
}

void Scrabble::displayBoard() const
{
    cout << *this;
}

// Prints both rows of the board.
ostream& operator<<(ostream& out, const Scrabble& scrabble)
{
    out << "Scrabble Board:\n";

    out << " Word 1: ";
    for (int i = 0; i < Scrabble::ROW_ONE_SIZE; i++)
    {
        out << scrabble.rowOne[i] << " ";
    }

    if (scrabble.wordOneSolved)
    {
        out << " SOLVED";
    }
    else if (scrabble.isRowComplete(WordRow::Word1))
    {
        out << " COMPLETE";
    }

    out << "\n Word 2: ";
    for (int i = 0; i < Scrabble::ROW_TWO_SIZE; i++)
    {
        out << scrabble.rowTwo[i] << " ";
    }

    if (scrabble.wordTwoSolved)
    {
        out << " SOLVED";
    }
    else if (scrabble.isRowComplete(WordRow::Word2))
    {
        out << " COMPLETE";
    }

    out << "\n";
    return out;
}

// Reads the two target words from the keyboard.
istream& operator>>(istream& in, Scrabble& scrabble)
{
    string wordOne;
    string wordTwo;

    in >> wordOne >> wordTwo;

    if (in)
    {
        scrabble.loadTargetWords(wordOne, wordTwo);
    }

    return in;
}


// ==========================================================================
//  CHARACTER (abstract base class)
// ==========================================================================

Character::Character()
{
    characterName = "";
    characterRole = "";
    nationality = "";
    isCulprit = false;
    interviewed = false;
}

Character::Character(const string& name, const string& role, const string& nation)
{
    characterName = name;
    characterRole = role;
    nationality = nation;
    isCulprit = false;
    interviewed = false;
}

// Virtual destructor so that deleting through a Character pointer is safe.
Character::~Character()
{
}

// Most people have no minimum credibility.
int Character::requiredCredibility() const
{
    return 0;
}

// Default clue is empty. Victim and suspects override this.
Clue Character::getClue() const
{
    return Clue(' ', 0, WordRow::Word2);
}

bool Character::isSuspect() const
{
    return false;
}

string Character::getName() const
{
    return characterName;
}

string Character::getRole() const
{
    return characterRole;
}

string Character::getNationality() const
{
    return nationality;
}

bool Character::getIsCulprit() const
{
    return isCulprit;
}

bool Character::hasBeenInterviewed() const
{
    return interviewed;
}

// Printing a Character calls the display function of the real object (polymorphism).
ostream& operator<<(ostream& out, const Character& person)
{
    person.display(out);
    return out;
}

// Reads name, role and nationality of a person from the keyboard.
istream& operator>>(istream& in, Character& person)
{
    in >> person.characterName;
    in >> person.characterRole;
    in >> person.nationality;
    return in;
}


// ==========================================================================
//  VICTIM
// ==========================================================================

Victim::Victim(const string& name, const string& role, const string& nation, char letter, int position)
    : Character(name, role, nation)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

void Victim::display(ostream& out) const
{
    out << characterName << " (Victim, " << nationality << " business owner)";
}

// The victim talks only to a very trusted detective.
int Victim::requiredCredibility() const
{
    return 80;
}

Clue Victim::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}


// ==========================================================================
//  DETECTIVE
// ==========================================================================

Detective::Detective() : Character("", "Detective", "")
{
    credibility = 0;
    turns = 0;
}

// Creates a fresh detective with two racks (7 and 8 tiles).
Detective::Detective(const string& name, const string& nation, int startCredibility)
    : Character(name, "Detective", nation), wordOneRack(Scrabble::ROW_ONE_SIZE), wordTwoRack(Scrabble::ROW_TWO_SIZE)
{
    credibility = startCredibility;
    turns = 0;
}

Detective::~Detective()
{
}

void Detective::display(ostream& out) const
{
    out << characterName << " (Detective) - Credibility: " << credibility << ", Turns used: " << turns;
}

int Detective::getCredibility() const
{
    return credibility;
}

int Detective::getTurns() const
{
    return turns;
}

// Lowers credibility but never below zero.
void Detective::reduceCredibility(int amount)
{
    credibility = credibility - amount;

    if (credibility < 0)
    {
        credibility = 0;
    }
}

// The game engine calls this. The detective only stores the count.
void Detective::incrementTurns()
{
    turns++;
}

// Puts the collected letter in the rack of its word.
void Detective::collectClue(const Clue& clue)
{
    if (clue.clueRow == WordRow::Word1)
    {
        wordOneRack.addTile(clue.clueLetter, clue.cluePosition);
    }
    else
    {
        wordTwoRack.addTile(clue.clueLetter, clue.cluePosition);
    }
}

const TileRack& Detective::getWordOneRack() const
{
    return wordOneRack;
}

const TileRack& Detective::getWordTwoRack() const
{
    return wordTwoRack;
}


// ==========================================================================
//  SUSPECT AND ITS CATEGORY CLASSES
// ==========================================================================

Suspect::Suspect(const string& name, const string& role, const string& nation)
    : Character(name, role, nation)
{
}

bool Suspect::isSuspect() const
{
    return true;
}

BusinessRelations::BusinessRelations(const string& name, const string& role, const string& nation)
    : Suspect(name, role, nation)
{
}

string BusinessRelations::getCategory() const
{
    return "Business Relation";
}

HouseHelp::HouseHelp(const string& name, const string& role, const string& nation)
    : Suspect(name, role, nation)
{
}

string HouseHelp::getCategory() const
{
    return "House Help";
}

CloseRelations::CloseRelations(const string& name, const string& role, const string& nation)
    : Suspect(name, role, nation)
{
}

string CloseRelations::getCategory() const
{
    return "Close Relation";
}


// ==========================================================================
//  PARTNER
// ==========================================================================

// Suspect is a virtual base, so the most derived class must construct it directly.
Partner::Partner(const string& name, const string& role, const string& nation, char letter, int position)
    : Suspect(name, role, nation), BusinessRelations(name, role, nation)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

void Partner::display(ostream& out) const
{
    out << characterName << " (" << characterRole << ", " << nationality << " business partner)";
}

int Partner::requiredCredibility() const
{
    return 50;
}

Clue Partner::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}


// ==========================================================================
//  PA  (diamond inheritance)
// ==========================================================================

PA::PA(const string& name, const string& role, const string& nation, char letter, int position)
    : Suspect(name, role, nation), BusinessRelations(name, role, nation), CloseRelations(name, role, nation)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

void PA::display(ostream& out) const
{
    out << characterName << " (PA, " << nationality << " right hand of the owner)";
}

int PA::requiredCredibility() const
{
    return 35;
}

Clue PA::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

// Both parents have their own getCategory, so PA must decide which one to use.
string PA::getCategory() const
{
    return "Business Relation and Close Relation";
}


// ==========================================================================
//  HOUSE HELP: COOK, GUARD, SERVANT
// ==========================================================================

Cook::Cook(const string& name, const string& role, const string& nation, char letter, int position)
    : HouseHelp(name, role, nation)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

void Cook::display(ostream& out) const
{
    out << characterName << " (Cook, " << nationality << ")";
}

Clue Cook::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

Guard::Guard(const string& name, const string& role, const string& nation, char letter, int position)
    : HouseHelp(name, role, nation)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

void Guard::display(ostream& out) const
{
    out << characterName << " (Guard, " << nationality << ")";
}

Clue Guard::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

Servant::Servant(const string& name, const string& role, const string& nation, char letter, int position)
    : HouseHelp(name, role, nation)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

void Servant::display(ostream& out) const
{
    out << characterName << " (Servant, " << nationality << ")";
}

Clue Servant::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}


// ==========================================================================
//  CHILD
// ==========================================================================

Child::Child(const string& name, const string& role, const string& nation, char letter, int position)
    : Suspect(name, role, nation), CloseRelations(name, role, nation)
{
    clueRowChar = WordRow::Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

void Child::display(ostream& out) const
{
    out << characterName << " (Child, " << nationality << " teenager)";
}

// The panicked child talks only if the detective is quite credible.
int Child::requiredCredibility() const
{
    return 75;
}

Clue Child::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}


// ==========================================================================
//  GAME RULES
// ==========================================================================

GameRules::GameRules()
{
    setDefaults();
}

// Puts the default rules (used when rules.txt is missing or corrupted).
void GameRules::setDefaults()
{
    maxTurns = DEFAULT_MAX_TURNS;
    startingCredibility = DEFAULT_CREDIBILITY;
    wrongTurnPenalty = DEFAULT_TURN_PENALTY;
    wrongWordPenalty = DEFAULT_WORD_PENALTY;
    winCondition = "Accuse Correct Culprit";
    loseCondition = "Credibility Is Zero Or Turns Exhausted";
}

// Reads rules.txt. If anything is wrong the defaults are used and false is returned.
bool GameRules::loadFromFile(const string& fileName)
{
    setDefaults();

    try
    {
        string lines[20];
        int count = readFileLines(fileName, lines, 20);

        int newMaxTurns = maxTurns;
        int newCredibility = startingCredibility;
        int newTurnPenalty = wrongTurnPenalty;
        int newWordPenalty = wrongWordPenalty;
        string newWin = winCondition;
        string newLose = loseCondition;

        for (int i = 0; i < count; i++)
        {
            string parts[2];
            int found = splitLine(lines[i], '=', parts, 2);

            if (found != 2)
            {
                throw FileException("rules.txt has a damaged line.");
            }

            string key = parts[0];
            string value = parts[1];
            bool ok = false;
            int number = convertToInt(value, ok);

            if (key == "Max_Turns")
            {
                if (!ok || number <= 0)
                {
                    throw FileException("Max_Turns in rules.txt is not valid.");
                }
                newMaxTurns = number;
            }
            else if (key == "Starting_Credibility")
            {
                if (!ok || number <= 0)
                {
                    throw FileException("Starting_Credibility in rules.txt is not valid.");
                }
                newCredibility = number;
            }
            else if (key == "Every_Wrong_Turn")
            {
                if (!ok)
                {
                    throw FileException("Every_Wrong_Turn in rules.txt is not valid.");
                }
                if (number < 0)
                {
                    number = -number;
                }
                newTurnPenalty = number;
            }
            else if (key == "Every_Wrong_Word")
            {
                if (!ok)
                {
                    throw FileException("Every_Wrong_Word in rules.txt is not valid.");
                }
                if (number < 0)
                {
                    number = -number;
                }
                newWordPenalty = number;
            }
            else if (key == "Win_Condition")
            {
                newWin = underscoresToSpaces(value);
            }
            else if (key == "Lose_Condition")
            {
                newLose = underscoresToSpaces(value);
            }
        }

        maxTurns = newMaxTurns;
        startingCredibility = newCredibility;
        wrongTurnPenalty = newTurnPenalty;
        wrongWordPenalty = newWordPenalty;
        winCondition = newWin;
        loseCondition = newLose;
        return true;
    }
    catch (FileException&)
    {
        setDefaults();
        return false;
    }
}

// Prints the rules inside a box.
void GameRules::display() const
{
    UserInterface::boxTop();
    UserInterface::boxCenter("THE LOCKER HEIST - RULES");
    UserInterface::boxMiddle();
    UserInterface::boxLine("Maximum turns          : " + numberToText(maxTurns));
    UserInterface::boxLine("Starting credibility   : " + numberToText(startingCredibility));
    UserInterface::boxLine("Every wrong turn       : -" + numberToText(wrongTurnPenalty));
    UserInterface::boxLine("Every wrong word       : -" + numberToText(wrongWordPenalty));
    UserInterface::boxLine("Win condition          : " + winCondition);
    UserInterface::boxLine("Lose condition         : " + loseCondition);
    UserInterface::boxMiddle();
    UserInterface::boxLine("Wrong turn = repeating a visit or interview,");
    UserInterface::boxLine("asking a person who refuses, or a wrong accusation.");
    UserInterface::boxLine("Viewing the board is free and is not a turn.");
    UserInterface::boxBottom();
}

int GameRules::getMaxTurns() const
{
    return maxTurns;
}

int GameRules::getStartingCredibility() const
{
    return startingCredibility;
}

int GameRules::getWrongTurnPenalty() const
{
    return wrongTurnPenalty;
}

int GameRules::getWrongWordPenalty() const
{
    return wrongWordPenalty;
}


// ==========================================================================
//  SCORE BOARD
// ==========================================================================

ScoreBoard::ScoreBoard(const string& file)
{
    fileName = file;
}

// Adds one finished game at the end of leader/scoreBoard.txt.
void ScoreBoard::addScore(const string& detectiveName, const string& result, int credibility,
                          int turnsLeft, const string& culprit)
{
    // First find out if the file exists and if its last line ends properly.
    bool fileExists = false;
    bool needNewLine = false;

    ifstream check(findDataFile(fileName).c_str(), ios::binary);

    if (check.is_open())
    {
        fileExists = true;
        check.seekg(0, ios::end);
        streamoff size = check.tellg();

        if (size > 0)
        {
            check.seekg(-1, ios::end);
            char lastChar = ' ';
            check.get(lastChar);

            if (lastChar != '\n')
            {
                needNewLine = true;
            }
        }
    }

    check.close();

    ofstream file(findDataFile(fileName).c_str(), ios::app);

    if (!file.is_open())
    {
        throw FileException("Could not open " + fileName + " to save the score.");
    }

    if (!fileExists)
    {
        file << "Detective|Result|Credibility|Turns_Left|Culprit|Date\n";
    }

    if (needNewLine)
    {
        file << "\n";
    }

    // Turns left are written with two digits, like 05.
    string turnsText = numberToText(turnsLeft);

    if (turnsLeft < 10)
    {
        turnsText = "0" + turnsText;
    }

    // Spaces are not allowed inside a field, so they become underscores.
    string culpritText = culprit;

    for (int i = 0; i < (int)culpritText.length(); i++)
    {
        if (culpritText[i] == ' ')
        {
            culpritText[i] = '_';
        }
    }

    file << detectiveName << "|" << result << "|" << credibility << "|" << turnsText << "|"
         << culpritText << "|" << getTodayDate() << "\n";
}

// Pads a text with spaces on the right so that table columns line up.
static string padRight(const string& text, int width)
{
    string result = text;

    while ((int)result.length() < width)
    {
        result = result + " ";
    }

    return result;
}

// Reads the score file and prints it as a table.
void ScoreBoard::displayScores() const
{
    ifstream file(findDataFile(fileName).c_str());

    if (!file.is_open())
    {
        throw FileException("File not found: " + fileName + " (keep it in the folder from which the program runs)");
    }

    UserInterface::boxTop();
    UserInterface::boxCenter("LEADER / SCORE BOARD");
    UserInterface::boxBottom();

    cout << padRight("Detective", 16) << padRight("Result", 8) << padRight("Cred.", 7)
         << padRight("Left", 6) << padRight("Culprit", 12) << "Date\n";
    cout << "---------------------------------------------------------------\n";

    string line;
    bool firstLine = true;
    int rows = 0;

    while (getline(file, line))
    {
        line = trimText(line);

        if (line.length() == 0)
        {
            continue;
        }

        // The first line is the heading of the file.
        if (firstLine)
        {
            firstLine = false;
            continue;
        }

        string parts[6];
        int found = splitLine(line, '|', parts, 6);

        if (found != 6)
        {
            throw FileException("The score board file is corrupted.");
        }

        cout << padRight(parts[0], 16) << padRight(parts[1], 8) << padRight(parts[2], 7)
             << padRight(parts[3], 6) << padRight(parts[4], 12) << parts[5] << "\n";
        rows++;
    }

    if (rows == 0)
    {
        cout << "(no games have been played yet)\n";
    }
}


// ==========================================================================
//  USER INTERFACE HELPERS
// ==========================================================================

// Box drawing characters written as UTF-8 bytes so they work with any source encoding.
const char* const UserInterface::TOP_LEFT = "\xE2\x95\x94";
const char* const UserInterface::TOP_RIGHT = "\xE2\x95\x97";
const char* const UserInterface::BOTTOM_LEFT = "\xE2\x95\x9A";
const char* const UserInterface::BOTTOM_RIGHT = "\xE2\x95\x9D";
const char* const UserInterface::HORIZONTAL = "\xE2\x95\x90";
const char* const UserInterface::VERTICAL = "\xE2\x95\x91";
const char* const UserInterface::MIDDLE_LEFT = "\xE2\x95\xA0";
const char* const UserInterface::MIDDLE_RIGHT = "\xE2\x95\xA3";

// Repeats a piece of text many times.
string UserInterface::repeatText(const string& piece, int times)
{
    string result = "";

    for (int i = 0; i < times; i++)
    {
        result = result + piece;
    }

    return result;
}

// Prepares the console for box characters (only needed on Windows).
void UserInterface::prepareConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
}

// Clears the console screen.
void UserInterface::clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Waits until the player presses Enter.
void UserInterface::pauseScreen()
{
    cout << "\nPress Enter to continue...";
    string ignored;
    getline(cin, ignored);
}

void UserInterface::boxTop()
{
    cout << TOP_LEFT << repeatText(HORIZONTAL, BOX_WIDTH) << TOP_RIGHT << "\n";
}

void UserInterface::boxMiddle()
{
    cout << MIDDLE_LEFT << repeatText(HORIZONTAL, BOX_WIDTH) << MIDDLE_RIGHT << "\n";
}

void UserInterface::boxBottom()
{
    cout << BOTTOM_LEFT << repeatText(HORIZONTAL, BOX_WIDTH) << BOTTOM_RIGHT << "\n";
}

// One line of text inside the box, aligned to the left.
void UserInterface::boxLine(const string& text)
{
    string content = " " + text;
    int padding = BOX_WIDTH - (int)content.length();

    if (padding < 0)
    {
        padding = 0;
    }

    cout << VERTICAL << content << string(padding, ' ') << VERTICAL << "\n";
}

// One line of text inside the box, aligned to the center.
void UserInterface::boxCenter(const string& text)
{
    int total = BOX_WIDTH - (int)text.length();

    if (total < 0)
    {
        total = 0;
    }

    int left = total / 2;
    int right = total - left;

    cout << VERTICAL << string(left, ' ') << text << string(right, ' ') << VERTICAL << "\n";
}

// Shows a prompt and reads one full line. If the input is closed it throws.
string UserInterface::readLine(const string& prompt)
{
    cout << prompt;

    string line;

    if (!getline(cin, line))
    {
        throw InputClosedException();
    }

    return trimText(line);
}

// Reads a whole number between low and high. Anything else throws an exception.
int UserInterface::readNumber(const string& prompt, int low, int high)
{
    string line = readLine(prompt);
    bool ok = false;
    int number = convertToInt(line, ok);

    if (!ok)
    {
        throw InvalidInputException("Please type a number, not '" + line + "'.");
    }

    if (number < low || number > high)
    {
        throw InvalidInputException("Please choose a number between " + numberToText(low)
                                    + " and " + numberToText(high) + ".");
    }

    return number;
}

// Reads Y or N. Anything else throws an exception.
bool UserInterface::readYesNo(const string& prompt)
{
    string line = readLine(prompt);

    if (line.length() == 1)
    {
        char answer = toUpperChar(line[0]);

        if (answer == 'Y')
        {
            return true;
        }

        if (answer == 'N')
        {
            return false;
        }
    }

    throw InvalidInputException("Please type Y or N.");
}


// ==========================================================================
//  GAME ENGINE (Singleton)
// ==========================================================================

// The one and only engine object lives here.
GameEngine* GameEngine::instance = nullptr;

// Private constructor: nobody outside can create a second engine.
GameEngine::GameEngine(ScoreBoard* board)
{
    scoreBoard = board;
    people = nullptr;
    peopleCount = 0;
    state = GameState::Menu;
    culpritRole = "";
    culpritName = "";
    culpritRevealed = false;
}

// Deletes every character that the engine created.
GameEngine::~GameEngine()
{
    clearPeople();
}

// The only way to get the engine. It is created the first time and reused later.
GameEngine* GameEngine::getInstance(ScoreBoard* board)
{
    if (instance == nullptr)
    {
        instance = new GameEngine(board);
    }

    return instance;
}

// Deletes the engine at the end of the program.
void GameEngine::destroyInstance()
{
    delete instance;
    instance = nullptr;
}

// Deletes all characters and the pointer array (safe even if some are null).
void GameEngine::clearPeople()
{
    if (people != nullptr)
    {
        for (int i = 0; i < peopleCount; i++)
        {
            delete people[i];
        }

        delete[] people;
        people = nullptr;
    }

    peopleCount = 0;
}

// ---------------------------------------------------------------------------
//  Reading the data files
// ---------------------------------------------------------------------------

// Reads clue.txt: role, word 1 and word 2 of every possible culprit.
void GameEngine::readClueFile()
{
    string lines[MAX_FILE_LINES];
    int count = readFileLines("clue.txt", lines, MAX_FILE_LINES);

    // 1 heading line + 7 profile lines
    if (count != SUSPECT_COUNT + 1)
    {
        throw FileException("clue.txt is corrupted (it needs a heading and 7 lines).");
    }

    for (int i = 0; i < SUSPECT_COUNT; i++)
    {
        string parts[3];
        int found = splitLine(lines[i + 1], '|', parts, 3);

        if (found != 3)
        {
            throw FileException("clue.txt is corrupted (line " + numberToText(i + 2) + ").");
        }

        rawClues[i][0] = underscoresToSpaces(parts[0]);
        rawClues[i][1] = toUpperText(parts[1]);
        rawClues[i][2] = toUpperText(parts[2]);

        if ((int)rawClues[i][1].length() != Scrabble::ROW_ONE_SIZE || (int)rawClues[i][2].length() != Scrabble::ROW_TWO_SIZE)
        {
            throw FileException("clue.txt is corrupted (word length is wrong in line " + numberToText(i + 2) + ").");
        }
    }
}

// Reads locations.txt: place name, position and one letter per possible culprit.
void GameEngine::readLocationsFile()
{
    string lines[MAX_FILE_LINES];
    int count = readFileLines("locations.txt", lines, MAX_FILE_LINES);

    if (count != Cottage::TOTAL_LOCATIONS + 1)
    {
        throw FileException("locations.txt is corrupted (it needs a heading and 7 lines).");
    }

    bool positionUsed[Cottage::TOTAL_LOCATIONS + 1] = { false };

    for (int i = 0; i < Cottage::TOTAL_LOCATIONS; i++)
    {
        string parts[9];
        int found = splitLine(lines[i + 1], '|', parts, 9);

        if (found != 9)
        {
            throw FileException("locations.txt is corrupted (line " + numberToText(i + 2) + ").");
        }

        for (int c = 0; c < 9; c++)
        {
            rawLocations[i][c] = parts[c];
        }

        bool ok = false;
        int position = convertToInt(parts[1], ok);

        if (!ok || position < 1 || position > Cottage::TOTAL_LOCATIONS || positionUsed[position])
        {
            throw FileException("locations.txt has a wrong or repeated position in line " + numberToText(i + 2) + ".");
        }

        positionUsed[position] = true;

        for (int c = 2; c < 9; c++)
        {
            if (parts[c].length() != 1)
            {
                throw FileException("locations.txt has a wrong letter in line " + numberToText(i + 2) + ".");
            }
        }
    }
}

// Reads characters.txt: eight people with their positions and letters.
void GameEngine::readCharactersFile()
{
    string lines[MAX_FILE_LINES];
    int count = readFileLines("characters.txt", lines, MAX_FILE_LINES);

    if (count != PEOPLE_COUNT + 1)
    {
        throw FileException("characters.txt is corrupted (it needs a heading and 8 lines).");
    }

    bool positionUsed[PEOPLE_COUNT + 1] = { false };

    for (int i = 0; i < PEOPLE_COUNT; i++)
    {
        string parts[12];
        int found = splitLine(lines[i + 1], '|', parts, 12);

        if (found != 12)
        {
            throw FileException("characters.txt is corrupted (line " + numberToText(i + 2) + ").");
        }

        for (int c = 0; c < 12; c++)
        {
            rawCharacters[i][c] = parts[c];
        }

        // The role is stored with spaces, like "Partner 1".
        rawCharacters[i][1] = underscoresToSpaces(parts[1]);

        bool ok = false;
        int position = convertToInt(parts[3], ok);

        if (!ok || position < 1 || position > PEOPLE_COUNT || positionUsed[position])
        {
            throw FileException("characters.txt has a wrong or repeated position in line " + numberToText(i + 2) + ".");
        }

        positionUsed[position] = true;

        for (int c = 4; c < 11; c++)
        {
            if (parts[c].length() != 1)
            {
                throw FileException("characters.txt has a wrong letter in line " + numberToText(i + 2) + ".");
            }
        }
    }
}

// ---------------------------------------------------------------------------
//  Building the game world
// ---------------------------------------------------------------------------

// Creates the correct derived object for a role (a small factory).
Character* GameEngine::createCharacter(const string& role, const string& name, const string& nation,
                                       char letter, int position)
{
    if (role == "Victim")
    {
        return new Victim(name, role, nation, letter, position);
    }

    if (role == "Cook")
    {
        return new Cook(name, role, nation, letter, position);
    }

    if (role == "Guard")
    {
        return new Guard(name, role, nation, letter, position);
    }

    if (role == "Servant")
    {
        return new Servant(name, role, nation, letter, position);
    }

    if (role == "Child")
    {
        return new Child(name, role, nation, letter, position);
    }

    if (role == "Partner 1" || role == "Partner 2")
    {
        return new Partner(name, role, nation, letter, position);
    }

    if (role == "PA")
    {
        return new PA(name, role, nation, letter, position);
    }

    throw FileException("characters.txt has an unknown role: " + role);
}

// Builds Cottage, Scrabble and all characters for the chosen culprit.
// "culpritIndex" is the line of clue.txt, and also the letter column to read.
void GameEngine::buildWorld(int culpritIndex)
{
    string wordOne = rawClues[culpritIndex][1];
    string wordTwo = rawClues[culpritIndex][2];

    // Safety check: the letters in the files must really spell the two words.
    for (int i = 0; i < Cottage::TOTAL_LOCATIONS; i++)
    {
        bool ok = false;
        int position = convertToInt(rawLocations[i][1], ok);
        char letter = toUpperChar(rawLocations[i][2 + culpritIndex][0]);

        if (wordOne[position - 1] != letter)
        {
            throw FileException("locations.txt does not match the words of clue.txt.");
        }
    }

    for (int i = 0; i < PEOPLE_COUNT; i++)
    {
        bool ok = false;
        int position = convertToInt(rawCharacters[i][3], ok);
        char letter = toUpperChar(rawCharacters[i][4 + culpritIndex][0]);

        if (wordTwo[position - 1] != letter)
        {
            throw FileException("characters.txt does not match the words of clue.txt.");
        }
    }

    // Fresh Scrabble board with the two target words.
    scrabble = Scrabble();
    scrabble.loadTargetWords(wordOne, wordTwo);

    // Fresh cottage with its seven locations.
    cottage = Cottage(Cottage::TOTAL_LOCATIONS);

    for (int i = 0; i < Cottage::TOTAL_LOCATIONS; i++)
    {
        bool ok = false;
        int position = convertToInt(rawLocations[i][1], ok);
        char letter = toUpperChar(rawLocations[i][2 + culpritIndex][0]);

        cottage.setLocation(i, underscoresToSpaces(rawLocations[i][0]), letter, position);
    }

    // Fresh list of people. All pointers start as null so cleanup is always safe.
    clearPeople();
    people = new Character*[PEOPLE_COUNT];
    peopleCount = PEOPLE_COUNT;

    for (int i = 0; i < PEOPLE_COUNT; i++)
    {
        people[i] = nullptr;
    }

    for (int i = 0; i < PEOPLE_COUNT; i++)
    {
        bool ok = false;
        int position = convertToInt(rawCharacters[i][3], ok);
        char letter = toUpperChar(rawCharacters[i][4 + culpritIndex][0]);

        people[i] = createCharacter(rawCharacters[i][1], rawCharacters[i][0], rawCharacters[i][2], letter, position);
    }

    // Mark the culprit. The engine is a friend of Character, so it can set isCulprit.
    culpritRole = rawClues[culpritIndex][0];
    culpritName = "";

    for (int i = 0; i < PEOPLE_COUNT; i++)
    {
        if (people[i]->getRole() == culpritRole)
        {
            people[i]->isCulprit = true;
            culpritName = people[i]->getName();
        }
    }

    if (culpritName == "")
    {
        throw FileException("The culprit role of clue.txt was not found in characters.txt.");
    }
}

// Asks the detective for a name. Spaces are not allowed, so the player
// chooses to replace them with an underscore or a dot.
string GameEngine::askDetectiveName()
{
    string name = UserInterface::readLine("Enter detective name: ");

    if (name.length() == 0)
    {
        throw InvalidInputException("The detective name cannot be empty.");
    }

    bool hasSpace = false;

    for (int i = 0; i < (int)name.length(); i++)
    {
        if (name[i] == ' ')
        {
            hasSpace = true;
        }
    }

    if (hasSpace)
    {
        cout << "A name cannot contain spaces.\n";
        cout << "  [1] Use underscore ( _ )\n";
        cout << "  [2] Use dot ( . )\n";
        int pick = UserInterface::readNumber("Replace spaces with: ", 1, 2);

        char replacement = '_';

        if (pick == 2)
        {
            replacement = '.';
        }

        for (int i = 0; i < (int)name.length(); i++)
        {
            if (name[i] == ' ')
            {
                name[i] = replacement;
            }
        }
    }

    return name;
}

// ---------------------------------------------------------------------------
//  Menus and screens
// ---------------------------------------------------------------------------

// Title screen with a short scenario, shown once when the program starts.
void GameEngine::showWelcome() const
{
    UserInterface::boxTop();
    UserInterface::boxCenter("THE LOCKER HEIST");
    UserInterface::boxCenter("A Detective Game backed by OOP Principles");
    UserInterface::boxMiddle();
    UserInterface::boxLine("During a party at a wealthy owner's cottage, the locker");
    UserInterface::boxLine("hidden behind a bookshelf in the Study Room was robbed.");
    UserInterface::boxLine("Eight people were there and one of them is the culprit.");
    UserInterface::boxLine("Collect letters, build two words and catch the thief!");
    UserInterface::boxBottom();
    cout << "\n";
}

void GameEngine::showMainMenu() const
{
    UserInterface::boxTop();
    UserInterface::boxCenter("THE LOCKER HEIST - MAIN MENU");
    UserInterface::boxMiddle();
    UserInterface::boxLine("[1] New Game");
    UserInterface::boxLine("[2] View Leader/Score Board");
    UserInterface::boxLine("[3] About");
    UserInterface::boxLine("[4] Rules");
    UserInterface::boxLine("[5] Exit");
    UserInterface::boxBottom();
}

// Prints about.txt as it is written in the file.
void GameEngine::showAbout() const
{
    ifstream file(findDataFile("about.txt").c_str());

    if (!file.is_open())
    {
        throw FileException("File not found: about.txt");
    }

    string line;
    int lineCount = 0;

    while (getline(file, line))
    {
        // Remove a Windows line ending if it is there.
        if (line.length() > 0 && line[line.length() - 1] == '\r')
        {
            line = line.substr(0, line.length() - 1);
        }

        cout << line << "\n";
        lineCount++;
    }

    if (lineCount == 0)
    {
        throw FileException("about.txt is empty or corrupted.");
    }
}

// Shows credibility, turns and the two racks before every turn.
void GameEngine::showStatus() const
{
    cout << "\nCredibility: " << detective.getCredibility()
         << " | Turns used: " << detective.getTurns() << "/" << rules.getMaxTurns() << "\n";

    cout << "Rack (Word 1): ";
    detective.getWordOneRack().display();
    cout << "\n";

    cout << "Rack (Word 2): ";
    detective.getWordTwoRack().display();
    cout << "\n\n";
}

void GameEngine::showGameMenu() const
{
    UserInterface::boxTop();
    UserInterface::boxCenter("GAME MENU");
    UserInterface::boxMiddle();
    UserInterface::boxLine("[1] Visit a Location");
    UserInterface::boxLine("[2] Interview a Person");
    UserInterface::boxLine("[3] View Scrabble Board (free - no turn)");
    UserInterface::boxLine("[4] Form a Word");
    UserInterface::boxLine("[5] Accuse a Suspect");
    UserInterface::boxLine("[6] Quit");
    UserInterface::boxBottom();
}

// Lists the eight people with their interview status.
void GameEngine::showCharacterMenu() const
{
    UserInterface::boxTop();
    UserInterface::boxCenter("CHARACTER MENU");
    UserInterface::boxMiddle();

    for (int i = 0; i < peopleCount; i++)
    {
        string line = "[" + numberToText(i + 1) + "] " + people[i]->getName() + " (" + people[i]->getRole() + ") - ";

        if (people[i]->hasBeenInterviewed())
        {
            line = line + "Interviewed";
        }
        else
        {
            line = line + "NOT Interviewed";

            if (people[i]->requiredCredibility() > 0)
            {
                line = line + " [needs " + numberToText(people[i]->requiredCredibility()) + "+]";
            }
        }

        UserInterface::boxLine(line);
    }

    UserInterface::boxBottom();
}

// ---------------------------------------------------------------------------
//  Game flow
// ---------------------------------------------------------------------------

// Takes one step of the program. In the main menu it handles one menu choice.
// While playing it handles one turn. Returns false when the program must end.
bool GameEngine::runStep()
{
    if (state == GameState::Exit)
    {
        return false;
    }

    if (state == GameState::Menu)
    {
        showMainMenu();
        int choice = UserInterface::readNumber("Choice: ", 1, 5);
        handleMainChoice(static_cast<MenuChoice>(choice));
        return state != GameState::Exit;
    }

    if (state == GameState::Playing)
    {
        checkEndConditions();

        if (state == GameState::Playing)
        {
            playOneTurn();
        }
    }

    if (state == GameState::Won || state == GameState::Lost)
    {
        finishGame();
    }

    return state != GameState::Exit;
}

// Does the work of the chosen main menu option.
void GameEngine::handleMainChoice(MenuChoice choice)
{
    if (choice == MenuChoice::NewGame)
    {
        startNewGame();
    }
    else if (choice == MenuChoice::ViewScoreBoard)
    {
        scoreBoard->displayScores();
        UserInterface::pauseScreen();
    }
    else if (choice == MenuChoice::About)
    {
        showAbout();
        UserInterface::pauseScreen();
    }
    else if (choice == MenuChoice::Rules)
    {
        rules.loadFromFile("rules.txt");
        rules.display();
        UserInterface::pauseScreen();
    }
    else
    {
        state = GameState::Exit;
    }
}

// Prepares everything for a new game and changes the state to Playing.
void GameEngine::startNewGame()
{
    // Step 1: read the rules (defaults are used if the file has a problem).
    bool rulesOk = rules.loadFromFile("rules.txt");

    // Step 2: read all data files. Any problem throws FileException.
    readClueFile();
    readLocationsFile();
    readCharactersFile();

    // Step 3: ask the name of the detective.
    UserInterface::boxTop();
    UserInterface::boxCenter("THE LOCKER HEIST - NEW GAME");
    UserInterface::boxBottom();
    string name = askDetectiveName();

    // Step 4: choose the culprit randomly out of the seven suspects.
    int culpritIndex = rand() % SUSPECT_COUNT;

    // Step 5: build cottage, board and characters.
    buildWorld(culpritIndex);

    // Step 6: fresh detective and empty clue rack.
    detective = Detective(name, "Pakistani", rules.getStartingCredibility());
    clueRack = TileRack();
    culpritRevealed = false;

    if (!rulesOk)
    {
        cout << "(rules.txt is missing or damaged, so the default rules are used.)\n";
    }

    cout << "\n";
    UserInterface::boxTop();
    UserInterface::boxCenter("A culprit has been secretly chosen.");
    UserInterface::boxCenter("The game begins, Detective " + name + "!");
    UserInterface::boxBottom();
    cout << "\n";

    rules.display();

    state = GameState::Playing;
}

// Lowers the credibility of the detective for a wrong step.
void GameEngine::penalize(int amount)
{
    detective.reduceCredibility(amount);
}

// Checks the lose conditions: credibility zero or turns finished.
void GameEngine::checkEndConditions()
{
    if (detective.getCredibility() <= 0)
    {
        cout << "\nYour credibility has reached zero. Nobody believes you now.\n";
        state = GameState::Lost;
    }
    else if (detective.getTurns() >= rules.getMaxTurns())
    {
        cout << "\nYou have used all your turns. The case is closed.\n";
        state = GameState::Lost;
    }
}

// Shows the result, saves the score, then clears the screen for the main menu.
void GameEngine::finishGame()
{
    string result = "LOSE";

    if (state == GameState::Won)
    {
        result = "WIN";
    }

    int turnsLeft = rules.getMaxTurns() - detective.getTurns();

    if (turnsLeft < 0)
    {
        turnsLeft = 0;
    }

    cout << "\n";
    UserInterface::boxTop();
    UserInterface::boxCenter(detective.getName() + " " + result + "!");
    UserInterface::boxMiddle();
    UserInterface::boxLine("Final credibility : " + numberToText(detective.getCredibility()));
    UserInterface::boxLine("Turns used        : " + numberToText(detective.getTurns()));
    UserInterface::boxLine("Turns left        : " + numberToText(turnsLeft));
    UserInterface::boxLine("Culprit           : " + culpritRole + " " + culpritName);
    UserInterface::boxBottom();

    // Go back to the menu first, so even a file error will not trap the player.
    state = GameState::Menu;

    scoreBoard->addScore(detective.getName(), result, detective.getCredibility(), turnsLeft, culpritRole);
    cout << "\nYour score has been saved.\n";

    UserInterface::pauseScreen();
    UserInterface::clearScreen();
}

// ---------------------------------------------------------------------------
//  One turn of the game
// ---------------------------------------------------------------------------

// Shows the status and the game menu, then runs the chosen action.
void GameEngine::playOneTurn()
{
    showStatus();
    showGameMenu();

    cout << "\n--- TURN " << (detective.getTurns() + 1) << " ---\n";
    int choice = UserInterface::readNumber("Choice: ", 1, 6);

    switch (choice)
    {
    case 1:
        visitLocation();
        break;

    case 2:
        interviewPerson();
        break;

    case 3:
        // Viewing the board is free, so no turn is used.
        cout << "\n";
        scrabble.displayBoard();
        break;

    case 4:
        formWord();
        break;

    case 5:
        accuseSuspect();
        break;

    default:
        quitGame();
        break;
    }
}

// Action 1: the detective searches a location for a letter.
void GameEngine::visitLocation()
{
    cottage.displayLocations();

    int pick = UserInterface::readNumber("Pick: ", 1, cottage.getLocationCount());
    int index = pick - 1;
    string placeName = cottage.getLocationName(index);

    if (cottage.isSearched(index))
    {
        cout << "\nYou have already searched the " << placeName << ".\n";

        if (!UserInterface::readYesNo("Search again? (Y/N): "))
        {
            cout << "Going back to the game menu.\n";
            return;
        }

        // Searching again only shows the same letter. The turn is wasted.
        Clue again = cottage.getClue(index);
        detective.incrementTurns();
        penalize(rules.getWrongTurnPenalty());

        cout << "Letter " << again.clueLetter << " is at position " << again.cluePosition
             << " of Word 1 (it is already on the board).\n";
        cout << "Wasted turn: -" << rules.getWrongTurnPenalty() << " credibility.\n";
        return;
    }

    cout << "\nYou have NOT searched the " << placeName << " yet.\n";

    if (!UserInterface::readYesNo("Search? (Y/N): "))
    {
        cout << "Going back to the game menu.\n";
        return;
    }

    Clue clue = cottage.searchLocation(index);
    scrabble.placeLetter(clue);
    detective.collectClue(clue);
    detective.incrementTurns();

    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition << " of Word 1.\n";
    cout << "Letter has been placed.\n";
}

// Action 2: the detective interviews a person for a letter.
void GameEngine::interviewPerson()
{
    showCharacterMenu();

    int pick = UserInterface::readNumber("Pick: ", 1, peopleCount);
    Character* person = people[pick - 1];

    if (person->hasBeenInterviewed())
    {
        cout << "\nYou have already interviewed " << person->getName() << ".\n";

        if (!UserInterface::readYesNo("Interview again? (Y/N): "))
        {
            cout << "Going back to the game menu.\n";
            return;
        }

        // Asking again only repeats the same letter. The turn is wasted.
        Clue again = person->getClue();
        detective.incrementTurns();
        penalize(rules.getWrongTurnPenalty());

        cout << "Letter " << again.clueLetter << " is at position " << again.cluePosition
             << " of Word 2 (it is already on the board).\n";
        cout << "Wasted turn: -" << rules.getWrongTurnPenalty() << " credibility.\n";
        return;
    }

    cout << "\nYou have NOT interviewed " << person->getName() << " yet.\n";

    if (!UserInterface::readYesNo("Interview? (Y/N): "))
    {
        cout << "Going back to the game menu.\n";
        return;
    }

    // The person talks only if the detective is credible enough.
    int needed = person->requiredCredibility();
    int current = detective.getCredibility();

    if (current < needed)
    {
        detective.incrementTurns();
        penalize(rules.getWrongTurnPenalty());

        throw InterviewLockedException(person->getName() + " refuses to talk. Credibility needed: "
                                       + numberToText(needed) + ", yours: " + numberToText(current)
                                       + ". (-" + numberToText(rules.getWrongTurnPenalty()) + " credibility)");
    }

    Clue clue = person->getClue();
    scrabble.placeLetter(clue);
    detective.collectClue(clue);
    person->interviewed = true;
    detective.incrementTurns();

    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition << " of Word 2.\n";
    cout << "Placed.\n";
}

// Action 4: the detective types a word for a complete row.
void GameEngine::formWord()
{
    cout << "Which word do you want to form?\n";
    cout << "  [1] Word 1 (7 letters)\n";
    cout << "  [2] Word 2 (8 letters)\n";

    int pick = UserInterface::readNumber("Pick: ", 1, 2);
    WordRow row = WordRow::Word1;

    if (pick == 2)
    {
        row = WordRow::Word2;
    }

    if (scrabble.isSolved(row))
    {
        cout << "Word " << pick << " is already solved.\n";
        return;
    }

    if (!scrabble.isRowComplete(row))
    {
        throw WordNotCompleteException("Word " + numberToText(pick) + " is not complete yet. Collect all its letters first.");
    }

    string typed = toUpperText(UserInterface::readLine("Type the word: "));

    if (typed.length() == 0)
    {
        throw InvalidInputException("You did not type any word.");
    }

    detective.incrementTurns();

    if (!scrabble.verifyWord(row, typed))
    {
        penalize(rules.getWrongWordPenalty());
        throw InvalidWordException("'" + typed + "' is the wrong word. (-" + numberToText(rules.getWrongWordPenalty())
                                   + " credibility)");
    }

    cout << "Correct! Word " << pick << " is " << typed << ".\n";

    if (scrabble.bothSolved())
    {
        revealCulprit();
    }
}

// Both words are solved: merge the two racks into one clue and show the culprit.
void GameEngine::revealCulprit()
{
    clueRack = detective.getWordOneRack() + detective.getWordTwoRack();
    culpritRevealed = true;

    cout << "\n";
    UserInterface::boxTop();
    UserInterface::boxCenter("BOTH WORDS ARE SOLVED");
    UserInterface::boxMiddle();
    UserInterface::boxLine("The clue reads : " + clueRack.getLetters());
    UserInterface::boxLine("It points to   : " + culpritRole);
    UserInterface::boxLine("Suspect        : " + culpritName);
    UserInterface::boxBottom();
    cout << "Now use [5] Accuse a Suspect to catch the culprit.\n";
}

// Action 5: the detective accuses one of the seven suspects.
void GameEngine::accuseSuspect()
{
    if (!culpritRevealed)
    {
        throw AccusationException("You need proof first. Solve both words before you accuse someone.");
    }

    // Build a list of suspects only (the victim is not a suspect).
    int suspectIndex[PEOPLE_COUNT] = { 0 };
    int suspectCount = 0;

    UserInterface::boxTop();
    UserInterface::boxCenter("WHO IS THE CULPRIT?");
    UserInterface::boxMiddle();

    for (int i = 0; i < peopleCount; i++)
    {
        if (people[i]->isSuspect())
        {
            suspectIndex[suspectCount] = i;
            suspectCount++;

            UserInterface::boxLine("[" + numberToText(suspectCount) + "] " + people[i]->getName()
                                   + " (" + people[i]->getRole() + ")");
        }
    }

    UserInterface::boxBottom();

    int pick = UserInterface::readNumber("Accuse: ", 1, suspectCount);
    Character* accused = people[suspectIndex[pick - 1]];

    detective.incrementTurns();

    if (accused->getIsCulprit())
    {
        cout << accused->getName() << " is the culprit!\n";
        state = GameState::Won;
        return;
    }

    penalize(rules.getWrongTurnPenalty());
    throw AccusationException(accused->getName() + " is innocent! (-" + numberToText(rules.getWrongTurnPenalty())
                              + " credibility)");
}

// Action 6: the player leaves the current game. No score is saved.
void GameEngine::quitGame()
{
    if (UserInterface::readYesNo("Really quit this game? (Y/N): "))
    {
        cout << "You left the case. No score is saved.\n\n";
        state = GameState::Menu;
    }
}
