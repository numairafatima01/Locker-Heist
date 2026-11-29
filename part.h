// =====================================================================
//  CLASS: Scrabble
// =====================================================================

// ===== Class Begin: Scrabble =====
// Virtual Scrabble board with two rows (Word 1 = 7 tiles, Word 2 = 8 tiles).
class Scrabble {
private:
    DynamicArray<Tile> rowOne;
    DynamicArray<Tile> rowTwo;
    string targetWord[2];
    bool solved[2];

    DynamicArray<Tile>& rowRef(WordRow row);
    const DynamicArray<Tile>& rowRef(WordRow row) const;
public:
    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void loadWords(const string& word1, const string& word2);
    void placeLetter(const Clue& clue);
    bool isRowComplete(WordRow row) const;
    bool checkWord(WordRow row, const string& typedWord) const;
    void markSolved(WordRow row);
    bool isSolved(WordRow row) const;
    bool bothSolved() const;
    string getWordOnBoard(WordRow row) const;
    void display() const;

    friend ostream& operator<<(ostream& out, const Scrabble& board);
};
