# The Locker Heist (CL1004 - OOP Project, Fall 2026)

Console detective game in C++ (3 files: `heist.h`, `heist.cpp`, `main.cpp`).

## Team
| Name | Roll No | Modules |
|------|---------|---------|
| Student 1 | 25F-3067 | (1,4,5,8,11)|
| Student 2 | 25F-3063 | ( 2,3,6,7,9,10,12,13,14) |

## How to build and run
**Visual Studio:** create an empty C++ console project, add the 3 files, build and run.
Set the working directory (Debugging -> Working Directory) to the folder that holds the
`.txt` files, because the game opens them by relative path.

**g++:** `g++ -std=c++11 -o heist heist.cpp main.cpp` then `./heist`

Files that must sit next to the program: `clue.txt`, `locations.txt`, `characters.txt`,
`rules.txt`, `about.txt` and the folder `leader/` with `scoreBoard.txt`.

## Design decisions (deviations / clarifications of the manual)
- A **wrong turn** (-5 credibility, turn used) is: searching/interviewing again, asking a person
  who refuses (credibility too low), or accusing an innocent suspect.
- A **wrong word** costs -10 credibility and one turn.
- Accusing is allowed only after both words are solved (otherwise no turn is used).
- Viewing the board never uses a turn. Choosing "No" on a repeat question uses no turn.
- Quit returns to the main menu and saves no score.
- `characters.txt` has 8 lines (victim + 7 suspects), as in the given sample.
- Raw DMA code of Cottage, Scrabble and TileRack is kept as comments after the DynamicArray version.

## Known limitations
- The detective nationality is fixed.
- Console box drawing needs a UTF-8 capable console.
- Data files must follow the given column format exactly.
- No save/load of a game in progress.
