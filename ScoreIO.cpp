#include "ScoreIO.h"
#include <fstream>
#include <iostream>

void saveScoreToFile(int currentScore) {
    std::ofstream ofs("highscores.txt", std::ios::app);
    if (!ofs.is_open()) {
        std::cerr << "Error: cannot open highscores.txt for writing\n";
        return;
    }
    ofs << currentScore << "\n";
    ofs.close();
}

void saveVictoryToFile(int currentScore) {
    std::ofstream ofs("highscores.txt", std::ios::app);
    if (!ofs.is_open()) {
        std::cerr << "Error: cannot open highscores.txt for writing\n";
        return;
    }
    ofs << "W " << currentScore << "\n";
    ofs.close();
}
