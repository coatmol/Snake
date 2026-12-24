#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <Windows.h>
#include <conio.h>
#include <algorithm>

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

void initRandom();
void getWindowSize();
void hideCursor();
void goToXY(int x, int y);
void setColor(string& frame, int color);
void resetColor(string &frame);
void sleepMs(int milliseconds);
int readArrowKeys();

void clearScreen();
void switchDifficulty(int &difficulty, int &numObstacles);
string getDifficultyString(int difficulty);
int getNumObstaclesFromDifficulty(int difficulty);
void showWelcome(int &highScore, string &playerName);
void showGameOver(string& playerName, int& score, int& highScore, int& difficulty, string& reason);
int getPlayerChoice(int difficulty);
void playGame(int &snakeLength, int &currentPosition, int &dRow, int &dCol, string &frame, int row[], int column[], int &difficulty, string &playerName, int &highScore, int &score, int xFood, int yFood, int numObstacles, int xObstacles[], int yObstacles[]);

int randomNumber(int min, int max);
void appendHud(string &frame, string &playerName, int &score, int &highScore, int &difficulty);
int dirFromKey(int key);
void dirToDelta(int dir, int &dRow, int &dCol);
int deltaToDir(int& dRow, int& dCol);
bool isReverse(int currentDir, int newDir);
int speedForDifficulty(int difficulty);
void initSnake(int &snakeLength, int &currentPosition, int &dCol, int &dRow, int row[], int column[]);
void drawFrame(string &frame, int &currentPosition, int row[], int column[], int xFood, int yFood, int numObstacles, int xObstacles[], int yObstacles[]);
void moveSnake(int &currentPosition, int &dRow, int &dCol, int row[], int column[], int &snakeLength);
void deleteFirstItemArray(int arr[], int &currentPosition);
void initObstacles(int numObstacles, int xObstacles[], int yObstacles[], int xFood, int yFood, int currentPosition, int row[], int column[]);
void randomizeFoodPosition(int& xFood, int& yFood, int numObstacles, int xObstacles[], int yObstacles[], int currentPosition, int row[], int column[]);
bool isOccupied(int targetRow, int targetCol, int currentPosition, int snakeRows[], int snakeColumns[], int numObstacles, int xObstacles[], int yObstacles[]);
bool isFoodIndex(int row, int column, int xFood, int yFood);

bool hitsWall(int &currentPosition, int row[], int column[]);
bool hitsSelf(int &currentPosition, int row[], int column[], int &snakeLength);
bool ate(int xFood, int yFood, int currentPosition, int row[], int column[]);
bool hitsObstacle(int numObstacles, int xObstacles[], int yObstacles[], int currentPosition, int row[], int column[]);
bool gameFinished(int numObstacles, int snakeLength);

// global pointer declarations

int COLUMNS, *pCOLUMNS = &COLUMNS;
int ROWS, *pROWS = &ROWS; //actual window size that will be used globally

// main

