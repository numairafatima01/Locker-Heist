// ==========================================================================
//  main.cpp
//  THE LOCKER HEIST - driver file
//
//  main() creates the score board and the game engine, then keeps asking the
//  engine to run one step. Every exception of the game is caught here.
// ==========================================================================

#include "heist.h"
#include <cstdlib>
#include <ctime>

int main()
{
    // Seed for rand(), so the culprit is different in every run.
    srand((unsigned int)time(0));

    UserInterface::prepareConsole();

    // The score board is created here and only used by the engine (association).
    ScoreBoard scoreBoard("leader/scoreBoard.txt");

    GameEngine* engine = GameEngine::getInstance(&scoreBoard);
    engine->showWelcome();

    bool keepRunning = true;

    while (keepRunning)
    {
        try
        {
            // One menu choice or one game turn.
            keepRunning = engine->runStep();
        }
        catch (GameException& error)
        {
            // Show the problem and continue with the game.
            cout << "\n" << error.getMessage() << "\n\n";

            if (error.isFatal())
            {
                keepRunning = false;
            }
        }
    }

    GameEngine::destroyInstance();

    cout << "\nThank you for playing THE LOCKER HEIST. Goodbye!\n";
    return 0;
}
