// =====================================================================
//  EXCEPTIONS
//  Every message starts with "HEIST ERROR". All exceptions are thrown
//  by game classes and caught in main().
// =====================================================================

// ===== Class Begin: GameException =====
// Base class of every custom exception of the game.
class GameException {
protected:
    string message;
public:
    GameException(const string& msg);
    virtual ~GameException();
    virtual string what() const;
};

// Thrown when a .txt file is missing or corrupted.
class FileException : public GameException {
public:
    FileException(const string& msg);
};

// Thrown when the player types something invalid (menu, name, Y/N).
class InvalidInputException : public GameException {
public:
    InvalidInputException(const string& msg);
};

// Thrown when a board position / array index is outside its range.
class InvalidPositionException : public GameException {
public:
    InvalidPositionException(const string& msg);
};

// Thrown when a Scrabble slot is already filled.
class SlotFilledException : public GameException {
public:
    SlotFilledException(const string& msg);
};

// Thrown when a TileRack is full.
class RackFullException : public GameException {
public:
    RackFullException(const string& msg);
};

// Thrown when a TileRack is empty.
class RackEmptyException : public GameException {
public:
    RackEmptyException(const string& msg);
};

// Thrown when a word is incomplete or invalid.
class InvalidWordException : public GameException {
public:
    InvalidWordException(const string& msg);
};

// Thrown when the credibility is too low to interview a person.
class AccessDeniedException : public GameException {
public:
    AccessDeniedException(const string& msg);
};
