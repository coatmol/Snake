#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <Windows.h>
#include <conio.h>

using namespace std;

// Game constants

const int DIR_UP = 0;
const int DIR_DOWN = 1;
const int DIR_LEFT = 2;
const int DIR_RIGHT = 3;

const int ARROW_UP = 72;
const int ARROW_DOWN = 80;
const int ARROW_LEFT = 75;
const int ARROW_RIGHT = 77;
const int ENTER = 13;

const int COLOR_RED = 31;
const int COLOR_GREEN = 32;
const int COLOR_YELLOW = 33;
const int COLOR_BLUE = 34;
const int START_LEN = 3;

// Function prototypes

void clearScreen();
void sleepMs(int milliseconds);
void goToXY(int x, int y);
void setColor(int color);
void resetColor();
void initRandom();
int readKey();

string getDifficultyString(int difficulty);
void showWelcome(string &playerName);
int getPlayerChoice(int difficulty);
void printHud(int score);

void playGame(int row[], int column[]);
int randomNumber(int min, int max);
int dirFromKey(int key);
void dirToDelta(int dir, int &dRow, int &dCol);
bool isReverse(int currentDir, int newDir);
int speedForDifficulty(int difficulty);
void getWindowSize(int &columns, int &rows);
void initSnake(int row[], int col[]);
void moveSnake(int row[], int col[]);
void drawFrame(int row[], int col[]);
void deleteFirstItemArray(int arr[]);

// Getting window size

