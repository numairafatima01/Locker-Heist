// =====================================================================
//  EXCEPTIONS
// =====================================================================

// Base constructor adds the HEIST ERROR prefix to every message.
// So all game errors look the same on screen.
GameException::GameException(const string& msg) : message("HEIST ERROR: " + msg) {}

// Virtual destructor so derived exceptions are destroyed properly.
// Nothing to free here.
GameException::~GameException() {}

// Returns the full error message.
// main() prints it when an exception is caught.
string GameException::what() const { return message; }

// File problems (missing or corrupted .txt file).
// Just forwards the text to the base class.
FileException::FileException(const string& msg) : GameException(msg) {}

// Wrong keyboard input from the player.
// Just forwards the text to the base class.
InvalidInputException::InvalidInputException(const string& msg) : GameException(msg) {}

// Wrong position or index.
// Just forwards the text to the base class.
InvalidPositionException::InvalidPositionException(const string& msg) : GameException(msg) {}

// A slot of the board is already filled.
// Just forwards the text to the base class.
SlotFilledException::SlotFilledException(const string& msg) : GameException(msg) {}

// The rack has no free space.
// Just forwards the text to the base class.
RackFullException::RackFullException(const string& msg) : GameException(msg) {}

// The rack has no letters.
// Just forwards the text to the base class.
RackEmptyException::RackEmptyException(const string& msg) : GameException(msg) {}

// The word is incomplete or invalid.
// Just forwards the text to the base class.
InvalidWordException::InvalidWordException(const string& msg) : GameException(msg) {}

// Credibility is too low for this action.
// Just forwards the text to the base class.
AccessDeniedException::AccessDeniedException(const string& msg) : GameException(msg) {}
