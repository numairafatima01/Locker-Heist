// =====================================================================
//  TILE RACK
// =====================================================================

// Creates an empty rack that can hold maxTiles letters.
// Both arrays are DynamicArray objects (templates, Module 8).
TileRack::TileRack(int maxTiles) : tiles(maxTiles), positions(maxTiles), maxSize(maxTiles) {
    // ---- Old raw DMA logic (kept as a comment, replaced by DynamicArray) ----
    // Tile* rackTiles = new Tile[maxTiles];
    // int*  rackPositions = new int[maxTiles];
    // tileCount = 0;
}

// Copy constructor: DynamicArray already makes deep copies.
// So the new rack never shares memory with the old one.
TileRack::TileRack(const TileRack& other)
    : tiles(other.tiles), positions(other.positions), maxSize(other.maxSize) {}

// Assignment operator performs a deep copy as well.
// Self-assignment is safe.
TileRack& TileRack::operator=(const TileRack& other) {
    if (this != &other) {
        tiles = other.tiles;
        positions = other.positions;
        maxSize = other.maxSize;
    }
    return *this;
}

// Destructor: the DynamicArray members free their own memory.
// (Old raw version: delete[] rackTiles; delete[] rackPositions;)
TileRack::~TileRack() {}

// Adds one letter and its board position to the rack.
// Throws RackFullException when there is no space left.
void TileRack::addTile(char letter, int position) {
    if (isFull()) throw RackFullException("The rack is full, no more letters can be stored.");
    tiles.push(Tile(letter, true));
    positions.push(position);
}

// Removes the last letter from the rack and returns it.
// Throws RackEmptyException if the rack has nothing to remove.
char TileRack::removeTile() {
    if (isEmpty()) throw RackEmptyException("The rack is empty, there is nothing to remove.");
    char letter = tiles[tiles.size() - 1].tileLetter;
    tiles.resize(tiles.size() - 1);
    positions.resize(positions.size() - 1);
    return letter;
}

// Checks whether the rack has reached its maximum size.
// Used before adding a tile.
bool TileRack::isFull() const { return tiles.size() >= maxSize; }

// Checks whether the rack has no letters.
// Used before removing a tile and by the display.
bool TileRack::isEmpty() const { return tiles.size() == 0; }

// Returns how many letters are stored right now.
// Simple count of the tiles array.
int TileRack::getCount() const { return tiles.size(); }

// Returns all letters as one string in collection order.
// Used to build the merged clue with operator+.
string TileRack::getLetters() const {
    string result = "";
    for (int i = 0; i < tiles.size(); i++) result += tiles[i].tileLetter;
    return result;
}

// Shows every letter with the board position it belongs to.
// Prints (empty) if nothing was collected yet.
void TileRack::display() const {
    if (isEmpty()) {
        cout << "(empty)" << endl;
        return;
    }
    for (int i = 0; i < tiles.size(); i++) {
        cout << tiles[i].tileLetter << "(pos " << positions[i] << ") ";
    }
    cout << endl;
}

// Merges two racks into ONE clue string with a space in between.
// Example: rack1 "ALF" + rack2 "SPA" gives "ALF SPA".
string TileRack::operator+(const TileRack& other) const {
    return getLetters() + " " + other.getLetters();
}
