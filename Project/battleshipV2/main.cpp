/*
 * Author: Jason Garcia
 * Professor: Lehr
 * Project 1 - Battleship
 * Version 8 Revised Version
 */

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <cstring>
#include <fstream>
using namespace std;

const int SIZE = 10;
const int NUM_SHIPS = 5;
const char WATER = '~';
const char SHIP = 'S';
const char HIT = 'X';
const char MISS = 'O';
const char SUNK = '#';

const char HISTORY_FILE[] = "BattleHistory.dat";

struct ShipInfo
{
    char name[16];
    int size;
    int hits;
};

struct GameBoard
{
    char **spaces;
    int **shipID;
    ShipInfo *ships;
    int shots;
    int hits;
};

struct ComputerAI
{
    char **guesses;
};

struct GameRecord
{
    char difficulty[8];
    char winner[9];
    int rounds;
    int playerShots;
    int playerHits;
    int computerShots;
    int computerHits;
};

GameBoard *createBoards(int count);
void allocateBoard(GameBoard *board);
void releaseBoard(GameBoard *board);
void allocateAI(ComputerAI *ai);
void releaseAI(ComputerAI *ai);
GameRecord makeRecord(int difficulty, bool playerWon, int round,
                      const GameBoard &player, const GameBoard &computer);
void saveRecord(const GameRecord &record);
void showRecord(GameRecord record, int number);
void showHistory();
void instructions();
void clearBoard(GameBoard &board);
void clearAI(ComputerAI &ai);
void showBoard(const GameBoard &board, string title, bool hideShips = false);
void showEnemyBoard(const GameBoard &board);
void showShipStatus(const GameBoard &board, string title);
void showStats(const GameBoard &board, string title);
void startGame();
int getMenuChoice();
int getNumber(int min, int max);
char getRow();
bool canPlace(const GameBoard &board, int row, int col,
              int length, char direction);
void placeShip(GameBoard &board, int row, int col,
               int length, char direction, int id);
void manualPlacement(GameBoard &board);
void randomPlacement(GameBoard &board);
bool attack(GameBoard &board, int row, int col,
            string attacker);
void playerTurn(GameBoard &board);
void computerTurn(GameBoard &board, ComputerAI &ai,
                  int difficulty);
void randomAttack(const ComputerAI &ai, int &row, int &col);
bool targetAttack(const ComputerAI &ai, int &row, int &col,
                  bool hard);
void hardAttack(const ComputerAI &ai, int &row, int &col);
void updateAI(ComputerAI &ai, const GameBoard &board,
              int row, int col, bool hit);
bool shipsRemaining(const GameBoard &board);
string difficultyName(int difficulty);

int main()
{
    srand(time(0));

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

    return 0;
}

