#include "TicTacBoard.h"
#include "pch.h"

TicTacBoard::TicTacBoard(unsigned int size) {
	boardsize = size;
	cells = new CellType * [size];
	for (unsigned int i = 0;i < size;i++) {
		cells[i] = new CellType[size];
		for (unsigned int j = 0;j < size;j++) {
			cells[i][j] = CellType_Empty;
		}
	}
}

TicTacBoard::~TicTacBoard() {
	for (unsigned i = 0;i < boardsize;i++) {
		delete[]cells[i];
	}
	delete[]cells;
}

void TicTacBoard::Show()
{
	cout << "   ";
	for (unsigned int k = 0; k < boardsize; k++) {
		cout << k << " ";
	}
	cout << endl;
	for (unsigned int i = 0; i < boardsize; i++) {
		cout << i << " ";
		for (unsigned int s = 0; s < boardsize - i - 1; s++) {
			cout << " ";
		}
		for (unsigned int j = 0; j <= i; j++) {
			switch (cells[i][j]) {
			case CellType_X:     cout << "X"; break;
			case CellType_O:     cout << "O"; break;
			case CellType_Empty: cout << "-"; break;
			}
			cout << " ";
		}
		cout << endl;
	}
}

bool TicTacBoard::IsVictory3InRow() {
	const int needed = 3;
	for (unsigned int row = 0; row < boardsize; row++){
		int countX = 0, countO = 0;
		for (unsigned int col = 0; col <= row; col++){
			if (cells[row][col] == CellType_X) {
				countX++; countO = 0;
			}
			else if (cells[row][col] == CellType_O){
				countO++; countX = 0;
			}
			else {
				countX = 0; countO = 0;
			}
			if (countX >= needed || countO >= needed){
				bvictory = true;
				return true;
			}
		}
	}
	for (unsigned int col = 0; col < boardsize; col++){
		int countX = 0, countO = 0;
		for (unsigned int row = col; row < boardsize; row++){
			if (cells[row][col] == CellType_X) {
				countX++; countO = 0;
			}
			else if (cells[row][col] == CellType_O){
				countO++; countX = 0;
			}
			else {
				countX = 0; countO = 0;
			}
			if (countX >= needed || countO >= needed){
				bvictory = true;
				return true;
			}
		}
	}
	for (unsigned int startRow = 0; startRow <= boardsize - needed; startRow++) {
		for (unsigned int startCol = 0; startCol <= startRow; startCol++){
			int countX = 0, countO = 0;
			for (unsigned int offset = 0;
				(startRow + offset) < boardsize && (startCol + offset) <= (startRow + offset);
				offset++) {
				if (cells[startRow + offset][startCol + offset] == CellType_X){
					countX++; countO = 0;
				}
				else if (cells[startRow + offset][startCol + offset] == CellType_O){
					countO++; countX = 0;
				}
				else {
					countX = 0; countO = 0;
				}
				if (countX >= needed || countO >= needed){
					bvictory = true;
					return true;
				}
			}
		}
	}
	for (unsigned int startRow = 0; startRow <= boardsize - needed; startRow++) {
		for (int startCol = needed - 1; startCol <= (int)startRow; startCol++) {
			int countX = 0, countO = 0;
			for (unsigned int offset = 0;
				(startRow + offset) < boardsize && (int)(startCol - offset) >= 0;
				offset++) {
				if ((unsigned int)(startCol - offset) <= startRow + offset) {
					if (cells[startRow + offset][startCol - offset] == CellType_X){
						countX++; countO = 0;
					}
					else if (cells[startRow + offset][startCol - offset] == CellType_O){
						countO++; countX = 0;
					}
					else {
						countX = 0; countO = 0;
					}
					if (countX >= needed || countO >= needed){
						bvictory = true;
						return true;
					}
				}
				else {
					countX = 0; countO = 0;
				}
			}
		}
	}

	return false;
}


void TicTacBoard::SetCell(unsigned int xpos, unsigned int ypos, CellType ct) {
	cells[xpos][ypos] = ct;
}

bool TicTacBoard::ChekLegal(unsigned int xpos, unsigned int ypos) {
	if (xpos >= boardsize || ypos > xpos)
		return false;

	return (cells[xpos][ypos] == CellType_Empty);
}


bool TicTacBoard::IsRowMade(unsigned int row) {
	int numX = 0, numO = 0;

	for (unsigned int i = 0; i < boardsize;i++) {
		if (cells[row][i] == CellType_O) numO++;
		if (cells[row][i] == CellType_X) numX++;
	}

	if (numX == boardsize || numO == boardsize) {

		bvictory = true;
		return true;
	}

	return false;

}

bool TicTacBoard::IsColMade(unsigned int col) {
	int numX = 0, numO = 0;

	for (unsigned int i = 0; i < boardsize; i++) {
		if (cells[i][col] == CellType_O) numO++;
		if (cells[i][col] == CellType_X) numX++;
	}

	if (numX == boardsize || numO == boardsize) {

		bvictory = true;
		return true;
	}

	return false; 

};

bool TicTacBoard::IsDiagMade() {
	int numX = 0;
	int numO = 0;

	for (unsigned int i = 0; i < boardsize;i++) {
		if (cells[i][i] == CellType_O) numO++;
		if (cells[i][i] == CellType_X) numX++;
	}

	if (numX == boardsize || numO == boardsize) {

		bvictory = true;
		return true;
	}

	numX = numO = 0;

	for (unsigned int i = 0; i < boardsize;i++) {
		if (cells[i][boardsize - i - 1] == CellType_O) numO++;
		if (cells[i][boardsize - i - 1] == CellType_X) numX++;
	}

	if (numX == boardsize || numO == boardsize) {

		bvictory = true;
		return true;
	}

	return false;

}

bool TicTacBoard::IsBoardFull() {
	int numX = 0, numO = 0;
	for (unsigned int i = 0;i < boardsize;i++) {
		for (unsigned int j = 0;j < boardsize;j++) {
			if (cells[i][j] == CellType_O) numO++;
			if (cells[i][j] == CellType_X) numX++;
		}
	}

	if ((numX + numO) == (boardsize * boardsize)) return true;
	return false;
}

bool TicTacBoard::CheckEndCondition() {
	for (unsigned int i = 0;i < boardsize;i++) {
		if (IsRowMade(i) || IsColMade(i)) return true;
	}

	if (IsVictory3InRow()) return true;
	if (this->IsDiagMade() || this->IsBoardFull()) return true;

	return false;
}

bool TicTacBoard::IsVictory() {
	return bvictory;
}