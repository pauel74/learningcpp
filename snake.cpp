#include <termios.h>
#include <unistd.h>
#include <vector>
#include <iostream>
#include <thread>
#include <chrono>

const char* LIGHT = "\033[32m";
const char* DARK  = "\033[33m";

void enterRawMode() {
    termios orig;
    tcgetattr(STDIN_FILENO, &orig);
    termios raw = orig;
    raw.c_lflag &= ~(ICANON | ECHO);

    raw.c_cc[VMIN]  = 0;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void draw(std::vector<std::vector<int>> field) {
    int iColor = 0;
    std::cout << "\x1b[H";
    for(int i=0;i<field.size();i++) {
        for(int j=0;j<field[0].size();j++) {

            if(iColor % 2 == 0) {std::cout << LIGHT;}
            else {std::cout << DARK;} 
            iColor++;

            std::cout << "██";
        }
        std::cout << std::endl;
    }
}

int main() {

    std::vector<std::vector<int>> field;
    for(int i=0;i<20;i++) {
        field.push_back(std::vector<int>{});
        for(int j=0;j<25;j++) {
            field[i].push_back(0);
        }
    }

    enterRawMode();
    char c;

    // game loop
    while(true) {
        draw(field);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (read(STDIN_FILENO, &c, 1) == 1) {
        }
    }
}