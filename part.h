// =====================================================================
//  CLASS: Cottage
// =====================================================================

// ===== Class Begin: Cottage =====
// Holds the seven locations. Aggregation: Cottage <>-- Location array.
class Cottage {
private:
    DynamicArray<Location> LocCache;
public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    void loadFromFile(const string& fileName, int culpritColumn);
    int getLocationCount() const;
    bool isSearched(int index) const;
    string getLocationName(int index) const;
    Clue searchLocation(int index);
    Clue getLocationClue(int index) const;
    void displayLocations() const;
};

// =====================================================================
//  CLASS: ScoreBoard
// =====================================================================

// ===== Class Begin: ScoreBoard =====
// Saves and shows results of all games in a text file.
class ScoreBoard {
private:
    string fileName;
public:
    ScoreBoard(const string& file);
    void addScore(const string& detective, const string& result, int credibility,
                  int turnsLeft, const string& culpritRole) const;
    void displayAll() const;
};
