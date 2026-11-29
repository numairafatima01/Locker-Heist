// =====================================================================
//  main.cpp  -  Driver file of THE LOCKER HEIST
//  Creates the ScoreBoard and the Singleton GameEngine, then runs the
//  game loop. ALL custom exceptions are caught here.
// =====================================================================
#include "heist.h"

// Program entry point: builds the objects and loops until the player exits.
// Each loop step runs inside try/catch so a bad input never crashes the game.
int main() {
    ScoreBoard board("scoreBoard.txt");              // association target
    GameEngine* engine = GameEngine::getInstance();  // Singleton access
    engine->setScoreBoard(&board);

    while (engine->isRunning()) {
        if (cin.eof()) break;                        // input closed, stop safely
        try {
            engine->runStep();
        }
        catch (const GameException& error) {
            cout << endl << error.what() << endl;    // message starts with HEIST ERROR
            engine->waitForUser();
        }
        catch (...) {
            cout << endl << "HEIST ERROR: unexpected failure, closing the game." << endl;
            break;
        }
    }

    GameEngine::destroyInstance();                   // free the singleton
    return 0;
}
