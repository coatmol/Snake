#include <iostream>
#include <string>
#include <Windows.h>
#include <conio.h>

using namespace std;

#define DIR_UP 0
#define DIR_DOWN 1
#define DIR_LEFT 2
#define DIR_RIGHT 3

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_W 119
#define KEY_S 115
#define KEY_A 97
#define KEY_D 100

// Function prototypes

void clearScreen();
void sleepMs(int milliseconds);
int readKey();

string getDifficultyString(int difficulty);
void showWelcome(string& playerName, int highScore);
int showMenu(int difficulty);
int dirFromKey(int key);
void dirToDelta(int dir, int &dRow, int &dCol);

int main()
{
	int difficulty = 1;
	string playerName;
	int highScore = 0;
	int dRow, dCol;

	int choice;
	showWelcome(playerName, highScore);
	do {
		choice = showMenu(difficulty);
		switch (choice) {
		case 1:
			clearScreen();

			cout << "Game is running... Press 'q' to quit.\n";
			while (true) {
				int key = readKey();
				int direction = dirFromKey(key);
				if (direction != -1) {
					cout << "Direction changed to: " << direction << "\n";
				}
				if (key == 'q') {
					cout << "Quitting the game...\n";
					break;
				}
				// Simulate game processing
				sleepMs(100);
			}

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

// Console-related functions

void clearScreen() {
    // \033[2J clears the screen, \033[1;1H moves the cursor to the top-left
    cout << "\033[2J\033[1;1H" << flush;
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

int dirFromKey(int key) {
	switch (key) {
	case KEY_UP:
	case KEY_W:
		return DIR_UP;
	case KEY_DOWN:
	case KEY_S:
		return DIR_DOWN;
	case KEY_LEFT:
	case KEY_A:
		return DIR_LEFT;
	case KEY_RIGHT:
	case KEY_D:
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
		case DIR_LEFT: dRow = 0, dCol = -1;
	}
}
