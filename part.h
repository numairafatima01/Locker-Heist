// =====================================================================
//  TEMPLATE: DynamicArray<T>
//  A generic growable array (we are not allowed to use STL vector).
//  Cottage, Scrabble and TileRack utilize it instead of raw DMA.
// =====================================================================

// ===== Class Begin: DynamicArray =====
template <typename T>
class DynamicArray {
private:
    T* data;
    int count;
    int capacity;

    // Doubles the capacity when the array is full.
    // A new block is allocated, old items are copied and old block is freed.
    void grow() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];
        for (int i = 0; i < count; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Constructor allocates the first block of heap memory.
    // A capacity below 1 is corrected to 1.
    DynamicArray(int startCapacity = 4) {
        if (startCapacity < 1) startCapacity = 1;
        data = new T[startCapacity];
        count = 0;
        capacity = startCapacity;
    }

    // Copy constructor performs a DEEP copy of the other array.
    // It allocates its own block so both arrays stay independent.
    DynamicArray(const DynamicArray& other) {
        data = new T[other.capacity];
        count = other.count;
        capacity = other.capacity;
        for (int i = 0; i < count; i++) {
            data[i] = other.data[i];
        }
    }

    // Assignment operator also performs a deep copy.
    // Self-assignment is checked so we never free our own data by mistake.
    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            T* newData = new T[other.capacity];
            for (int i = 0; i < other.count; i++) {
                newData[i] = other.data[i];
            }
            delete[] data;
            data = newData;
            count = other.count;
            capacity = other.capacity;
        }
        return *this;
    }

    // Destructor releases the heap block so there is no memory leak.
    // It is called automatically when the owner object dies.
    ~DynamicArray() {
        delete[] data;
    }

    // Adds a new item at the end of the array.
    // The array grows automatically if there is no space left.
    void push(const T& item) {
        if (count == capacity) grow();
        data[count++] = item;
    }

    // Sets the logical size to newSize and fills new slots with T().
    // Used by Scrabble to prepare empty rows of 7 and 8 tiles.
    void resize(int newSize) {
        if (newSize < 0) newSize = 0;
        while (capacity < newSize) grow();
        for (int i = count; i < newSize; i++) {
            data[i] = T();
        }
        count = newSize;
    }

    // Removes every item logically (memory block is kept for reuse).
    // Handy when a file is loaded again for a new game.
    void clear() {
        count = 0;
    }

    // Returns a reference to the item at index, with bounds checking.
    // Throws InvalidPositionException for a bad index.
    T& operator[](int index) {
        if (index < 0 || index >= count)
            throw InvalidPositionException("Array index " + numberToText(index) + " is out of range.");
        return data[index];
    }

    // Const version of operator[] used inside const member functions.
    // It also checks the index before returning the item.
    const T& operator[](int index) const {
        if (index < 0 || index >= count)
            throw InvalidPositionException("Array index " + numberToText(index) + " is out of range.");
        return data[index];
    }

    // Returns how many items are stored right now.
    // Useful for loops and for full/empty checks.
    int size() const { return count; }

    // Tells whether the array has no items.
    // Returns true when count is zero.
    bool isEmpty() const { return count == 0; }
};
