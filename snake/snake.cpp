#include <termios.h>
#include <unistd.h>
#include <vector>
#include <iostream>
#include <thread>
#include <chrono>

const char* LIGHT = "\033[32m";
const char* DARK  = "\033[33m";
const char* SNAKE  = "\033[31m";

struct Block
{
    int x = 5;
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

void draw(std::vector<std::vector<int>> field , std::vector<Block> snake) {
    int iColor = 0;
    std::cout << "\x1b[H";
    for(int i=0;i<field.size();i++) {
        for(int j=0;j<field[0].size();j++) {

            if(iColor % 2 == 0) {std::cout << LIGHT;}
            else {std::cout << DARK;} 
            iColor++;

            if(snake[0].x == j && snake[0].y == i) {std::cout << SNAKE;}

            std::cout << "██";
        }
        std::cout << std::endl;
    }
}

int main() {

    std::vector<std::vector<int>> field;
    for(int i=0;i<13;i++) {
        field.push_back(std::vector<int>{});
        for(int j=0;j<15;j++) {
            field[i].push_back(0);
        }
    }

    enterRawMode();
    char c;
    char validC = 'd';
    std::vector<Block> snake;
    snake.push_back(Block{});
    system("clear");
    std::cout << "\033[?25l"; // remove cursor

    // game loop
    while(true) {
        draw(field, snake);
        if (read(STDIN_FILENO, &c, 1) == 1) {
            validC = c;
        }
        if(validC == 'w') {snake[0].y--;}
        if(validC == 'a') {snake[0].x--;}
        if(validC == 's') {snake[0].y++;}
        if(validC == 'd') {snake[0].x++;}
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}