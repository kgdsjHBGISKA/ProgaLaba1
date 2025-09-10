#pragma once
#include "CellType.h"

class TicTacBoard
{
private:
	unsigned int boardsize;
	CellType** cells;
	bool bvictory = false;
	bool IsRowMade(unsigned int row);
	bool IsColMade(unsigned int col);
	bool IsDiagMade();
	bool IsBoardFull();

public:
	TicTacBoard(unsigned int size);
	virtual ~TicTacBoard();
	void Show();
	void SetCell(unsigned int xpos, unsigned int ypos, CellType ct);
	bool ChekLegal(unsigned int xpos, unsigned int ypos);
	bool CheckEndCondition();
	bool IsVictory();
	bool IsVictory3InRow();
};
