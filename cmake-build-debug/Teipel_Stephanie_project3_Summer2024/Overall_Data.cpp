#include <iostream>
#include<fstream>
#include <SFML/Graphics.hpp>
using namespace std;
#include "Overall_Data.h"


void Overall_Data::readFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()){
        cerr << "Error opening: " << filename << endl;
    }
    file >> colCount >> rowCount >> mineCount;
    if (file.fail()) {
        cerr << "Error reading file" << endl;
    }
    file.close();
}

int Overall_Data::getRowCount() const {
    return rowCount;
}
int Overall_Data::getColCount() const {
    return colCount;
}
int Overall_Data::getMineCount() const {
    return mineCount;
}
string Overall_Data::getPlayerName() const {
    return playerName;
}

std::chrono::seconds Overall_Data::getTotalTime() const {
    return total_time;
}
void Overall_Data::setTotalTime(std::chrono::seconds time) {
    total_time = time;
}
