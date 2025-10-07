#pragma once
#include <iostream>
#include <fstream>
#include <SFML/Graphics.hpp>
using namespace std;

class Overall_Data {
public:
    int rowCount;
    int colCount;
    int mineCount;
    string playerName;
    std::chrono::seconds total_time;

    Overall_Data() : rowCount(0), colCount(0), mineCount(0), playerName(""), total_time(0) {}

    Overall_Data(int colCount, int rowCount, int mineCount, const string& playerName, std::chrono::seconds total_time)
        : colCount(colCount), rowCount(rowCount), mineCount(mineCount), playerName(playerName), total_time(total_time) {}

    void readFile(const string& filename);
    virtual void DisplayBackground() = 0;

    int getRowCount() const;
    int getColCount() const;
    int getMineCount() const;
    string getPlayerName() const;
    std::chrono::seconds getTotalTime() const;
    void setTotalTime(std::chrono::seconds time);
};


