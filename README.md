# Snake Game

## Main Features:

*variable difficulty
*obstacles
*colored elements
*high score

## Some Important Functions:

*drawFrame(): constructs each frame of the game according to the position of the snake, obstacles, and food.
*moveSnake(): responsible for displacing snake attributes every frame, it depends on the function dirToDelta().
*dirToDelta(): returns the change in attributes x/y depending on the user input.
*playGame(): runs the game loop, responsible for calling all the main functions.

## Design choices:

*the main file is constructed to have the game constants and prototypes first.
*then the main function is written.
*then the console related functions are written (clearScreen() for ex.).
*then the main game functions are written last.

## To run the game:

*you will need to build the game first.
*use your compiler of choice (gcc is recomended).
*then run the game executable using ./EXECUTABLE_NAME.
