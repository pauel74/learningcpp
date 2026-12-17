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


void enterRawMode() {
    termios orig;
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

            if(snake[0].x == j && snake[0].y == i) {std::cout << SNAKE;}

            if(apple.x == j && apple.y == i) {std::cout << APPLE;   }

            std::cout << "██";
        }
        std::cout << std::endl;
    }
}

bool checkOutOfBounds(int height, int width, Block currentField) {
    if(currentField.x < 0 || currentField.y < 0) {return true;}
    if(currentField.x > width || currentField.y > height) {return true;}
    return false;
}

int main() {

    // need to be uneven
    int height = 11; int width = 13;

    enterRawMode();
    
    // for random apple
    srand(time(0));
    Block apple;
    apple.x = 11; apple.y = 5;

    char c; char validC = 'd';
    
    std::vector<Block> snake;
    snake.push_back(Block{});

    system("clear");

    // generate field
    std::vector<std::vector<int>> field;
    for(int i=0;i<height;i++) {
        field.push_back(std::vector<int>{});
        for(int j=0;j<width;j++) {
            field[i].push_back(0);
        }
    }
    
    // game loop
    while(true) {
        draw(field, snake, apple);

        if (read(STDIN_FILENO, &c, 1) == 1) {validC = c;}
            if(validC == 'w') {snake[0].y--;}
            if(validC == 'a') {snake[0].x--;}
            if(validC == 's') {snake[0].y++;}
            if(validC == 'd') {snake[0].x++;}

        if(apple.x == snake[snake.size()-1].x && apple.y == snake[snake.size()-1].y) {
            apple.x = rand() % width;
            apple.y = rand() % height;
        }

        if(checkOutOfBounds(height, width, snake[snake.size()-1])) {exit(0);}

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}