#pragma once
#include <map>
#include <vector>
#include "Position.h"
#include "Colors.h"
using namespace std;

class Block
{
public:
    int ID;
    Block();
    void Draw(int Xoffset,int Yoffset);
    void rotate();
    void undoRotate();
    void Move(int rows, int columns);
    vector<Position> CellPositions();
    map<int,vector<Position>> cells;
private:
    int cellSize;
    int RotationState;
    int RowOffset;
    int ColumnOffset;
    vector<Color> colors;
};