#include <iostream>
#include <string>
#include <Windows.h>

using namespace std;

// Function prototypes

void clearScreen();
void sleepMs(int milliseconds);

string getDifficultyString(int difficulty);
void showWelcome(string& playerName, int highScore);
int showMenu(int difficulty);

int main()
{
	int difficulty = 1;
	string playerName;
	int highScore = 0;

	int choice;
	showWelcome(playerName, highScore);
	do {
		choice = showMenu(difficulty);
		switch (choice) {
		case 1:
			clearScreen();

			// TODO: Implement the game loop here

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