int getMenuChoice()
{
    int choice;

    while (true)
    {
        cout << "    Your selection: ";

        if (cin >> choice && choice >= 1 && choice <= 4)
        {
            return choice;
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
        if (cin >> number && number >= min && number <= max)
        {
            return number;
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
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        row = toupper(static_cast<unsigned char>(row));

        if (row >= 'A' && row <= 'J')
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

GameBoard *createBoards(int count)
{
    GameBoard *boards = new GameBoard[count];

    for (int i = 0; i < count; i++)
    {
        allocateBoard(&boards[i]);
    }

    return boards;
}

void allocateBoard(GameBoard *board)
{
    board->spaces = new char *[SIZE];
    board->shipID = new int *[SIZE];
    board->ships = new ShipInfo[NUM_SHIPS];

    for (int row = 0; row < SIZE; row++)
    {
        board->spaces[row] = new char[SIZE];
        board->shipID[row] = new int[SIZE];
    }

    clearBoard(*board);
}

void releaseBoard(GameBoard *board)
{
    for (int row = 0; row < SIZE; row++)
    {
        delete [] board->spaces[row];
        delete [] board->shipID[row];
    }

    delete [] board->spaces;
    delete [] board->shipID;
    delete [] board->ships;
}

void allocateAI(ComputerAI *ai)
{
    ai->guesses = new char *[SIZE];

    for (int row = 0; row < SIZE; row++)
    {
        ai->guesses[row] = new char[SIZE];
    }

    clearAI(*ai);
}

void releaseAI(ComputerAI *ai)
{
    for (int row = 0; row < SIZE; row++)
    {
        delete [] ai->guesses[row];
    }

    delete [] ai->guesses;
}

void clearBoard(GameBoard &board)
{
    string names[NUM_SHIPS] =
    {
        "Carrier", "Battleship", "Cruiser",
        "Submarine", "Destroyer"
    };

    int sizes[NUM_SHIPS] = {5, 4, 3, 3, 2};

    board.shots = 0;
    board.hits = 0;

    for (int i = 0; i < NUM_SHIPS; i++)
    {
        strcpy(board.ships[i].name, names[i].c_str());
        board.ships[i].size = sizes[i];
        board.ships[i].hits = 0;
    }

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            board.spaces[row][col] = WATER;
            board.shipID[row][col] = -1;
        }
    }
}

void clearAI(ComputerAI &ai)
{
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            ai.guesses[row][col] = WATER;
        }
    }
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
            char space = board.spaces[row][col];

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

    for (int i = 0; i < NUM_SHIPS; i++)
    {
        cout << "  " << left << setw(14)
             << board.ships[i].name << right;

        if (board.ships[i].hits == board.ships[i].size)
        {
            cout << "SUNK";
        }
        else
        {
            cout << "ACTIVE";
        }

        cout << " (" << board.ships[i].hits
             << "/" << board.ships[i].size << " hits)\n";
    }
}

void showStats(const GameBoard &board, string title)
{
    int misses = board.shots - board.hits;
    double accuracy = 0;

    if (board.shots > 0)
    {
        accuracy = 100.0 * board.hits / board.shots;
    }

    cout << "\n";
    cout << "          " << title << "\n";
    cout << "    -------------------------------\n";
    cout << "  Total Shots:  " << board.shots << "\n";
    cout << "  Total Hits:   " << board.hits << "\n";
    cout << "  Total Misses: " << misses << "\n";
    cout << fixed << setprecision(1);
    cout << "  Accuracy:     " << accuracy << "%\n";
}

bool canPlace(const GameBoard &board, int row, int col,
              int length, char direction)
{
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
    {
        return false;
    }

    if (direction != 'H' && direction != 'V')
    {
        return false;
    }

    for (int i = 0; i < length; i++)
    {
        int r = row;
        int c = col;

        if (direction == 'H')
        {
            c += i;
        }
        else
        {
            r += i;
        }

        if (r >= SIZE || c >= SIZE)
        {
            return false;
        }

        if (board.spaces[r][c] != WATER)
        {
            return false;
        }
    }

    return true;
}

void placeShip(GameBoard &board, int row, int col,
               int length, char direction, int id)
{
    for (int i = 0; i < length; i++)
    {
        if (direction == 'H')
        {
            board.spaces[row][col + i] = SHIP;
            board.shipID[row][col + i] = id;
        }
        else
        {
            board.spaces[row + i][col] = SHIP;
            board.shipID[row + i][col] = id;
        }
    }
}

void manualPlacement(GameBoard &board)
{
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        bool placed = false;

        while (!placed)
        {
            showBoard(board, "YOUR BOARD");

            cout << "\nPlace your " << board.ships[i].name
                 << " (Size " << board.ships[i].size << ")\n";

            char rowLetter = getRow();

            cout << "Enter column (1-10): ";
            int col = getNumber(1, 10) - 1;

            char direction;

            cout << "Direction (H/V): ";
            cin >> direction;
            direction = toupper(
                static_cast<unsigned char>(direction));

            int row = rowLetter - 'A';

            if (canPlace(board, row, col,
                         board.ships[i].size, direction))
            {
                placeShip(board, row, col,
                          board.ships[i].size, direction, i);

                cout << board.ships[i].name << " placed!\n";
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
    for (int i = 0; i < NUM_SHIPS; i++)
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

            if (canPlace(board, row, col,
                         board.ships[i].size, direction))
            {
                placeShip(board, row, col,
                          board.ships[i].size, direction, i);
                placed = true;
            }
        }
    }
}

