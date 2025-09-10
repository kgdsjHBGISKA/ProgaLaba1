#include "pch.h"
#include "TicTacManager.h"

int main()
{
	setlocale(LC_ALL, "RU");
	TicTacManager manager;
	if (!manager.Init()) {
		cout << "Неверные данные(((( выходим ";
		_getch();
		return 0;
	}

	while (!manager.IsGameFinished()) {
		manager.MakeMove();
	}
	_getch();
}

