// Christian Oldnettle
// C++ Fall Semester 2025
// Lab 6: Binary to Decimal Conversion
// Due date: December 2, 2025

#include <iostream>
#include <string>
#include <cstdlib> // Required for rand() function
#include <ctime>   // Required for time() function

using namespace std;

// =========================================================
// GLOBAL CONSTANTS
// =========================================================
const int BOARD_SIZE = 10;
const int NUM_SHIPS = 5;

// =========================================================
// ENUMERATIONS
// =========================================================
enum Direction
{
    HORIZONTAL, // Represents 0
    VERTICAL    // Represents 1
};

// =========================================================
// DATA STRUCTURES
// =========================================================
struct Ship
{
    string name;    // Name (e.g., Carrier)
    int size = 0;       // Total length
    int health = 0;     // Remaining hits allowed
    bool isSunk = true;    // Status flag
};

struct GameBoard
{
    char grid[BOARD_SIZE][BOARD_SIZE];
    int shipID[BOARD_SIZE][BOARD_SIZE];
};

// =========================================================
// FUNCTION PROTOTYPES
// =========================================================
void initializeBoard(GameBoard& board);
void initializeFleet(Ship fleet[]);
void displayBoard(GameBoard board, bool showShips, string title);
void clearScreen();
void showWelcomeMessage();
bool isValidPlacement(GameBoard board, int x, int y, int size, int direction);
void markShipOnBoard(GameBoard& board, int x, int y, int size, int direction, int shipIndex);
void placeComputerShips(GameBoard& board, Ship fleet[]);
void placeUserShips(GameBoard& board, Ship fleet[]);
void userFireTurn(GameBoard& compFleetBoard, GameBoard& userRadarBoard, Ship compFleet[]);
void computerFireTurn(GameBoard& userFleetBoard, GameBoard& compRadarBoard, Ship userFleet[]);
bool checkFleetDestroyed(Ship fleet[]);
void displayGameSummary(bool playerWon);

// =========================================================
// MAIN FUNCTION
// =========================================================

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    int totalWins = 0;
    int totalLosses = 0;
    char playAgain;

    do {
        GameBoard userFleetBoard;
        GameBoard userRadarBoard;
        GameBoard compFleetBoard;
        GameBoard compRadarBoard;

        Ship userFleet[NUM_SHIPS];
        Ship compFleet[NUM_SHIPS];

        initializeBoard(userFleetBoard);
        initializeBoard(userRadarBoard);
        initializeBoard(compFleetBoard);
        initializeBoard(compRadarBoard);
        initializeFleet(userFleet);
        initializeFleet(compFleet);

        showWelcomeMessage();
        placeComputerShips(compFleetBoard, compFleet);
        placeUserShips(userFleetBoard, userFleet);

        bool gameOver = false;
        bool playerWon = false;

        clearScreen();
        cout << "--- ALL SHIPS DEPLOYED. COMMENCE FIRING! ---" << endl;

        while (!gameOver)
        {
            userFireTurn(compFleetBoard, userRadarBoard, compFleet);
            if (checkFleetDestroyed(compFleet))
            {
                gameOver = true;
                playerWon = true;
                totalWins++;
                break;
            }

            computerFireTurn(userFleetBoard, compRadarBoard, userFleet);
            if (checkFleetDestroyed(userFleet))
            {
                gameOver = true;
                playerWon = false;
                totalLosses++;
                break;
            }
        }

        displayGameSummary(playerWon);

        cout << "\n--- CURRENT SESSION STATS ---" << endl;
        cout << "Wins: " << totalWins << " | Losses: " << totalLosses << endl;
        cout << "\nWould you like to play again? (y/n): ";
        cin >> playAgain;

        cin.ignore(1000, '\n');

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "Final Score - Wins: " << totalWins << " Losses: " << totalLosses << endl;
    cout << "Goodbye, Captain!" << endl;

    return 0;
}

// =========================================================
// FUNCTION DEFINITIONS
// =========================================================

void initializeBoard(GameBoard& board)
{
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            board.grid[row][col] = '~';
            board.shipID[row][col] = -1;
        }
    }
}