void getWindowSize(int &columns, int &rows) {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
	rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

int tempCols, tempRows;
const int COLUMNS = tempCols;
const int ROWS = tempRows; //actual window size that will be used globally

// global pointer declarations

int difficulty = 1, *pDifficulty = &difficulty;
string playerName, *pPlayerName = &playerName;
int highScore = 0, *pHighScore = &highScore;
int score = 0, *pScore = &score;
int dRow, dCol, *pDRow = &dRow, *pDCol = &dCol;
int row[50], column[50]; //initializes the parallel arrays (that indicate position of head), 50 is the max size of the snake 
int direction = DIR_RIGHT, *pDirection = &direction;
int snakeLength, *pSnakeLength = &snakeLength;
int currentPosition = 0, *pCurrentPosition = &currentPosition;

// main

int main() {
	initRandom();

	int choice;
	showWelcome(playerName);
	do {
		choice = getPlayerChoice(difficulty);
		switch (choice) {
			case 49:
				clearScreen();

				playGame(row, column);
				break;
			case 50:
				cout << "Changing difficulty...\n";
				difficulty = difficulty % 3 + 1; // Cycle through difficulties while keeping it between 1 and 3
				clearScreen();
				break;
			case 51:
				exit(0);
			default:
				cout << "Invalid option. Please try again.\n";
				break;
		}
	} while (choice != 3);

    return 0;
}

// Initialized the Random Number Generator
void initRandom()
{
    srand(time(nullptr)); // Seed the RNG based on the current time
}

// Console-related functions

void goToXY(int x, int y) {
	// \033[y;xH moves the cursor to (x, y)
	cout << "\033[" << y << ";" << x << "H" << flush;
}

void setColor(int color) {
	// \033[<color>m sets the text color
	cout << "\033[" << color << "m" << flush;
}

void resetColor() {
	// \033[0m resets the text color to default
	cout << "\033[0m" << flush;
}

void sleepMs(int milliseconds) {
    Sleep(milliseconds);
}

int readKey() {
	int input;
	if (kbhit()) {
		input = getch();
		if (input == 0 || input == 224) {
			return getch();
		} else {
			return input;
		}
	}
	return -1;
}

// Main loop functions

void clearScreen() {
    // \033[2J clears the screen, \033[1;1H moves the cursor to the top-left
    cout << "\033[2J\033[1;1H" << flush;
}

string getDifficultyString(int difficulty) {
	switch (difficulty) {
		case 1: return "Easy";
		case 2: return "Medium";
		case 3: return "Hard";
		default: return "Unknown";
	}
}

void showWelcome(string &playerName) {
	clrscr();
	cout << "===============================\n";
	cout << "           SNAKE GAME\n";
	cout << "===============================\n";
	cout << "High score: " << *pHighScore << "\n\n";

	while (true) {
		cout << "Enter your name: ";
		getline(cin, playerName);

		bool blank = true;
		for (int i = 0; i < (int)playerName.size(); i++) {
			if (playerName[i] != ' ') {
				blank = false;
			}
		}
		if (!blank) {
			break;
		}
		cout << "Name cannot be empty.\n";
	}

	cout << "\nGood luck, " << playerName << "!\n\n";
}

int getPlayerChoice(int difficulty) {
	cout << "Welcome to Snake Game!\n";
	cout << "1. Start Game\n";
	cout << "2. Change difficulty [current difficulty: " << getDifficultyString(difficulty) << "]\n";
	cout << "3. Exit\n";
	int choice;
	do {
		cout << "Please select an option: ";
		choice = getch();
	} while (choice != 49 || choice != 50 || choice != 51); // 49, 50, and 51 are the code for one, two and three
	return choice;
}

void playGame(int row[], int column[]) {
	while (true) {
		initSnake(row, column);
		moveSnake(row, column);
		drawFrame(row, column);
		sleepMs(speedForDifficulty(*pDifficulty));
	}
}

// Generates a random number from min-max
int randomNumber(int min, int max)
{
    int random_num = rand() % (max - min + 1) + min;
    return random_num;
}

void printHud() {
	goToXY(1, 1);
	cout << *pPlayerName;
	cout << " | Score: " << *pScore;
	cout << " | High Score: " << *pHighScore;
	setColor(*pDifficulty == 3 ? COLOR_RED : COLOR_YELLOW);
	cout << " | Difficulty: " << getDifficultyString(*pDifficulty) << "\n";
	resetColor(); // Reset the color
}

// Returns the direction based on the key pressed. Returns -1 if the key is invalid.
int dirFromKey(int key) {
	switch (key) {
	case ARROW_UP:
		return DIR_UP;
	case ARROW_DOWN:
		return DIR_DOWN;
	case ARROW_LEFT:
		return DIR_LEFT;
	case ARROW_RIGHT:
		return DIR_RIGHT;
	default:
		return -1; // Invalid key
	}
}

//dRow means change in row, thus the new row position = row + dRow
void dirToDelta(int dir, int &dRow, int &dCol) {
	switch (dir) {
		case DIR_UP: dRow = -1, dCol = 0; break;
		case DIR_RIGHT: dRow = 0, dCol = 1; break;
		case DIR_DOWN: dRow = 1, dCol = 0; break;
		case DIR_LEFT: dRow = 0, dCol = -1; break;
	}
}

// Returns true if the new direction is the reverse of the current direction. (Use to prevent the snake from reversing into itself)
bool isReverse(int currentDir, int newDir) {
	if (currentDir == DIR_UP && newDir == DIR_DOWN) return true;
	if (currentDir == DIR_DOWN && newDir == DIR_UP) return true;
	if (currentDir == DIR_LEFT && newDir == DIR_RIGHT) return true;
	if (currentDir == DIR_RIGHT && newDir == DIR_LEFT) return true;
	return false;
}

int speedForDifficulty(int difficulty) {
	switch (difficulty) {
	case 1: return 200; // Easy
	case 2: return 150; // Medium
	case 3: return 100; // Hard
	default: return 200; // Default to Easy if invalid
	}
}

void initSnake(int row[], int column[]) {
	*pCurrentPosition = 0;
	*pSnakeLength = 3;
	row[*pCurrentPosition] = ROWS / 2; 
	column[*pCurrentPosition] = COLUMNS / 2;
	*pDCol = 1; //sets the initial direction to the right	
}

void drawFrame(int row[], int col[]) {
	clearScreen();
	printHud();
	int n = sizeof(row) / sizeof(row[0]);

	for(int i = 1; i <= ROWS; i++) { // starts from the second row (to not overwrite HUD)
		for(int j = 0; j <= COLUMNS; j++) {
			for (int k = *pCurrentPosition; k >= 0; k--) {
				if (j == col[k] && i == row[k]) {
					cout << "*";
				} else {
					cout << " ";
				}
			}
		}
	}
}


void moveSnake(int row[], int column[]) {
	row[*pCurrentPosition+1] = row[*pCurrentPosition] + *pDRow;
	column[*pCurrentPosition+1] = column[*pCurrentPosition] + *pDCol;
	*pCurrentPosition += 1;
	if ((*pCurrentPosition + 1 - *pSnakeLength) == 1) {
		deleteFirstItemArray(row);
		deleteFirstItemArray(column);

	}
}

void deleteFirstItemArray(int arr[]) {
	int n = sizeof(arr) / sizeof(arr[0]);
	for (int i = 0; i < n; i++) {
		n -= 1;
		if (i == 0) {
			for (int j = i; j < n; j++) {
				arr[j] = arr[j + 1];
				
			}
			break;
		}
	}
}
