#include "game.h"
#include <iostream>
#include <fstream>
#include <Windows.h>



int main() {
	SetConsoleOutputCP(65001);
	std::ifstream input("Map.txt");
	Game game(input);
	game.Start(game);
	return 0;
}