void initializeFleet(Ship fleet[])
{
    fleet[0].name = "Carrier";    fleet[0].size = 5; fleet[0].health = 5; fleet[0].isSunk = false;
    fleet[1].name = "Battleship"; fleet[1].size = 4; fleet[1].health = 4; fleet[1].isSunk = false;
    fleet[2].name = "Cruiser";    fleet[2].size = 3; fleet[2].health = 3; fleet[2].isSunk = false;
    fleet[3].name = "Submarine";  fleet[3].size = 3; fleet[3].health = 3; fleet[3].isSunk = false;
    fleet[4].name = "Destroyer";  fleet[4].size = 2; fleet[4].health = 2; fleet[4].isSunk = false;
}

void displayBoard(GameBoard board, bool showShips, string title)
{
    cout << "\n--------------------------------------------" << endl;
    cout << "      " << title << endl;
    cout << "--------------------------------------------" << endl;
    cout << "              X AXIS (Columns) " << endl;
    cout << "    1 2 3 4 5 6 7 8 9 10" << endl;
    cout << "   ---------------------" << endl;

    for (int row = 0; row < BOARD_SIZE; row++)
    {
        if (row + 1 < 10) cout << " " << (row + 1) << "| ";
        else cout << (row + 1) << "| ";

        for (int col = 0; col < BOARD_SIZE; col++)
        {
            char cell = board.grid[row][col];
            if (!showShips && cell == '#') cout << "~ ";
            else cout << cell << " ";
        }
        if (row == 4) cout << "  <-- Y AXIS (Rows)";
        cout << endl;
    }
}

bool isValidPlacement(GameBoard board, int x, int y, int size, int direction)
{
    if (direction == HORIZONTAL)
    {
        if (x + size > BOARD_SIZE) return false;
    }
    else
    {
        if (y + size > BOARD_SIZE) return false;
    }

    for (int i = 0; i < size; i++)
    {
        int checkX = (direction == HORIZONTAL) ? x + i : x;
        int checkY = (direction == VERTICAL) ? y + i : y;
        if (board.grid[checkY][checkX] != '~') return false;
    }
    return true;
}

void markShipOnBoard(GameBoard& board, int x, int y, int size, int direction, int shipIndex)
{
    for (int i = 0; i < size; i++)
    {
        int curX = (direction == HORIZONTAL) ? x + i : x;
        int curY = (direction == VERTICAL) ? y + i : y;
        board.grid[curY][curX] = '#';
        board.shipID[curY][curX] = shipIndex;
    }
}

void placeComputerShips(GameBoard& board, Ship fleet[])
{
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        bool success = false;
        while (!success)
        {
            int rx = rand() % BOARD_SIZE;
            int ry = rand() % BOARD_SIZE;
            int rd = rand() % 2;

            if (isValidPlacement(board, rx, ry, fleet[i].size, rd))
            {
                markShipOnBoard(board, rx, ry, fleet[i].size, rd, i);
                success = true;
            }
        }
    }
}

void placeUserShips(GameBoard& board, Ship fleet[])
{
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        bool success = false;
        while (!success)
        {
            displayBoard(board, true, "PLAYER DEPLOYMENT GRID");
            int xIn, yIn, dIn;

            cout << "SHIP " << (i + 1) << " OF " << NUM_SHIPS << endl;
            cout << "Deploying " << fleet[i].name << " (Length: " << fleet[i].size << ")" << endl;
            cout << "Enter X (1-10): "; cin >> xIn;
            cout << "Enter Y (1-10): "; cin >> yIn;
            cout << "Enter Direction (0=Horiz, 1=Vert): "; cin >> dIn;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input. Please use numbers." << endl;
                continue;
            }

            int x = xIn - 1;
            int y = yIn - 1;

            if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && (dIn == 0 || dIn == 1))
            {
                if (isValidPlacement(board, x, y, fleet[i].size, dIn))
                {
                    markShipOnBoard(board, x, y, fleet[i].size, dIn, i);
                    success = true;
                    clearScreen();
                }
                else cout << "Collision or Out of Bounds. Try again." << endl;
            }
            else cout << "Coordinates must be 1-10 and Direction 0-1." << endl;
        }
    }
}

