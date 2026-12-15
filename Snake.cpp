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

const int KEY_UP = 72;
const int KEY_DOWN = 80;
const int KEY_LEFT = 75;
const int KEY_RIGHT = 77;

const int COLOR_RED = 31;
const int COLOR_GREEN = 32;
const int COLOR_YELLOW = 33;
const int COLOR_BLUE = 34;

// Function prototypes

void clearScreen();
void sleepMs(int milliseconds);
void goToXY(int x, int y);
void setColor(int color);
void resetColor();
void initRandom();
int readKey();

string getDifficultyString(int difficulty);
void showWelcome(string& playerName, int highScore);
int showMenu(int difficulty);
void printHud(string& playerName, int score, int highScore, int difficulty);

void playGame(string& playerName, int& highScore, int difficulty);
int randomNumber(int min, int max);
int dirFromKey(int key);
void dirToDelta(int dir, int &dRow, int &dCol);
bool isReverse(int currentDir, int newDir);
int speedForDifficulty(int difficulty);

int main()
{
	int difficulty = 1;
	string playerName;
	int highScore = 0;
	int dRow, dCol;
	int direction = DIR_RIGHT;

	initRandom();

	int choice;
	showWelcome(playerName, highScore);
	do {
		choice = showMenu(difficulty);
		switch (choice) {
		case 1:
			clearScreen();

			playGame(playerName, highScore, difficulty);
			break;
		case 2:
			cout << "Changing difficulty...\n";
			difficulty = difficulty % 3 + 1; // Cycle through difficulties while keeping it between 1 and 3
			clearScreen();
			break;
		case 3:
			cout << "Exiting the game. Goodbye!\n";
			break;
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

void clearScreen() {
    // \033[2J clears the screen, \033[1;1H moves the cursor to the top-left
    cout << "\033[2J\033[1;1H" << flush;
}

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
	if (_kbhit()) {
		return _getch();
	}
	return -1;
}

// Main loop functions

string getDifficultyString(int difficulty) {
	switch (difficulty) {
		case 1: return "Easy";
		case 2: return "Medium";
		case 3: return "Hard";
		default: return "Unknown";
	}
}

void showWelcome(string& playerName, int highScore) {
	clearScreen();
	cout << "===============================\n";
	cout << "           SNAKE GAME\n";
	cout << "===============================\n";
	cout << "High score: " << highScore << "\n\n";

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

int showMenu(int difficulty) {
	cout << "Welcome to Snake Game!\n";
	cout << "1. Start Game\n";
	cout << "2. Difficulty [" << getDifficultyString(difficulty) << "]\n";
	cout << "3. Exit\n";
	int choice;
	while (true) {
		cout << "Please select an option: ";
		if (cin >> choice && choice >= 1 && choice <= 3) return choice;
		cin.clear(); // Clear the error flag on cin if a non-integer is entered
		cin.ignore(1000, '\n'); // Ignore the rest of the line to avoid infinite loop on invalid input
		cout << "Enter 1, 2 or 3.\n";
	}
}

void playGame(string& playerName, int& highScore, int difficulty)
{
	int score = 0;

	while (true) {
		printHud(playerName, score, highScore, difficulty);
		score++; // Simulate score increment for demonstration purposes
		// Simulate game processing
		sleepMs(speedForDifficulty(difficulty));
	}
}

// Generates a random number from min-max
int randomNumber(int min, int max)
{
    int random_num = rand() % (max - min + 1) + min;
    return random_num;
}

void printHud(string& playerName, int score, int highScore, int difficulty) {
	goToXY(1, 1);
	cout << playerName;
	cout << " | Score: " << score;
	cout << " | High Score: " << highScore;
	setColor(difficulty == 3 ? COLOR_RED : COLOR_YELLOW);
	cout << " | Difficulty: " << getDifficultyString(difficulty) << "\n";
	resetColor(); // Reset the color
}

// Returns the direction based on the key pressed. Returns -1 if the key is invalid.
int dirFromKey(int key) {
	switch (key) {
	case KEY_UP:
	case 'w':
		return DIR_UP;
	case KEY_DOWN:
	case 's':
		return DIR_DOWN;
	case KEY_LEFT:
	case 'a':
		return DIR_LEFT;
	case KEY_RIGHT:
	case 'd':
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
