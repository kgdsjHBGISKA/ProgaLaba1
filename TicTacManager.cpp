#include "TicTacManager.h"

TicTacManager::TicTacManager() {

}

TicTacManager::~TicTacManager() {
	delete player1;
	delete player2;
	delete board;
}

bool TicTacManager::Init() {
	unsigned int boardsize;
	string playerName;
	cout << "Введите кол-во клеток (3-10): ";
	cin >> boardsize;
	if ((boardsize < 3) || (boardsize > 10)) {
		cout << "Неверное кол-во клеток";
		return false;
	}
	board = new TicTacBoard(boardsize);
	player1 = new TicTacPlayer();
	player2 = new TicTacPlayer();
	cin.ignore();
	cout << "Ведите имя игрока играющего за X: ";
	getline(cin, playerName);
	player1->SetupPlayer(playerName, CellType_X);
	cout << "Ведите имя игрока играющего за O: ";
	getline(cin, playerName);
	player2->SetupPlayer(playerName, CellType_O);
	player1->SetBoard(board);
	player2->SetBoard(board);
	currentPlayer = player1;

	return true;
}

void TicTacManager::ShowBoard() {
	board->Show();
}

void TicTacManager::MakeMove() {
	ShowBoard();
	while (!currentPlayer->MakeMove()) {
		cout << "Недопустимый ход, повторите!" << endl;
		ShowBoard();
	}

	if (this->board->CheckEndCondition()) {
		if (this->board->IsVictory()) {
			cout << "Игрок " << currentPlayer->GetName() << " победил" << endl;

		}
		else {
			cout << "Ничья" << endl;
		}

		this->bGameFinished = true;
		ShowBoard();
		return;
	}

	currentPlayer = (currentPlayer == player1) ? player2 : player1;
}

bool TicTacManager::IsGameFinished() {
	return bGameFinished;
}