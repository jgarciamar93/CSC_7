/*
 * Author: Jason Garcia
 * Professor: Lehr
 * Project 2 - Battleship
 * Final Version
 */

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include "Range.h"
#include "GameBoard.h"
#include "ComputerAI.h"
#include "EasyAI.h"
#include "MediumAI.h"
#include "HardAI.h"
#include "GameRecord.h"
using namespace std;

const int SIZE = GameBoard::getBoardSize();
const char WATER = '~';
const char SHIP = 'S';
const char HIT = 'X';
const char MISS = 'O';
const char SUNK = '#';

const char HISTORY_FILE[] = "BattleHistory.dat";

GameRecord makeRecord(int difficulty, bool playerWon, int round,
                      const GameBoard &player, const GameBoard &computer);
void saveRecord(const GameRecord &record);
void showRecord(GameRecord record, int number);
void showHistory();
void instructions();
void showBoard(const GameBoard &board, string title, bool hideShips = false);
void showEnemyBoard(const GameBoard &board);
void showShipStatus(const GameBoard &board, string title);
void showStats(const GameBoard &board, string title);
void startGame();
int getMenuChoice();
int getNumber(int min, int max);
char getRow();
void manualPlacement(GameBoard &board);
void randomPlacement(GameBoard &board);
bool attack(GameBoard &board, int row, int col,
            string attacker);
void playerTurn(GameBoard &board);
void computerTurn(GameBoard &board, ComputerAI &ai);
void updateAI(ComputerAI &ai, const GameBoard &board,
              int row, int col, bool hit);
string difficultyName(int difficulty);

int main()
{
    srand(time(0));

    try
    {
        int choice;

        do
        {
            cout << "\n";
            cout << "          BATTLESHIP\n";
            cout << "    -----------------------\n";
            cout << "\n";
            cout << "          MAIN MENU\n";
            cout << "\n";
            cout << "       01 / START GAME\n";
            cout << "       02 / HOW TO PLAY\n";
            cout << "       03 / QUIT\n";
            cout << "       04 / GAME HISTORY\n";
            cout << "\n";
            cout << "    -----------------------\n";

            choice = getMenuChoice();

            switch (choice)
            {
                case 1:
                    startGame();
                    break;

                case 2:
                    instructions();
                    break;

                case 3:
                    cout << "\nThanks for playing Battleship!\n";
                    break;

                case 4:
                    showHistory();
                    break;
            }

        } while (choice != 3);
    }
    catch (const exception &error)
    {
        cerr << "\n" << error.what() << "\n";
        return 1;
    }

    return 0;
}

