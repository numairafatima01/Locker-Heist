// =====================================================================
//  CLASS: TileRack
// =====================================================================

// ===== Class Begin: TileRack =====
// Stores the letters the detective has collected (letter + position).
// Aggregation: the rack holds Tile objects inside a DynamicArray.
class TileRack {
private:
    DynamicArray<Tile> tiles;
    DynamicArray<int> positions;
    int maxSize;
public:
    TileRack(int maxTiles = 8);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    void addTile(char letter, int position);
    char removeTile();
    bool isFull() const;
    bool isEmpty() const;
    int getCount() const;
    string getLetters() const;
    void display() const;
    string operator+(const TileRack& other) const;   // merge two racks with a space
};
