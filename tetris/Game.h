#pragma once
#include"grid.h"
#include"Block.h"
#include<vector>
using namespace std;

class Game
{
public:
	Game();
	~Game();
	Block RandomBlock();
	vector<Block> AllBlocks();
	void Draw();
	void Input();
	void moveLeft();
	void moveRight();
	void moveDown();
	bool GameOver;
	Grid grid;
	int Score;
	Music music;
private:
	vector<Block>blocks;
	Block CurrentBlock;
	Block NextBlock;
	bool BlockFit();
	bool BlockOutside();
	void BlockRotation();
	void LockBlock();
	void Reset();
	void UpdateScore(int ClearedLines,int DownPoints);
	Sound RotateSound;
	Sound ClearedSound;
};