bool attack(GameBoard &board, int row, int col,
            string attacker)
{
    board.shots++;

    if (board.spaces[row][col] == SHIP)
    {
        board.spaces[row][col] = HIT;
        board.hits++;

        int id = board.shipID[row][col];
        board.ships[id].hits++;

        if (board.ships[id].hits == board.ships[id].size)
        {
            if (attacker == "Player")
            {
                cout << "You sank the computer's "
                     << board.ships[id].name << "!\n";
            }
            else
            {
                cout << "Computer sank your "
                     << board.ships[id].name << "!\n";
            }
        }

        return true;
    }

    board.spaces[row][col] = MISS;
    return false;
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

        if (board.spaces[row][col] == HIT ||
            board.spaces[row][col] == MISS)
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

void randomAttack(const ComputerAI &ai, int &row, int &col)
{
    do
    {
        row = rand() % SIZE;
        col = rand() % SIZE;

    } while (ai.guesses[row][col] != WATER);
}

bool targetAttack(const ComputerAI &ai, int &row, int &col,
                  bool hard)
{
    row = -1;
    col = -1;

    // Hard mode first tries to extend a line of hits.
    if (hard)
    {
        for (int r = 0; r < SIZE && row == -1; r++)
        {
            for (int c = 0; c < SIZE && row == -1; c++)
            {
                if (ai.guesses[r][c] != HIT)
                {
                    continue;
                }

                int dr[4] = {-1, 1, 0, 0};
                int dc[4] = {0, 0, -1, 1};

                for (int i = 0; i < 4 && row == -1; i++)
                {
                    int nr = r + dr[i];
                    int nc = c + dc[i];
                    int backR = r - dr[i];
                    int backC = c - dc[i];

                    if (nr >= 0 && nr < SIZE &&
                        nc >= 0 && nc < SIZE &&
                        backR >= 0 && backR < SIZE &&
                        backC >= 0 && backC < SIZE &&
                        ai.guesses[nr][nc] == WATER &&
                        ai.guesses[backR][backC] == HIT)
                    {
                        row = nr;
                        col = nc;
                    }
                }
            }
        }
    }

    // Search around unfinished hits.
    for (int r = 0; r < SIZE && row == -1; r++)
    {
        for (int c = 0; c < SIZE && row == -1; c++)
        {
            if (ai.guesses[r][c] != HIT)
            {
                continue;
            }

            int nextRow[4] = {r - 1, r + 1, r, r};
            int nextCol[4] = {c, c, c - 1, c + 1};

            for (int i = 0; i < 4 && row == -1; i++)
            {
                int nr = nextRow[i];
                int nc = nextCol[i];

                if (nr >= 0 && nr < SIZE &&
                    nc >= 0 && nc < SIZE &&
                    ai.guesses[nr][nc] == WATER)
                {
                    row = nr;
                    col = nc;
                }
            }
        }
    }

    return row != -1;
}

void hardAttack(const ComputerAI &ai, int &row, int &col)
{
    if (targetAttack(ai, row, col, true))
    {
        return;
    }

    int choicesRow[SIZE * SIZE];
    int choicesCol[SIZE * SIZE];
    int count = 0;

    // Checkerboard searching.
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if ((r + c) % 2 == 0 &&
                ai.guesses[r][c] == WATER)
            {
                choicesRow[count] = r;
                choicesCol[count] = c;
                count++;
            }
        }
    }

    if (count > 0)
    {
        int choice = rand() % count;
        row = choicesRow[choice];
        col = choicesCol[choice];
    }
    else
    {
        randomAttack(ai, row, col);
    }
}

