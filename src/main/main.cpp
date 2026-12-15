#include "../board/boardGenerator.h"
#include "../cell/cell.h"
#include "../controller/gameController.h"
#include "../game/game.h"
#include "../position/position.h"
#include "../utils/randomGenerator.h"

int main() {
	RandomGenerator random;
	Game game(10, 8, random);
	game.AddPlayer(Position(0, 0));
	game.AddEnemy(Position(8, 7));
	game.AddEnemy(Position(9, 4));
	game.AddEnemy(Position(1, 1));
	game.AddAlly(Position(2, 0));
	game.SetCell(Position(5, 0), Cell(CellType::Wall));
	game.SetCell(Position(3, 2), Cell(CellType::Slow));

	BoardGenerator generator(random);
	generator.Fill(game);

	GameController controller(game);
	controller.Run();
	return 0;
}