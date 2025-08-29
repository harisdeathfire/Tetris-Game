#include "Game.h"
#include <random>
#include "ChildBlocks.cpp"

Game::Game()
{
    grid = Grid();
    blocks = AllBlocks();
    CurrentBlock = RandomBlock();
    NextBlock = RandomBlock();
    GameOver = false;
    Score = 0;
}

Game::~Game() {}

Block Game::RandomBlock()
{
    if (blocks.empty())
    {
        blocks = AllBlocks();
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

vector<Block> Game::AllBlocks()
{
    return { OBlock(), IBlock(), TBlock(), SBlock(), LBlock(), JBlock() };
}

void Game::Draw()
{
    grid.Draw();
    CurrentBlock.Draw(30, 70);  

    
    switch (NextBlock.ID)
    {
    case 4:
        NextBlock.Draw(255, 290);
        break;
    case 5:
        NextBlock.Draw(255, 280);
        break;
    default:
        NextBlock.Draw(270, 270);
        break;
    }
}


void Game::Input()
{
    int key_Pressed = GetKeyPressed();

    if (GameOver && key_Pressed != 0)
    {
        GameOver = false;
        Reset();
    }

    switch (key_Pressed)
    {
    case KEY_A:
        moveLeft();
        break;
    case KEY_D:
        moveRight();
        break;
    case KEY_S:
        moveDown();
        UpdateScore(0, 1); 
        break;
    case KEY_W:
        BlockRotation();
        break;
    }
}

void Game::moveLeft()
{
    if (!GameOver)
    {
        CurrentBlock.Move(0, -1);
        if (!BlockFit())
        {
            CurrentBlock.Move(0, 1);
        }
    }
}

void Game::moveRight()
{
    if (!GameOver)
    {
        CurrentBlock.Move(0, 1);
        if (!BlockFit())
        {
            CurrentBlock.Move(0, -1);
        }
    }
}

void Game::moveDown()
{
    if (!GameOver)
    {
        CurrentBlock.Move(1, 0);
        if (!BlockFit())
        {
            CurrentBlock.Move(-1, 0);
            LockBlock();
        }
    }
}

void Game::BlockRotation()
{
    if (!GameOver)
    {
        CurrentBlock.rotate();
        if (!BlockFit())
        {
            CurrentBlock.undoRotate();
        }
    }
}

void Game::LockBlock()
{
    vector<Position> tiles = CurrentBlock.CellPositions();
    for (Position Item : tiles)
    {
        grid.grids[Item.rows][Item.columns] = CurrentBlock.ID;
    }

    CurrentBlock = NextBlock;
    NextBlock = RandomBlock();

    int ClearedRows = grid.ClearFullRows();
    UpdateScore(ClearedRows, 0);

    if (!BlockFit()) 
    {
        GameOver = true;
    }
}

bool Game::BlockFit()
{
    vector<Position> tiles = CurrentBlock.CellPositions();
    for (Position Item : tiles)
    {
        
        if (Item.rows < 0 || Item.rows >= 20 || Item.columns < 0 || Item.columns >= 10)
        {
            return false;
        }

        
        if (!grid.CellEmpty(Item.rows, Item.columns))
        {
            return false;
        }
    }
    return true;
}



void Game::Reset()
{
    grid.Initialize();
    blocks = AllBlocks();
    CurrentBlock = RandomBlock();
    NextBlock = RandomBlock();
    Score = 0;
}

void Game::UpdateScore(int ClearedLines, int DownPoints)
{
    switch (ClearedLines)
    {
    case 1:
        Score += 100;
        break;
    case 2:
        Score += 300;
        break;
    case 3:
        Score += 500;
        break;
    case 4: 
        Score += 800;
        break;
    default:
        break;
    }
    Score += DownPoints;
}
