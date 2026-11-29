// =====================================================================
//  SMALL HELPERS (visible only inside this file)
// =====================================================================

// Clears the console screen using the command of the current OS.
// We utilize it to keep the output clean and fancy.
static void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Prints a title inside a fancy box of fixed width.
// The title is centered so every screen looks the same.
static void printBanner(const string& title) {
    const int width = 50;
    int pad = (width - (int)title.length()) / 2;
    if (pad < 0) pad = 0;
    int rest = width - pad - (int)title.length();
    if (rest < 0) rest = 0;
    cout << "+" << string(width, '=') << "+" << endl;
    cout << "|" << string(pad, ' ') << title << string(rest, ' ') << "|" << endl;
    cout << "+" << string(width, '=') << "+" << endl;
}

// Reads one full line from the keyboard and trims the spaces.
// Throws an exception if the input stream is closed.
static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        throw GameException("Input stream closed.");
    }
    return trimText(line);
}

// Reads an integer between low and high (both included).
// Anything else throws InvalidInputException.
static int readInt(const string& prompt, int low, int high) {
    string text = readLine(prompt);
    bool allDigits = !text.empty();
    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') allDigits = false;
    }
    if (!allDigits) {
        throw InvalidInputException("Please enter a number between " + numberToText(low) +
                                    " and " + numberToText(high) + ".");
    }
    int value = parseNumber(text);
    if (value < low || value > high) {
        throw InvalidInputException("Please enter a number between " + numberToText(low) +
                                    " and " + numberToText(high) + ".");
    }
    return value;
}

// Reads a Y/N answer from the player.
// Returns true for Y and false for N, otherwise throws.
static bool readYesNo(const string& prompt) {
    string text = upperText(readLine(prompt));
    if (text == "Y") return true;
    if (text == "N") return false;
    throw InvalidInputException("Please answer with Y or N.");
}

// Pads a text with spaces on the right up to the given width.
// Used to print neat table columns on the score board.
static string padText(const string& text, int width) {
    string result = text;
    while ((int)result.length() < width) result += ' ';
    return result;
}

// =====================================================================
//  UTILITY FUNCTIONS
// =====================================================================

// Removes spaces, tabs and line endings from both sides of a text.
// We utilize it on every field read from the .txt files.
string trimText(const string& text) {
    int start = 0;
    int end = (int)text.length() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' ||
                            text[start] == '\r' || text[start] == '\n')) start++;
    while (end >= start && (text[end] == ' ' || text[end] == '\t' ||
                            text[end] == '\r' || text[end] == '\n')) end--;
    return text.substr(start, end - start + 1);
}

// Converts every lowercase letter of the text to uppercase.
// Words and answers are compared in uppercase only.
string upperText(const string& text) {
    string result = text;
    for (size_t i = 0; i < result.length(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z') result[i] = (char)(result[i] - 'a' + 'A');
    }
    return result;
}

// Converts a non-negative integer into text without using STL helpers.
// Negative numbers are handled by adding a minus sign.
string numberToText(int number) {
    if (number == 0) return "0";
    bool negative = number < 0;
    if (negative) number = -number;
    string digits = "";
    while (number > 0) {
        digits = (char)('0' + number % 10) + digits;
        number /= 10;
    }
    return negative ? "-" + digits : digits;
}

// Converts a text made of digits into an integer.
// Throws InvalidInputException if a non-digit is found.
int parseNumber(const string& text) {
    string clean = trimText(text);
    if (clean.empty()) throw InvalidInputException("A number was expected but nothing was found.");
    int value = 0;
    for (size_t i = 0; i < clean.length(); i++) {
        if (clean[i] < '0' || clean[i] > '9')
            throw InvalidInputException("'" + clean + "' is not a valid number.");
        value = value * 10 + (clean[i] - '0');
    }
    return value;
}

// Splits a line like "| a | b | c |" into trimmed fields.
// Returns how many fields were found (at most maxFields).
int splitFields(const string& line, string fields[], int maxFields) {
    string clean = trimText(line);
    if (!clean.empty() && clean[0] == '|') clean = clean.substr(1);
    if (!clean.empty() && clean[clean.length() - 1] == '|') clean = clean.substr(0, clean.length() - 1);
    int count = 0;
    string current = "";
    for (size_t i = 0; i <= clean.length(); i++) {
        if (i == clean.length() || clean[i] == '|') {
            if (count < maxFields) fields[count++] = trimText(current);
            current = "";
        } else {
            current += clean[i];
        }
    }
    return count;
}
