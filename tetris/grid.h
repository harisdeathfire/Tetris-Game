#pragma once
#include <vector>
#include "Colors.h"
using namespace std;

class Grid
{
public:
    Grid();
    void display();
    void Draw();
    bool CellOutside(int rows, int columns);
    bool CellEmpty(int rows, int columns);
    int ClearFullRows();
    void MoveDownRows(int clearedRow);
    int grids[20][10];
    void Initialize();

private:
    int num_of_rows;
    int num_of_columns;
    int cell_size;
    int offsetX;   
    int offsetY;   
    vector<Color> colors;

    bool RowFull(int row);
    void ClearRow(int row);
};
