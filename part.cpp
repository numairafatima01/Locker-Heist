// =====================================================================
//  COTTAGE
// =====================================================================

// Creates an empty cottage; locations are loaded from locations.txt later.
// LocCache is a DynamicArray<Location> (aggregation with Location).
Cottage::Cottage() {
    // ---- Old raw DMA logic (kept as a comment, replaced by DynamicArray) ----
    // Location* LocCache = new Location[7];
}

// Copy constructor: deep copy of every location.
// DynamicArray's copy constructor does the real work.
Cottage::Cottage(const Cottage& other) : LocCache(other.LocCache) {}

// Assignment operator: deep copy of the location array.
// Self-assignment is safe.
Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other) {
        LocCache = other.LocCache;
    }
    return *this;
}

// Destructor: DynamicArray frees all locations and its block by itself.
// (Old raw version: delete[] LocCache;)
Cottage::~Cottage() {}

// Reads locations.txt and keeps the letter of the chosen culprit column.
// Format: | Place | W1Pos | Cook | Guard | Servant | Partner_1 | Partner_2 | PA | Child |
void Cottage::loadFromFile(const string& fileName, int culpritColumn) {
    ifstream file(fileName.c_str());
    if (!file.is_open()) throw FileException("File '" + fileName + "' was not found.");
    LocCache.clear();
    string line;
    while (getline(file, line)) {
        line = trimText(line);
        if (line.empty() || line[0] == '#') continue;
        string f[12];
        int n = splitFields(line, f, 12);
        if (n < 9 || f[2 + culpritColumn].empty())
            throw FileException("File '" + fileName + "' is corrupted.");
        Location loc;
        loc.locName = f[0];
        loc.boardPosLoc = parseNumber(f[1]);
        loc.letterClueLoc = upperText(f[2 + culpritColumn])[0];
        loc.locRow = WORD_1;
        loc.locSearchFlag = false;
        LocCache.push(loc);
    }
    if (LocCache.size() != 7)
        throw FileException("File '" + fileName + "' is corrupted: exactly 7 locations are required.");
}

// Returns the number of locations in the cottage.
// Normally this is 7.
int Cottage::getLocationCount() const { return LocCache.size(); }

// Tells whether a location was searched before.
// Throws InvalidPositionException for a bad index.
bool Cottage::isSearched(int index) const { return LocCache[index].locSearchFlag; }

// Returns the name of the location at the given index.
// Used for messages and menus.
string Cottage::getLocationName(int index) const { return LocCache[index].locName; }

// Marks the location as searched and returns its clue.
// The clue travels to Scrabble and the rack.
Clue Cottage::searchLocation(int index) {
    LocCache[index].locSearchFlag = true;
    return getLocationClue(index);
}

// Returns the clue of a location without changing its search flag.
// Used when the player searches the same place again.
Clue Cottage::getLocationClue(int index) const {
    const Location& loc = LocCache[index];
    return Clue(loc.letterClueLoc, loc.boardPosLoc, loc.locRow);
}

// Prints the location menu with Searched / NOT Searched status.
// Option 0 lets the player go back.
void Cottage::displayLocations() const {
    cout << endl;
    printBanner("LOCATION MENU");
    for (int i = 0; i < LocCache.size(); i++) {
        cout << "  [" << (i + 1) << "] " << padText(LocCache[i].locName, 14) << " - "
             << (LocCache[i].locSearchFlag ? "Searched" : "NOT Searched") << endl;
    }
    cout << "  [0] Back" << endl;
    cout << string(52, '=') << endl;
}

// =====================================================================
//  SCORE BOARD
// =====================================================================

// Remembers the name of the score file.
// The file itself is opened only when needed.
ScoreBoard::ScoreBoard(const string& file) : fileName(file) {}

// Appends one result line: | Detective | Result | Credibility | Turns_Left | Culprit | Date |
// Throws FileException if the file cannot be opened for writing.
void ScoreBoard::addScore(const string& detective, const string& result, int credibility,
                          int turnsLeft, const string& culpritRole) const {
    ofstream file(fileName.c_str(), ios::app);
    if (!file.is_open()) throw FileException("Score file '" + fileName + "' could not be opened.");
    time_t now = time(0);
    tm* local = localtime(&now);
    char dateText[16];
    strftime(dateText, sizeof(dateText), "%d-%m-%y", local);
    string left = (turnsLeft < 10 ? "0" : "") + numberToText(turnsLeft);
    file << "| " << detective << " | " << result << " | " << credibility << " | "
         << left << " | " << culpritRole << " | " << dateText << " |" << endl;
}

// Reads the score file and prints every game in a neat table.
// Throws FileException if the file is missing or corrupted.
void ScoreBoard::displayAll() const {
    ifstream file(fileName.c_str());
    if (!file.is_open()) throw FileException("Score file '" + fileName + "' was not found.");
    printBanner("LEADER / SCORE BOARD");
    cout << padText("Detective", 18) << padText("Result", 8) << padText("Cred", 6)
         << padText("Left", 6) << padText("Culprit", 12) << "Date" << endl;
    cout << string(52, '-') << endl;
    int rows = 0;
    string line;
    while (getline(file, line)) {
        line = trimText(line);
        if (line.empty() || line[0] == '#') continue;
        string f[8];
        int n = splitFields(line, f, 8);
        if (n < 6) throw FileException("Score file '" + fileName + "' is corrupted.");
        cout << padText(f[0], 18) << padText(f[1], 8) << padText(f[2], 6)
             << padText(f[3], 6) << padText(f[4], 12) << f[5] << endl;
        rows++;
    }
    if (rows == 0) cout << "No games have been played yet." << endl;
    cout << string(52, '-') << endl;
}
