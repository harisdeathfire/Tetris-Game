#include "Block.h"
#include <raylib.h>
using namespace std;

Block::Block()
{
    cellSize = 30;
    RotationState = 0;
    colors = CellColors();
    RowOffset = 0;
    ColumnOffset = 0;
}

void Block::Draw(int xOffset, int yOffset)
{
    vector<Position> tiles = CellPositions();
    for (Position item : tiles)
    {
        DrawRectangle(item.columns * cellSize + xOffset,
            item.rows * cellSize + yOffset,
            cellSize - 1, cellSize - 1,
            colors[ID]);
    }
}

void Block::Move(int rows,int columns)
{
    RowOffset += rows;
    ColumnOffset += columns;
}
vector<Position> Block:: CellPositions()
{
    vector<Position>tiles = cells[RotationState];
    vector<Position> MovedTiles;
    for(Position Item: tiles)
    {
        Position NewPosition = Position(Item.rows + RowOffset, Item.columns + ColumnOffset);
        MovedTiles.push_back(NewPosition);
    }
    return MovedTiles;
}

void Block::rotate()
{
    RotationState++;
    if(RotationState == (int)cells.size())
    {
        RotationState = 0;
    }
}

void Block::undoRotate()
{
    RotationState--;
    if (RotationState ==-1)
    {
        RotationState = cells.size() - 1;
    }
}
