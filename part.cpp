// =====================================================================
//  SCRABBLE
// =====================================================================

// Returns the row (Word 1 or Word 2) that has to be modified.
// Non-const version used while placing letters.
DynamicArray<Tile>& Scrabble::rowRef(WordRow row) {
    return (row == WORD_1) ? rowOne : rowTwo;
}

// Returns the row for read-only access.
// Const version used by display and check functions.
const DynamicArray<Tile>& Scrabble::rowRef(WordRow row) const {
    return (row == WORD_1) ? rowOne : rowTwo;
}

// Builds an empty board with no target words and nothing solved.
// Rows are created inside DynamicArray objects.
Scrabble::Scrabble() {
    // ---- Old raw DMA logic (kept as a comment, replaced by DynamicArray) ----
    // Tile* row1 = new Tile[7];   // Word 1 slots
    // Tile* row2 = new Tile[8];   // Word 2 slots
    solved[0] = false;
    solved[1] = false;
}

// Copy constructor: rows are deep copied by DynamicArray.
// Target words and solved flags are copied as well.
Scrabble::Scrabble(const Scrabble& other) : rowOne(other.rowOne), rowTwo(other.rowTwo) {
    targetWord[0] = other.targetWord[0];
    targetWord[1] = other.targetWord[1];
    solved[0] = other.solved[0];
    solved[1] = other.solved[1];
}

// Assignment operator: deep copy of both rows and the other data.
// Self-assignment is safe.
Scrabble& Scrabble::operator=(const Scrabble& other) {
    if (this != &other) {
        rowOne = other.rowOne;
        rowTwo = other.rowTwo;
        targetWord[0] = other.targetWord[0];
        targetWord[1] = other.targetWord[1];
        solved[0] = other.solved[0];
        solved[1] = other.solved[1];
    }
    return *this;
}

// Destructor: DynamicArray members release their memory themselves.
// (Old raw version: delete[] row1; delete[] row2;)
Scrabble::~Scrabble() {}

// Loads the two target words read from clue.txt and prepares empty rows.
// Word 1 must have 7 letters and Word 2 must have 8 letters.
void Scrabble::loadWords(const string& word1, const string& word2) {
    if (word1.length() != 7 || word2.length() != 8)
        throw FileException("clue.txt is corrupted: Word_1 needs 7 letters and Word_2 needs 8 letters.");
    targetWord[0] = upperText(word1);
    targetWord[1] = upperText(word2);
    rowOne.clear();
    rowTwo.clear();
    rowOne.resize(7);
    rowTwo.resize(8);
    solved[0] = false;
    solved[1] = false;
}

// Places a clue letter at its position on the correct row.
// Throws if the position is invalid or the slot is already filled.
void Scrabble::placeLetter(const Clue& clue) {
    DynamicArray<Tile>& row = rowRef(clue.clueRow);
    if (clue.cluePosition < 1 || clue.cluePosition > row.size())
        throw InvalidPositionException("Position " + numberToText(clue.cluePosition) +
                                       " does not exist in Word " + numberToText((int)clue.clueRow + 1) + ".");
    Tile& slot = row[clue.cluePosition - 1];
    if (slot.filled)
        throw SlotFilledException("Position " + numberToText(clue.cluePosition) + " of Word " +
                                  numberToText((int)clue.clueRow + 1) + " is already filled.");
    slot.tileLetter = clue.clueLetter;
    slot.filled = true;
}

// Checks if every slot of the row has a letter.
// A word can be typed only when its row is complete.
bool Scrabble::isRowComplete(WordRow row) const {
    const DynamicArray<Tile>& r = rowRef(row);
    if (r.size() == 0) return false;
    for (int i = 0; i < r.size(); i++) {
        if (!r[i].filled) return false;
    }
    return true;
}

// Compares the typed word with the real target word tile by tile.
// Throws InvalidWordException if the row is not complete yet.
bool Scrabble::checkWord(WordRow row, const string& typedWord) const {
    if (!isRowComplete(row))
        throw InvalidWordException("Word " + numberToText((int)row + 1) + " is not complete yet.");
    string typed = upperText(typedWord);
    if (typed.length() != targetWord[row].length()) return false;
    for (size_t i = 0; i < typed.length(); i++) {
        Tile guess(typed[i], true);
        Tile expected(targetWord[row][i], true);
        if (!(guess == expected)) return false;   // uses overloaded ==
    }
    return true;
}

// Remembers that this row was solved by the detective.
// Needed to know when the culprit can be revealed.
void Scrabble::markSolved(WordRow row) { solved[row] = true; }

// Tells whether this row has already been solved.
// Stops the player from solving the same word twice.
bool Scrabble::isSolved(WordRow row) const { return solved[row]; }

// True only when both Word 1 and Word 2 are solved.
// Then the culprit is revealed.
bool Scrabble::bothSolved() const { return solved[0] && solved[1]; }

// Returns the letters currently on the board of a row as a string.
// Empty slots are shown as underscores.
string Scrabble::getWordOnBoard(WordRow row) const {
    const DynamicArray<Tile>& r = rowRef(row);
    string word = "";
    for (int i = 0; i < r.size(); i++) word += (r[i].filled ? r[i].tileLetter : '_');
    return word;
}

// Prints the whole board using the overloaded << operator.
// Viewing the board is free (no turn is used).
void Scrabble::display() const {
    cout << *this;
}

// Prints both rows, e.g. Word 1: [L] [ ] [O] ... and COMPLETE/SOLVED marks.
// Friend function so it can read the private rows directly.
ostream& operator<<(ostream& out, const Scrabble& board) {
    out << "Scrabble:" << endl;
    for (int r = 0; r < 2; r++) {
        const DynamicArray<Tile>& row = (r == 0) ? board.rowOne : board.rowTwo;
        out << "  Word " << (r + 1) << ": ";
        for (int i = 0; i < row.size(); i++) out << row[i] << " ";
        if (board.solved[r]) out << "  SOLVED (" << board.targetWord[r] << ")";
        else if (board.isRowComplete((WordRow)r)) out << "  COMPLETE";
        out << endl;
    }
    return out;
}