int getMenuChoice()
{
    int choice;

    while (true)
    {
        cout << "    Your selection: ";

        if (cin >> choice && inRange(choice, 1, 4))
        {
            return choice;
        }

        if (cin.eof() || cin.bad())
        {
            throw runtime_error("Input ended. Exiting Battleship.");
        }

        cout << "    Invalid choice. Enter 1, 2, 3, or 4.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int getNumber(int min, int max)
{
    int number;

    while (true)
    {
        if (cin >> number && inRange(number, min, max))
        {
            return number;
        }

        if (cin.eof() || cin.bad())
        {
            throw runtime_error("Input ended. Exiting Battleship.");
        }

        cout << "Invalid choice. Enter " << min
             << "-" << max << ": ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

char getRow()
{
    char row;

    while (true)
    {
        cout << "Enter row (A-J): ";
        cin >> row;

        if (!cin)
        {
            if (cin.eof() || cin.bad())
            {
                throw runtime_error("Input ended. Exiting Battleship.");
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        row = toupper(static_cast<unsigned char>(row));

        if (inRange(row, 'A', 'J'))
        {
            return row;
        }

        cout << "Invalid row. Try again.\n";
    }
}

void instructions()
{
    cout << "\n";
    cout << "          HOW TO PLAY\n";
    cout << "    -----------------------\n";
    cout << "\n";
    cout << "Battleship is played on two 10 x 10 grids.\n";
    cout << "Each player has five ships:\n";
    cout << "\n";
    cout << "  Carrier       - 5 spaces\n";
    cout << "  Battleship    - 4 spaces\n";
    cout << "  Cruiser       - 3 spaces\n";
    cout << "  Submarine     - 3 spaces\n";
    cout << "  Destroyer     - 2 spaces\n";
    cout << "\n";
    cout << "Ships can be placed horizontally or vertically.\n";
    cout << "Choose manual or random ship placement.\n";
    cout << "Players take turns attacking a location.\n";
    cout << "\n";
    cout << "  S = Your ship\n";
    cout << "  ~ = Water or unknown location\n";
    cout << "  X = Hit\n";
    cout << "  O = Miss\n";
    cout << "\n";
    cout << "DIFFICULTY LEVELS:\n";
    cout << "  Easy   - Random computer attacks\n";
    cout << "  Medium - Computer targets nearby spaces\n";
    cout << "  Hard   - Computer uses advanced searching\n";
    cout << "\n";
    cout << "A ship sinks when all its spaces are hit.\n";
    cout << "The first player to sink all enemy ships wins.\n";
    cout << "    -----------------------\n";
}

void showBoard(const GameBoard &board, string title, bool hideShips)
{
    cout << "\n";
    cout << "          " << title << "\n";
    cout << "    -------------------------------\n";
    cout << "    ";

    for (int col = 1; col <= SIZE; col++)
    {
        cout << setw(3) << col;
    }

    cout << "\n";

    for (int row = 0; row < SIZE; row++)
    {
        cout << " " << char('A' + row) << "  ";

        for (int col = 0; col < SIZE; col++)
        {
            char space = board.getSpace(row, col);

            if (hideShips && space == SHIP)
            {
                space = WATER;
            }

            cout << setw(3) << space;
        }

        cout << "\n";
    }
}

void showEnemyBoard(const GameBoard &board)
{
    showBoard(board, "COMPUTER BOARD", true);
}

void showShipStatus(const GameBoard &board, string title)
{
    cout << "\n";
    cout << "          " << title << "\n";
    cout << "    -------------------------------\n";

    for (int i = 0; i < Fleet::getShipCount(); i++)
    {
        ShipInfo ship(board.getShip(i));
        cout << ship << "\n";
    }
}

void showStats(const GameBoard &board, string title)
{
    int misses = board.getMisses();
    double accuracy = board.getAccuracy();

    cout << "\n";
    cout << "          " << title << "\n";
    cout << "    -------------------------------\n";
    cout << "  Total Shots:  " << board.getShots() << "\n";
    cout << "  Total Hits:   " << board.getHits() << "\n";
    cout << "  Total Misses: " << misses << "\n";
    cout << fixed << setprecision(1);
    cout << "  Accuracy:     " << accuracy << "%\n";
}

void manualPlacement(GameBoard &board)
{
    for (int i = 0; i < Fleet::getShipCount(); i++)
    {
        bool placed = false;

        while (!placed)
        {
            showBoard(board, "YOUR BOARD");

            cout << "\nPlace your " << board.getShip(i).getName()
                 << " (Size " << board.getShip(i).getSize() << ")\n";

            char rowLetter = getRow();

            cout << "Enter column (1-10): ";
            int col = getNumber(1, 10) - 1;

            char direction;

            cout << "Direction (H/V): ";
            if (!(cin >> direction))
            {
                throw runtime_error("Input ended. Exiting Battleship.");
            }
            direction = toupper(
                static_cast<unsigned char>(direction));

            int row = rowLetter - 'A';

            if (board.canPlace(row, col,
                         board.getShip(i).getSize(), direction))
            {
                board.placeShip(row, col,
                          board.getShip(i).getSize(), direction, i);

                cout << board.getShip(i).getName() << " placed!\n";
                placed = true;
            }
            else
            {
                cout << "Invalid placement or ships overlap.\n";
                cout << "Please try again.\n";
            }
        }
    }
}

void randomPlacement(GameBoard &board)
{
    for (int i = 0; i < Fleet::getShipCount(); i++)
    {
        bool placed = false;

        while (!placed)
        {
            int row = rand() % SIZE;
            int col = rand() % SIZE;
            char direction;

            if (rand() % 2 == 0)
            {
                direction = 'H';
            }
            else
            {
                direction = 'V';
            }

            if (board.canPlace(row, col,
                         board.getShip(i).getSize(), direction))
            {
                board.placeShip(row, col,
                          board.getShip(i).getSize(), direction, i);
                placed = true;
            }
        }
    }
}

bool attack(GameBoard &board, int row, int col,
            string attacker)
{
    bool hit = board.receiveAttack(row, col);

    if (hit)
    {
        int id = board.getShipID(row, col);

        if (board.getShip(id).isSunk())
        {
            if (attacker == "Player")
            {
                cout << "You sank the computer's "
                     << board.getShip(id).getName() << "!\n";
            }
            else
            {
                cout << "Computer sank your "
                     << board.getShip(id).getName() << "!\n";
            }
        }
    }

    return hit;
}

void playerTurn(GameBoard &board)
{
    cout << "\n";
    cout << "          YOUR TURN\n";
    cout << "    -----------------------\n";

    int row;
    int col;

    while (true)
    {
        char rowLetter = getRow();
        row = rowLetter - 'A';

        cout << "Enter column (1-10): ";
        col = getNumber(1, 10) - 1;

        if (board.alreadyAttacked(row, col))
        {
            cout << "You already attacked this location.\n";
            cout << "Please choose another location.\n";
        }
        else
        {
            break;
        }
    }

    if (attack(board, row, col, "Player"))
    {
        cout << "Direct hit!\n";
    }
    else
    {
        cout << "You missed!\n";
    }
}

void updateAI(ComputerAI &ai, const GameBoard &board,
              int row, int col, bool hit)
{
    if (!hit)
    {
        ai.setGuess(row, col, MISS);
        return;
    }

    ai.setGuess(row, col, HIT);

    int id = board.getShipID(row, col);

    // Mark all known hits on a ship once it sinks.
    if (board.getShip(id).isSunk())
    {
        for (int r = 0; r < SIZE; r++)
        {
            for (int c = 0; c < SIZE; c++)
            {
                if (board.getShipID(r, c) == id &&
                    ai.getGuess(r, c) == HIT)
                {
                    ai.setGuess(r, c, SUNK);
                }
            }
        }
    }
}

void computerTurn(GameBoard &board, ComputerAI &ai)
{
    cout << "\n";
    cout << "          COMPUTER TURN\n";
    cout << "    -----------------------\n";

    int row = -1;
    int col = -1;

    ai.chooseAttack(row, col);

    cout << "Computer attacks "
         << char('A' + row) << col + 1 << ".\n";

    bool hit = attack(board, row, col, "Computer");

    updateAI(ai, board, row, col, hit);

    if (hit)
    {
        cout << "Computer scored a hit!\n";
    }
    else
    {
        cout << "Computer missed!\n";
    }
}

string difficultyName(int difficulty)
{
    if (difficulty == 1)
    {
        return "EASY";
    }
    else if (difficulty == 2)
    {
        return "MEDIUM";
    }

    return "HARD";
}

GameRecord makeRecord(int difficulty, bool playerWon, int round,
                      const GameBoard &player, const GameBoard &computer)
{
    return GameRecord(difficultyName(difficulty),
                      playerWon ? "PLAYER" : "COMPUTER", round,
                      computer.getShots(), computer.getHits(),
                      player.getShots(), player.getHits());
}

void saveRecord(const GameRecord &record)
{
    try
    {
        ofstream outFile(HISTORY_FILE, ios::binary | ios::app);

        if (!outFile)
        {
            throw runtime_error("Could not open game history.");
        }

        record.write(outFile);
        outFile.close();

        if (!outFile)
        {
            throw runtime_error("Could not save game results.");
        }

        cout << "Game results saved.\n";
    }
    catch (const runtime_error &error)
    {
        cout << error.what() << "\n";
    }
}

void showRecord(GameRecord record, int number)
{
    cout << "\nGame " << number << "\n";
    cout << "  Winner: " << record.getWinner() << "\n";
    cout << "  Difficulty: " << record.getDifficulty() << "\n";
    cout << "  Rounds: " << record.getRounds() << "\n";
    cout << "  Player shots: " << record.getPlayerShots() << "\n";
    cout << "  Player hits: " << record.getPlayerHits() << "\n";
    cout << "  Computer shots: " << record.getComputerShots() << "\n";
    cout << "  Computer hits: " << record.getComputerHits() << "\n";
}

void showHistory()
{
    ifstream inFile(HISTORY_FILE, ios::binary);

    cout << "\n          GAME HISTORY\n";
    cout << "    -------------------------------\n";

    if (!inFile)
    {
        cout << "No game history found.\n";
        return;
    }

    GameRecord record;
    int count = 0;

    while (record.read(inFile))
    {
        count++;
        showRecord(record, count);
    }

    if (count == 0)
    {
        cout << "No completed games found.\n";
    }

    if (inFile.bad() || inFile.gcount() != 0)
    {
        cout << "Game history has an incomplete or unreadable record.\n";
    }

    inFile.close();
}

void startGame()
{
    int playAgain;

    do
    {
        GameBoard boards[2];
        GameBoard &playerBoard = boards[0];
        GameBoard &computerBoard = boards[1];


        cout << "\n";
        cout << "          GAME STARTING...\n";
        cout << "    -------------------------------\n";

        cout << "\n";
        cout << "          SELECT DIFFICULTY\n";
        cout << "    -----------------------\n";
        cout << "\n";
        cout << "       01 / EASY\n";
        cout << "       02 / MEDIUM\n";
        cout << "       03 / HARD\n";
        cout << "\n";
        cout << "    -----------------------\n";
        cout << "    Your selection: ";

        int difficulty = getNumber(1, 3);

        EasyAI easy;
        MediumAI medium;
        HardAI hard;
        ComputerAI *computerAI[3] = {&easy, &medium, &hard};
        ComputerAI &ai = *computerAI[difficulty - 1];

        cout << "\n";
        cout << "          SHIP PLACEMENT\n";
        cout << "    -----------------------\n";
        cout << "\n";
        cout << "       01 / MANUAL PLACEMENT\n";
        cout << "       02 / RANDOM PLACEMENT\n";
        cout << "\n";
        cout << "    -----------------------\n";
        cout << "    Your selection: ";

        int choice = getNumber(1, 2);

        if (choice == 1)
        {
            manualPlacement(playerBoard);
        }
        else
        {
            randomPlacement(playerBoard);
            cout << "\nYour ships were placed randomly!\n";
        }

        randomPlacement(computerBoard);

        cout << "\nAll ships are ready!\n";
        cout << "Battle starting...\n";

        bool gameOver = false;
        bool playerWon = false;
        int round = 1;

        while (!gameOver)
        {
            cout << "\n";
            cout << "          ROUND " << round << "\n";
            cout << "    -------------------------------\n";

            showBoard(playerBoard, "YOUR BOARD");
            showEnemyBoard(computerBoard);

            showShipStatus(playerBoard, "YOUR SHIP STATUS");
            showShipStatus(computerBoard, "ENEMY SHIP STATUS");

            cout << "\nYour shots: " << computerBoard.getShots();
            cout << " | Computer shots: " << playerBoard.getShots();
            cout << "\n";

            playerTurn(computerBoard);

            if (!computerBoard.shipsRemaining())
            {
                playerWon = true;
                gameOver = true;
            }
            else
            {
                computerTurn(playerBoard, ai);

                if (!playerBoard.shipsRemaining())
                {
                    gameOver = true;
                }
            }

            if (!gameOver)
            {
                round++;
            }
        }

        cout << "\n";
        cout << "          FINAL RESULTS\n";
        cout << "    -------------------------------\n";

        if (playerWon)
        {
            cout << "          YOU WIN!\n";
        }
        else
        {
            cout << "          COMPUTER WINS!\n";
        }

        cout << "\n";
        cout << "  Difficulty: " << difficultyName(difficulty) << "\n";
        cout << "  Rounds Played: " << round << "\n";

        showStats(computerBoard, "YOUR GAME STATISTICS");
        showStats(playerBoard, "COMPUTER GAME STATISTICS");

        showBoard(playerBoard, "YOUR FINAL BOARD");
        showEnemyBoard(computerBoard);

        showShipStatus(playerBoard, "YOUR FINAL SHIP STATUS");
        showShipStatus(computerBoard, "ENEMY FINAL SHIP STATUS");

        GameRecord record = makeRecord(difficulty, playerWon, round,
                                       playerBoard, computerBoard);
        saveRecord(record);

        cout << "\n";
        cout << "          PLAY AGAIN?\n";
        cout << "    -----------------------\n";
        cout << "\n";
        cout << "       01 / PLAY AGAIN\n";
        cout << "       02 / MAIN MENU\n";
        cout << "\n";
        cout << "    -----------------------\n";
        cout << "    Your selection: ";

        playAgain = getNumber(1, 2);

    } while (playAgain == 1);

    cout << "Returning to main menu.";
}