int main() {
	int difficulty = 1;
	string playerName;
	int highScore = 0;
	int score = 0;
	int dRow, dCol;
	int row[50], column[50]; //initializes the parallel arrays (that indicate position of head), 50 is the max size of the snake 
	int direction = DIR_RIGHT;
	int snakeLength;
	int currentPosition = 0;
	string frame;
	int xFood = 0, yFood = 0;
	int numObstacles = 0;
	int xObstacles[8], yObstacles[8];

	getWindowSize();
	initRandom();
	frame.reserve(2048);
	frame.clear();
	clearScreen();

	int choice;
	do {
		choice = getPlayerChoice(difficulty);
		switch (choice) {
			case 49:
				showWelcome(highScore, playerName);
				clearScreen();

				playGame(snakeLength, currentPosition, dRow, dCol, frame, row, column, difficulty, playerName, highScore, score, xFood, yFood, numObstacles, xObstacles, yObstacles);
				break;
			case 50:
				switchDifficulty(difficulty, numObstacles);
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

void getWindowSize() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	*pCOLUMNS = (csbi.srWindow.Right - csbi.srWindow.Left + 1) / 2;
	*pROWS = (csbi.srWindow.Bottom - csbi.srWindow.Top + 1) / 2;
	*pROWS = (ROWS > 50) ? 50 : ROWS;
	
	*pCOLUMNS = (*pCOLUMNS > *pROWS * 2) ? *pROWS * 2 : *pCOLUMNS;
	*pCOLUMNS = (COLUMNS > 50) ? 50 : COLUMNS;
}

void hideCursor() {
	HANDLE hStdOut = NULL;
    CONSOLE_CURSOR_INFO curInfo;

    hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleCursorInfo(hStdOut, &curInfo);
    curInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hStdOut, &curInfo);
 }

void goToXY(int x, int y) {
	// \033[y;xH moves the cursor to (x, y)
	cout << "\033[" << y << ";" << x << "H" << flush;
}

void setColor(string & frame, int color) {
	// \033[<color>m sets the text color
	frame.append("\033[" + to_string(color) + "m");
}

void resetColor(string &frame) {
	// \033[0m resets the text color to default
	frame.append("\033[0m");
}

void sleepMs(int milliseconds) {
    Sleep(milliseconds);
}

int readArrowKeys() {
	int input;
	while (_kbhit()) {
		input = _getch();
		if (input == 0 || input == 224) { // arrow keys return 2 bytes
			return _getch();
		}
		else { // if input isn't an arrow key, return it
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

void switchDifficulty(int& difficulty, int &numObstacles)
{
	difficulty = difficulty % 3 + 1; // Cycle through difficulties while keeping it between 1 and 3
	numObstacles = getNumObstaclesFromDifficulty(difficulty);
	clearScreen();
}

string getDifficultyString(int difficulty) {
	switch (difficulty) {
		case 1: return "Easy";
		case 2: return "Medium";
		case 3: return "Hard";
		default: return "Unknown";
	}
}

int getNumObstaclesFromDifficulty(int difficulty)
{
	switch (difficulty) {
		case 1: return 0;
		case 2: return 4;
		case 3: return 8;
		default: return 0;
	}
}

void showWelcome(int &highScore, string &playerName) {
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

void showGameOver(string& playerName, int& score,
	int& highScore, int& difficulty, string& reason) {

	clearScreen();

	bool newHighScore = score > highScore;

	if (newHighScore)
		highScore = score;

	cout << "+-----------------------------------------+\n";
	cout << "|=========================================|\n";
	cout << "|           S N A K E   G A M E           |\n";
	cout << "|=========================================|\n";
	cout << "|                                         |\n";

	cout << "\033[31m"; // red color
	cout << "|                GAME OVER                |\n";
	cout << "\033[0m"; // reset color

	cout << "| " << reason
		<< string(40 - reason.length(), ' ') << "|\n";

	cout << "|                                         |\n";
	cout << "| Player:       " << playerName << "\n";
	cout << "| Final Score:  " << score << "\n";
	cout << "| High Score:   " << highScore << "\n";

	if (newHighScore) {
		cout << "\033[32m"; // green color
		cout << "|             NEW HIGH SCORE!             |\n";
		cout << "\033[0m"; // reset color
	}

	cout << "| Difficulty:   " << getDifficultyString(difficulty) << "\n";
	cout << "|                                         |\n";
	cout << "|       Press any key to continue         |\n";
	cout << "+-----------------------------------------+\n";

	_getch();
	clearScreen();
}

int getPlayerChoice(int difficulty) {
	cout << "Welcome to Snake Game!\n";
	cout << "1. Start Game\n";
	cout << "2. Change difficulty [current difficulty: " << getDifficultyString(difficulty) << "]\n";
	cout << "3. Exit\n";
	int choice;
	do {
		cout << "Please select an option: ";
		choice = _getch();
	} while (choice != 49 && choice != 50 && choice != 51); // 49, 50, and 51 are the code for one, two and three
	return choice;
}

void playGame(int& snakeLength, int& currentPosition, int& dRow, int& dCol, string& frame, int row[], int column[], int& difficulty, string& playerName, int& highScore, int& score, int xFood, int yFood, int numObstacles, int xObstacles[], int yObstacles[]) {
	clearScreen();
	initSnake(snakeLength, currentPosition, dCol, dRow, row, column);
	initObstacles(numObstacles, xObstacles, yObstacles, xFood, yFood, currentPosition, row, column);
	randomizeFoodPosition(xFood, yFood, numObstacles, xObstacles, yObstacles, currentPosition, row, column);

	string reason = "";

	while (true) {
		appendHud(frame, playerName, score, highScore, difficulty);
		drawFrame(frame, currentPosition, row, column, xFood, yFood, numObstacles, xObstacles, yObstacles);
		moveSnake(currentPosition, dRow, dCol, row, column, snakeLength);

		if (hitsWall(currentPosition, row, column))
		{
			reason = "You hit a wall!";
			sleepMs(500);
			break;
		}
		if (hitsSelf(currentPosition, row, column, snakeLength)) {
			reason = "You ate yourself!";
			sleepMs(500);
			break;
		}
		if (hitsObstacle(numObstacles, xObstacles, yObstacles, currentPosition, row, column))
		{
			reason = "You hit an obstacle!";
			sleepMs(500);
			break;
		}

		if (ate(xFood, yFood, currentPosition, row, column)) {
			randomizeFoodPosition(xFood, yFood, numObstacles, xObstacles, yObstacles, currentPosition, row, column);
			score++;
			snakeLength++;
		}

		if (gameFinished(numObstacles, snakeLength))
		{
			reason = "YOU WON! CONGRATULATIONS!";
			sleepMs(1000);
			break;
		}

		sleepMs(speedForDifficulty(difficulty));
		int key = readArrowKeys();
		int dir = dirFromKey(key);
		int currentDir = deltaToDir(dRow, dCol);
		if (!isReverse(dir, currentDir)) // if the requested direction is opposite to the current direction, don't change direction
			dirToDelta(dir, dRow, dCol);
	}

	readArrowKeys(); // used in this case to discard keys pressed during gameplay (clears input buffer)
	showGameOver(playerName, score, highScore, difficulty, reason);
}

// Generates a random number from min-max
int randomNumber(int min, int max)
{
    int random_num = rand() % (max - min + 1) + min;
    return random_num;
}

void appendHud(string &frame, string &playerName, int &score, int &highScore, int &difficulty) {
	goToXY(1, 1);
	frame.append(playerName);
	frame.append(" | Score: ");
	frame.append(to_string(score));
	frame.append(" | High Score: ");
	frame.append(to_string(highScore));
	setColor(frame, difficulty == 3 ? COLOR_RED : COLOR_YELLOW);
	frame.append(" | Difficulty: ");
	frame.append(getDifficultyString(difficulty));
	frame.append("\n");
	resetColor(frame); // Reset the color
}

// Returns the direction based on the key pressed. Returns -1 if the key is invalid.
int dirFromKey(int key) {
	switch (key) {
	case ARROW_UP:
	case 'w':
		return DIR_UP;
	case ARROW_DOWN:
	case 's':
		return DIR_DOWN;
	case ARROW_LEFT:
	case 'a':
		return DIR_LEFT;
	case ARROW_RIGHT:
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

// switches dRow and dCol back to int dir (reverses dirToDelta)
int deltaToDir(int& dRow, int& dCol)
{
	if (dRow == -1)
		return DIR_UP;
	else if (dCol == 1)
		return DIR_RIGHT;
	else if (dRow == 1)
		return DIR_DOWN;
	else
		return DIR_LEFT;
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

//initializes the head of snake at position (ROWS / 2) + snakeLength
void initSnake(int &snakeLength, int &currentPosition, int &dCol, int &dRow, int row[], int column[]) {
	snakeLength = START_LEN;
	currentPosition = snakeLength; //head index = snakeLength
	for(int i = 0; i <= snakeLength; i++) {
		row[i] = (*pROWS / 2);
		column[i] = (*pCOLUMNS / 2);
	}
	dCol = 1; //sets the initial direction to the right	
	dRow = 0;
}

void drawFrame(string& frame, int& currentPosition,
	int row[], int column[],
	int xFood, int yFood,
	int numObstacles, int xObstacles[], int yObstacles[]) {

	hideCursor();

	for (int i = 1; i < *pROWS - 1; i++) {
		for (int j = 0; j < *pCOLUMNS; j++) {

			// Draw walls
			if ((i == 1 || i == *pROWS - 2) &&
				(j == 0 || j == *pCOLUMNS - 1)) {
				frame.push_back('+'); // Corners
				continue;
			}
			if (i == 1 || i == *pROWS - 2) {
				frame.push_back('-'); // Top and bottom walls
				continue;
			}
			if (j == 0 || j == *pCOLUMNS - 1) {
				frame.push_back('|'); // Left and right walls
				continue;
			}

			bool drawn = false;

			for (int k = 0; k < numObstacles; k++)
			{
				if (xObstacles[k] == j && yObstacles[k] == i)
				{
					frame.push_back('#');
					drawn = true;
				}
			}

			// Check head first
			bool isHead = (i == row[currentPosition] &&
				j == column[currentPosition]);

			bool isSnake = isHead;

			// Check remaining snake segments
			for (int k = 0; k < currentPosition && !isSnake; k++) {
				if (i == row[k] && j == column[k]) {
					isSnake = true;
				}
			}

			// Draw snake, food, or empty space
			if (isSnake) {
				setColor(frame, COLOR_GREEN);
				frame.push_back(isHead ? 'o' : '*');
				resetColor(frame);
			}
			else if (isFoodIndex(i, j, xFood, yFood)) {
				setColor(frame, COLOR_RED);
				frame.push_back('@');
				resetColor(frame);
			}
			else if (!drawn) {
				frame.push_back(' ');
			}
		}

		frame.append("\n");
	}

	cout << frame;
	frame.clear();
}


void moveSnake(int &currentPosition, int &dRow, int &dCol, int row[], int column[], int &snakeLength) {
	row[currentPosition+1] = row[currentPosition] + dRow;
	column[currentPosition+1] = column[currentPosition] + dCol;
	currentPosition += 1;
	if ((currentPosition + 1 - snakeLength) >= 1) {
		deleteFirstItemArray(row, currentPosition);
		deleteFirstItemArray(column, currentPosition);
		currentPosition -= 1;
	}
}

void deleteFirstItemArray(int arr[], int &currentPosition) {
	for (int j = 0; j < currentPosition; j++) {
		arr[j] = arr[j + 1];
	}
}

void initObstacles(int numObstacles, int xObstacles[], int yObstacles[], int xFood, int yFood, int currentPosition, int row[], int column[])
{
	for (int i = 0; i < numObstacles; i++) {
		do {
			xObstacles[i] = randomNumber(1, *pCOLUMNS - 3);
			yObstacles[i] = randomNumber(2, *pROWS - 3);
		} while (isOccupied(yObstacles[i], xObstacles[i], currentPosition, row, column, i, xObstacles, yObstacles)); // only check the i obstacles already placed
	}
}

bool isOccupied(int targetRow, int targetCol, int currentPosition,
	int snakeRows[], int snakeColumns[], int numObstacles,
	int xObstacles[], int yObstacles[]) {

	// Check snake positions
	for (int i = 0; i <= currentPosition; i++) {
		if (snakeRows[i] == targetRow &&
			snakeColumns[i] == targetCol) {
			return true;
		}
	}

	// Check obstacle positions
	for (int i = 0; i < numObstacles; i++) {
		if (yObstacles[i] == targetRow &&
			xObstacles[i] == targetCol) {
			return true;
		}
	}

	return false;
}

void randomizeFoodPosition(int &xFood, int &yFood, int numObstacles, int xObstacles[], int yObstacles[], int currentPosition, int row[], int column[]) {
	// Keep generating coordinates until the food is not on the snake.
	do {
		xFood = randomNumber(1, *pCOLUMNS - 3);
		yFood = randomNumber(2, *pROWS - 3);
	} while (isOccupied(yFood, xFood, currentPosition, row, column, numObstacles, xObstacles, yObstacles));
}

bool isFoodIndex(int row, int column, int xFood, int yFood) {
	return row == yFood && column == xFood;
}

bool hitsWall(int& currentPosition, int row[], int column[]) {
	int headRow = row[currentPosition];
	int headCol = column[currentPosition];

	return (headRow <= 1 || headRow >= *pROWS - 2 ||
		headCol <= 0 || headCol >= *pCOLUMNS - 1);
}

bool hitsSelf(int& currentPosition, int row[], int column[], int& snakeLength) {
	int headRow = row[currentPosition];
	int headCol = column[currentPosition];

	for (int i = currentPosition - 1; i >= 0; i--) {
		if (headRow == row[i] && headCol == column[i]) {
			return true;
		}
	}

	return false;
}

bool ate(int xFood, int yFood, int currentPosition, int row[], int column[]) {
	if (row[currentPosition] == yFood && column[currentPosition] == xFood) {
		return true;
	}
	return false;
}

bool hitsObstacle(int numObstacles, int xObstacles[], int yObstacles[], int currentPosition, int row[], int column[])
{
	for (int i = 0; i < numObstacles; i++) {
		if (row[currentPosition] == yObstacles[i] && column[currentPosition] == xObstacles[i]) {
			return true;
		}
	}

	return false;
}

bool gameFinished(int numObstacles, int snakeLength)
{
	int totalCells = (ROWS - 4) * (COLUMNS - 2);
	int availableCells = totalCells - numObstacles;

	return snakeLength + 1 >= availableCells;
}
