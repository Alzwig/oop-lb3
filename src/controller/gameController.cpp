#include "gameController.h"
#include "../abilities/abilityFactory.h"

#include <exception>
#include <iostream>

namespace {
const char EXIT_KEY = 'x';
const char END_TURN_KEY = 'q';
const char ITEM_KEY = 'i';
const char MODE_KEY = 'm';
}

GameController::GameController(Game& game):
	game_(game),
	abilityMenu_(input_),
	rankUpMenu_(input_) {
}

void GameController::Run() {
	bool isRunning = ChooseStartingAbility();
	while (isRunning) {
		isRunning = ResolveRankUps();
		if (!isRunning) {
			break;
		}
		render_.Draw(game_);
		PrintMessages();

		char key = input_.ReadKey();
		bool endTurn = false;
		if (key == EXIT_KEY) {
			isRunning = false;
		} else if (key == MODE_KEY) {
			render_.SwitchMode();
		} else if (key == ITEM_KEY) {
			TryUseItem();
		} else if (IsAbilityKey(key)) {
			TryUseAbility(key);
		} else if (key == END_TURN_KEY) {
			endTurn = true;
		} else if (TryMovePlayer(key)) {
			endTurn = game_.GetPlayer().GetRemainingSpeed() == 0;
		}

		if (isRunning && TryFinishGame()) {
			isRunning = false;
		}
		if (isRunning && endTurn) {
			game_.EndPlayerTurn();
			if (TryFinishGame()) {
				isRunning = false;
			}
		}
	}
}

bool GameController::ChooseStartingAbility() {
	std::optional<AbilityType> type = abilityMenu_.ChooseStartingAbility();
	if (!type.has_value()) {
		return false;
	}
	AbilityFactory factory;
	game_.GetPlayer().GetAbilities().Add(factory.Create(*type));
	return true;
}

bool GameController::IsAbilityKey(char key) const {
	return key >= '1' && key <= '9';
}

bool GameController::TryUseAbility(char key) {
	PlayerRobot& player = game_.GetPlayer();
	std::size_t index = static_cast<std::size_t>(key - '1');
	try {
		if (index >= player.GetAbilities().GetCount()) {
			AddMessage("Нет способности с таким номером");
			return false;
		}
		std::optional<Position> target;
		if (player.GetAbilities().Get(index).RequiresTarget()) {
			std::cout << "Координаты цели (x y): ";
			target = input_.ReadPosition();
			if (!target.has_value()) {
				AddMessage("Неверные координаты");
				return false;
			}
		}
		if (!game_.UseAbility(player, index, target)) {
			AddMessage("Перегрузка: способность не сработала");
		}
		PrintNotices();
	} catch (const std::exception& e) {
		AddMessage(std::string("Нельзя: ") + e.what());
		return false;
	}
	return true;
}

bool GameController::TryMovePlayer(char key) {
	if (!keyParser_.IsMoveKey(key)) {
		AddMessage("Неизвестная команда");
		return false;
	}
	try {
		Robot& player = game_.GetPlayer();
		Position from = game_.GetBoard().GetPositionOf(player);
		game_.MoveRobot(player, keyParser_.GetTarget(key, from));
		PrintNotices();
	} catch (const std::exception& e) {
		AddMessage(std::string("Нельзя: ") + e.what());
		return false;
	}
	return true;
}

bool GameController::TryFinishGame() {
	if (game_.IsVictory()) {
		render_.Draw(game_);
		std::cout << "Победа!\n";
		return true;
	}
	if (game_.IsDefeat()) {
		render_.Draw(game_);
		std::cout << "Поражение\n";
		return true;
	}
	return false;
}

bool GameController::ResolveRankUps() {
	PlayerRobot& player = game_.GetPlayer();
	while (player.GetPendingRankUps() > 0) {
		bool hasOptions = false;
		std::optional<RankUpChoice> choice = rankUpMenu_.Choose(player, hasOptions);
		if (!hasOptions) {
			player.DiscardRankUp();
			continue;
		}
		if (!choice.has_value()) {
			return false;
		}
		player.ApplyRankUpChoice(*choice);
	}
	return true;
}

bool GameController::TryUseItem() {
	Inventory& inventory = game_.GetPlayer().GetInventory();
	if (inventory.GetCount() == 0) {
		AddMessage("Инвентарь пуст\n");
		return false;
	}
	std::cout << "Номер предмета: ";
	char key = input_.ReadKey();
	int index = key - '1';
	if (index < 0 || index >= static_cast<int>(inventory.GetCount())) {
		AddMessage("Нет предмета с таким номером\n");
		return false;
	}
	AddMessage(std::string("Использовано: ") + inventory.Get(index).GetName());
	inventory.Use(static_cast<std::size_t>(index), game_.GetPlayer());
	return true;
}

void GameController::PrintNotices() {
	for (const std::string& notice : game_.TakeNotices()) {
		AddMessage(notice);
	}
}

void GameController::AddMessage(const std::string& text) {
	messages_.push_back(text);
}

void GameController::PrintMessages() {
	for (const std::string& message : messages_) {
		std::cout << message << "\n";
	}
	messages_.clear();
}