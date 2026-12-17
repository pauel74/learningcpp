#include <termios.h>
#include <unistd.h>
#include <vector>
#include <iostream>
#include <thread>
#include <chrono>
#include <ctime>

// Colors
const char* DARK = "\033[32m";
const char* LIGHT  = "\033[92m";
const char* SNAKE  = "\033[34m";
const char* APPLE  = "\033[31m";

struct Block
{
    int x = 3;
    int y = 5;
};

void enterRawMode(termios& orig) {
    tcgetattr(STDIN_FILENO, &orig);
    termios raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);
    
    raw.c_cc[VMIN]  = 0;
    raw.c_cc[VTIME] = 0;
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void draw(std::vector<std::vector<int>> field , std::vector<Block> snake, Block apple) {
    std::cout << "\033[?25l"; // remove cursor
    int iColor = 0;
    std::cout << "\x1b[H";
    for(int i=0;i<field.size();i++) {
        for(int j=0;j<field[0].size();j++) {

            if(iColor % 2 == 0) {std::cout << LIGHT;}
            else {std::cout << DARK;} 
            iColor++;

            for(int k = 0; k<snake.size(); k++) {
                if(snake[k].x == j && snake[k].y == i) {std::cout << SNAKE;}
            }

            if(apple.x == j && apple.y == i) {std::cout << APPLE;}

            std::cout << "██";
        }
        std::cout << std::endl;
    }
}

bool checkOutOfBounds(int height, int width, Block currentField) {
    if(currentField.x < 0 || currentField.y < 0) {return true;}
    if(currentField.x > width-1 || currentField.y > height-1) {return true;}
    return false;
}

bool appleInSnake(int x, int y, std::vector<Block> snake) {
    for(int i = 0; i<snake.size(); i++) {
        if(snake[i].x == x && snake[i].y == y) {return true;}
    }
    return false;
}

int main() {

    // need to be uneven
    int height = 11; int width = 13;

    termios orig; // save
    enterRawMode(orig);
    
    // for random apple
    srand(time(0));
    Block apple;
    apple.x = 11; apple.y = 5;

    char c; char validC = 'd';
    
    std::vector<Block> snake;
    snake.push_back(Block{});

    bool gameOver = false;
    bool appleTaken = false;

    system("clear");

    // generate field
    std::vector<std::vector<int>> field;
    for(int i=0;i<height;i++) {
        field.push_back(std::vector<int>{});
        for(int j=0;j<width;j++) {
            field[i].push_back(0);
        }
    }
    int currentlyRemoved = 0;
    
    // game loop
    while(true) {
        draw(field, snake, apple);

        if (read(STDIN_FILENO, &c, 1) == 1) {validC = c;}

        // turn
        snake.push_back(snake[snake.size()-1]);    
        if(validC == 'w') {snake[snake.size()-1].y--;}
        if(validC == 'a') {snake[snake.size()-1].x--;}
        if(validC == 's') {snake[snake.size()-1].y++;}
        if(validC == 'd') {snake[snake.size()-1].x++;}

        if(apple.x == snake[snake.size()-1].x && apple.y == snake[snake.size()-1].y) {

            do {
                apple.x = rand() % width;
                apple.y = rand() % height;
            } 
            while(appleInSnake(apple.x, apple.y, snake));

            appleTaken = true;
        }

        if(checkOutOfBounds(height, width, snake[snake.size()-1])) {gameOver = true;}
        for(int s = 0; s<snake.size()-1; s++) {
            if(snake[s].x == snake[snake.size()-1].x && snake[s].y == snake[snake.size()-1].y) {
                gameOver = true;
            }
        }

        if(gameOver) {
            tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig); // exit raw mode
            std::cout << "\033[?25h";
            std::cout << "\033[0m";
            exit(0);
        }

        if(!appleTaken) {
            snake[currentlyRemoved].x = -1;
            snake[currentlyRemoved].y = -1;
            currentlyRemoved++;
        }
        else {appleTaken = false;}

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}