void updateAI(ComputerAI &ai, const GameBoard &board,
              int row, int col, bool hit)
{
    if (!hit)
    {
        ai.guesses[row][col] = MISS;
        return;
    }

    ai.guesses[row][col] = HIT;

    int id = board.shipID[row][col];

    // Mark all known hits on a ship once it sinks.
    if (board.ships[id].hits == board.ships[id].size)
    {
        for (int r = 0; r < SIZE; r++)
        {
            for (int c = 0; c < SIZE; c++)
            {
                if (board.shipID[r][c] == id &&
                    ai.guesses[r][c] == HIT)
                {
                    ai.guesses[r][c] = SUNK;
                }
            }
        }
    }
}

void computerTurn(GameBoard &board, ComputerAI &ai,
                  int difficulty)
{
    cout << "\n";
    cout << "          COMPUTER TURN\n";
    cout << "    -----------------------\n";

    int row = -1;
    int col = -1;

    if (difficulty == 1)
    {
        randomAttack(ai, row, col);
    }
    else if (difficulty == 2)
    {
        if (!targetAttack(ai, row, col, false))
        {
            randomAttack(ai, row, col);
        }
    }
    else
    {
        hardAttack(ai, row, col);
    }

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

bool shipsRemaining(const GameBoard &board)
{
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        if (board.ships[i].hits < board.ships[i].size)
        {
            return true;
        }
    }

    return false;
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
    GameRecord record = {};

    strcpy(record.difficulty, difficultyName(difficulty).c_str());
    strcpy(record.winner, playerWon ? "PLAYER" : "COMPUTER");
    record.rounds = round;
    record.playerShots = computer.shots;
    record.playerHits = computer.hits;
    record.computerShots = player.shots;
    record.computerHits = player.hits;

    return record;
}

void saveRecord(const GameRecord &record)
{
    ofstream outFile(HISTORY_FILE, ios::binary | ios::app);

    if (!outFile)
    {
        cout << "Could not open game history.\n";
        return;
    }

    outFile.write(reinterpret_cast<const char *>(&record), sizeof(record));
    outFile.close();

    if (!outFile)
    {
        cout << "Could not save game results.\n";
    }
    else
    {
        cout << "Game results saved.\n";
    }
}

void showRecord(GameRecord record, int number)
{
    cout << "\nGame " << number << "\n";
    cout << "  Winner: " << record.winner << "\n";
    cout << "  Difficulty: " << record.difficulty << "\n";
    cout << "  Rounds: " << record.rounds << "\n";
    cout << "  Player shots: " << record.playerShots << "\n";
    cout << "  Player hits: " << record.playerHits << "\n";
    cout << "  Computer shots: " << record.computerShots << "\n";
    cout << "  Computer hits: " << record.computerHits << "\n";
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

    while (inFile.read(reinterpret_cast<char *>(&record), sizeof(record)))
    {
        count++;
        record.difficulty[sizeof(record.difficulty) - 1] = '\0';
        record.winner[sizeof(record.winner) - 1] = '\0';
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
        GameBoard *boards = createBoards(2);
        GameBoard &playerBoard = boards[0];
        GameBoard &computerBoard = boards[1];
        ComputerAI ai;
        allocateAI(&ai);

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

            cout << "\nYour shots: " << computerBoard.shots;
            cout << " | Computer shots: " << playerBoard.shots;
            cout << "\n";

            playerTurn(computerBoard);

            if (!shipsRemaining(computerBoard))
            {
                playerWon = true;
                gameOver = true;
            }
            else
            {
                computerTurn(playerBoard, ai, difficulty);

                if (!shipsRemaining(playerBoard))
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

        releaseBoard(&boards[0]);
        releaseBoard(&boards[1]);
        delete [] boards;
        releaseAI(&ai);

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