void userFireTurn(GameBoard& compFleetBoard, GameBoard& userRadarBoard, Ship compFleet[])
{
    bool valid = false;
    while (!valid)
    {
        displayBoard(userRadarBoard, false, "YOUR RADAR (ATTACKS ON ENEMY)");
        int xIn, yIn;
        cout << "Enter Attack Target X (1-10): "; cin >> xIn;
        cout << "Enter Attack Target Y (1-10): "; cin >> yIn;

        if (cin.fail())
        {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Invalid input. Use numbers 1-10." << endl;
            continue;
        }

        int x = xIn - 1;
        int y = yIn - 1;

        if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && userRadarBoard.grid[y][x] == '~')
        {
            valid = true;
            if (compFleetBoard.grid[y][x] == '#')
            {
                int sID = compFleetBoard.shipID[y][x];
                cout << "\nDIRECT HIT!" << endl;
                compFleetBoard.grid[y][x] = 'H';
                userRadarBoard.grid[y][x] = 'H';

                compFleet[sID].health--;

                if (compFleet[sID].health == 0)
                {
                    compFleet[sID].isSunk = true;
                    cout << "****************************************" << endl;
                    cout << "   BOOM! You sank their " << compFleet[sID].name << "!" << endl;
                    cout << "****************************************" << endl;
                    cout << "Press Enter to continue...";
                    cin.ignore(1000, '\n'); // Clear the newline from the target input
                    cin.get();             // Wait for Enter
                }
            }
            else
            {
                cout << "\nSPLASH... MISS." << endl;
                compFleetBoard.grid[y][x] = 'M';
                userRadarBoard.grid[y][x] = 'M';
            }
        }
        else cout << "Invalid target or spot already targeted." << endl;
    }
}

void computerFireTurn(GameBoard& userFleetBoard, GameBoard& compRadarBoard, Ship userFleet[])
{
    bool valid = false;
    while (!valid)
    {
        int x = rand() % BOARD_SIZE;
        int y = rand() % BOARD_SIZE;

        if (compRadarBoard.grid[y][x] == '~')
        {
            valid = true;
            cout << "\nEnemy fires at " << (x + 1) << ", " << (y + 1) << "..." << endl;
            if (userFleetBoard.grid[y][x] == '#')
            {
                int sID = userFleetBoard.shipID[y][x];
                cout << "THEY HIT OUR SHIP!" << endl;
                userFleetBoard.grid[y][x] = 'H';
                compRadarBoard.grid[y][x] = 'H';

                userFleet[sID].health--;

                if (userFleet[sID].health == 0)
                {
                    userFleet[sID].isSunk = true;
                    cout << "ALERT: Our " << userFleet[sID].name << " has been sunk!" << endl;
                    cout << "Press Enter to continue...";
                    cin.get(); // Wait for acknowledgment
                }
            }
            else
            {
                cout << "Enemy missed." << endl;
                userFleetBoard.grid[y][x] = 'M';
                compRadarBoard.grid[y][x] = 'M';
            }
        }
    }
    displayBoard(userFleetBoard, true, "YOUR FLEET STATUS");
}

bool checkFleetDestroyed(Ship fleet[])
{
    for (int i = 0; i < NUM_SHIPS; i++)
    {
        if (fleet[i].health > 0) return false;
    }
    return true;
}

void clearScreen()
{
    for (int i = 0; i < 40; i++) cout << endl;
}

void showWelcomeMessage()
{
    cout << "========================================" << endl;
    cout << "    ENEMY SPOTTED! PREPARE THE SHIPS!        " << endl;
    cout << "========================================" << endl;
    cout << "Rules: 5 ships will be deployed." << endl;
    cout << "Target the 10x10 grid using X and Y." << endl;
    cout << "Legend: ~ Water | # Ship | H Hit | M Miss" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Press Enter to start deployment...";
    cin.ignore(1000, '\n');
}

void displayGameSummary(bool playerWon)
{
    if (playerWon) cout << "\n*** CONGRATULATIONS CAPTAIN! THE ENEMY HAS SURRENDERED! ***" << endl;
    else cout << "\n*** MAYDAY! OUR FLEET HAS BEEN ELIMINATED. GAME OVER. ***" << endl;
}