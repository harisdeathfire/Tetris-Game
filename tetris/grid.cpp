#include "grid.h"
#include <raylib.h>
#include <iostream>

Grid::Grid()
{
    num_of_rows = 20;
    num_of_columns = 10;
    cell_size = 30;
    Initialize();
    colors = CellColors();
}

void Grid::Initialize()
{
    for (int rows = 0; rows < num_of_rows; rows++)
    {
        for (int columns = 0; columns < num_of_columns; columns++)
        {
            grids[rows][columns] = 0;
        }
    }
}
void Grid::display()
{
    for (int rows = 0; rows < num_of_rows; rows++)
    {
        for (int columns = 0; columns < num_of_columns; columns++)
        {
            std::cout << grids[rows][columns] << " ";
        }
        std::cout << std::endl;
    }
}

void Grid::Draw()
{
    int xOffset = 30;   
    int yOffset = 70;   

    for (int rows = 0; rows < num_of_rows; rows++)
    {
        for (int columns = 0; columns < num_of_columns; columns++)
        {
            int cellValue = grids[rows][columns];
            DrawRectangle(columns * cell_size + xOffset,
                rows * cell_size + yOffset,
                cell_size - 1, cell_size - 1,
                colors[cellValue]);
        }
    }
}



bool Grid:: CellOutside(int rows, int columns)
{
    if (rows>=0&& rows < num_of_rows && columns >=0 && columns <num_of_columns)
    {
        return false;
    }
        return true;

}

bool Grid::CellEmpty(int rows, int columns)
{
  if(grids[rows][columns]==0)
  {
      return true;
  }
   return false;
  
}
bool Grid::RowFull(int row)
{
    for (int columns =0; columns<num_of_columns; columns++)
    {
        if (grids[row][columns]==0)
        {
            return false;
        }
    }
    return true;
}
void Grid::ClearRow(int row)
{
    for (int columns = 0; columns < num_of_columns; columns++)
    {
        grids[row][columns] == 0;  
    }
}
int Grid::ClearFullRows()
{
    int completed = 0;
    for (int row = num_of_rows - 1; row >= 0; row--)
    {
        if (RowFull(row))
        {
            ClearRow(row);
            MoveDownRows(row);
            completed++;
        }
    }
    return completed;
}

void Grid::MoveDownRows(int clearedRow)
{
    for (int row = clearedRow - 1; row >= 0; row--)
    {
        for (int column = 0; column < num_of_columns; column++)
        {
            grids[row + 1][column] = grids[row][column];
            grids[row][column] = 0;
        }
    }
}

