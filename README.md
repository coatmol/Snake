# Snake Game

Demo video google drive URL (also attached in .zip file):

https://drive.google.com/file/d/10FYqY92dEFRDzvlf_74ol-5kYvpk8Itl/view?usp=sharing

## Main Features:

- variable difficulty
<br/>
- obstacles
<br/>
- colored elements
<br/>
- high score
<br/>

## Some Important Functions:

- drawFrame(): constructs each frame of the game according to the position of the snake, obstacles, and food.
<br/>
- moveSnake(): responsible for displacing snake attributes every frame, it depends on the function dirToDelta().
<br/>
- dirToDelta(): returns the change in attributes x/y depending on the user input.
<br/>
- playGame(): runs the game loop, responsible for calling all the main functions.
<br/>

## Design choices:

- the main file is constructed to have the game constants and prototypes first.
<br/>
- then the main function is written.
<br/>
- then the console related functions are written (clearScreen() for ex.).
<br/>
- then the main game functions are written last.
<br/>

## To run the game:

- you will need to build the game first.
<br/>
- use your compiler of choice (gcc is recomended).
<br/>
- then run the game executable using ./EXECUTABLE_NAME.
<br/>
