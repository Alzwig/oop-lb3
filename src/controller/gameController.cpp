#include "gameController.h"
#include "../abilities/abilityFactory.h"
#include "../save/gameSave.h"

#include <exception>

GameController::GameController(const ConsoleInput& input, const GameSave& save, ConsoleRender& render):
	render_(render),
	input_(input),
	save_(save),
	selectionMenu_(input_, render_),
	abilityMenu_(selectionMenu_),
	rankUpMenu_(selectionMenu_) {
}

TurnAction GameController::ReadAction(Game& game) {
	const KeyBindings& bindings = input_.GetBindings();
	render_.Draw(game, bindings.GetSlotKeys());
	CollectNotices(game);
	PrintMessages();

	std::string controls = std::string("(") + bindings.GetKey(Command::MoveUp)
		+ '/' + bindings.GetKey(Command::MoveLeft)
		+ '/' + bindings.GetKey(Command::MoveDown)
		+ '/' + bindings.GetKey(Command::MoveRight)
		+ " - ход, слоты [" + bindings.GetSlotKeys() + "]"
		+ ", " + bindings.GetKey(Command::UseItem) + " - инвентарь"
		+ ", " + bindings.GetKey(Command::SwitchView) + " - режим отображения"
		+ ", " + bindings.GetKey(Command::EndTurn) + " - конец хода"
		+ ", " + bindings.GetKey(Command::Save) + " - сохранить"
		+ ", " + bindings.GetKey(Command::Load) + " - загрузить"
		+ ", " + bindings.GetKey(Command::Exit) + " - выход в меню)";
	render_.ShowMessage(controls);
	render_.ShowPrompt("> ");

	Command command = input_.ReadCommand();
	switch (command) {
		case Command::Exit:
			return TurnAction::ExitToMenu;
		case Command::Save:
			return TurnAction::Save;
		case Command::Load:
			return TurnAction::Load;
		case Command::EndTurn:
			return TurnAction::EndTurn;
		case Command::MoveUp:
			return TryMovePlayer(game, 0, -1);
		case Command::MoveDown:
			return TryMovePlayer(game, 0, 1);
		case Command::MoveLeft:
			return TryMovePlayer(game, -1, 0);
		case Command::MoveRight:
			return TryMovePlayer(game, 1, 0);
		case Command::SwitchView:
			render_.SwitchMode();
			break;
		case Command::UseItem:
			TryUseItem(game);
			break;
		default: {
			auto index = input_.GetSlotIndex(command);
			if (index.has_value()) {
				TryUseAbility(game, *index);
			} else {
				AddMessage("Неизвестная команда");
			}
			break;
		}
	}
	return TurnAction::Continue;
}

void GameController::ShowRules(const GameRules& rules) const {
	const char* difficultyNames[] = {"лёгкая", "обычная", "сложная"};
	const char* modifierNames[] = {
		"Одна способность за ход",
		"Случайный статус в начале хода",
		"Статусы сохраняются между уровнями",
		"Способности нельзя улучшать"
	};
	render_.ShowMessage(std::string("Сложность: ") + difficultyNames[static_cast<int>(rules.GetDifficulty())]);
	for (GameModifier modifier : rules.GetModifiers()) {
		render_.ShowMessage(std::string("Модификатор: ") + modifierNames[static_cast<int>(modifier)]);
	}
}

void GameController::ShowLevel(int levelNumber) const {
	render_.ShowMessage("\nУровень " + std::to_string(levelNumber));
}

void GameController::ShowResult(const Game& game, bool victory) {
	render_.Draw(game, input_.GetBindings().GetSlotKeys());
	PrintMessages();
	render_.ShowMessage(victory ? "Победа!" : "Поражение");
}

bool GameController::ChooseStartingAbility(Game& game) {
	std::optional<AbilityType> type = abilityMenu_.ChooseStartingAbility();
	if (!type.has_value()) {
		return false;
	}
	AbilityFactory factory;
	game.GetPlayer().GetAbilities().Add(factory.Create(*type));
	return true;
}

void GameController::TryUseAbility(Game& game, std::size_t index) {
	PlayerRobot& player = game.GetPlayer();
	try {
		if (index >= player.GetAbilities().GetCount()) {
			AddMessage("Нет способности с таким номером");
			return;
		}
		std::optional<Position> target;
		if (player.GetAbilities().Get(index).RequiresTarget()) {
			render_.ShowPrompt("Координаты цели (x y): ");
			target = input_.ReadPosition();
			if (!target.has_value()) {
				AddMessage("Неверные координаты");
				return;
			}
		}
		if (!game.UseAbility(player, index, target)) {
			AddMessage("Перегрузка: способность не сработала");
		}
		CollectNotices(game);
	} catch (const std::exception& e) {
		AddMessage(std::string("Нельзя: ") + e.what());
	}
}

TurnAction GameController::TryMovePlayer(Game& game, int offsetX, int offsetY) {
	Robot& player = game.GetPlayer();
	try {
		Position from = game.GetBoard().GetPositionOf(player);
		Position target(from.GetX() + offsetX, from.GetY() + offsetY);
		game.MoveRobot(player, target);
		CollectNotices(game);
	} catch (const std::exception& error) {
		AddMessage(std::string("Нельзя: ") + error.what());
		return TurnAction::Continue;
	}
	return player.GetRemainingSpeed() == 0 ? TurnAction::EndTurn : TurnAction::Continue;
}

TurnAction GameController::ResolveRankUps(Game& game) {
	PlayerRobot& player = game.GetPlayer();
	while (player.GetPendingRankUps() > 0) {
		PrintMessages();
		std::optional<RankUpChoice> choice;
		TurnAction action = rankUpMenu_.Choose(player, choice, !game.GetRules().HasModifier(GameModifier::NoAbilityUpgrades));
		if (action != TurnAction::Continue) {
			return action;
		}
		if (choice.has_value()) {
			game.ApplyRankUpChoice(*choice);
		} else {
			player.DiscardRankUp();
		}
	}
	return TurnAction::Continue;
}

void GameController::TryUseItem(Game& game) {
	Inventory& inventory = game.GetPlayer().GetInventory();
	if (inventory.GetCount() == 0) {
		AddMessage("Инвентарь пуст");
		return;
	}
	render_.ShowPrompt("Клавиша предмета: ");
	Command command = input_.ReadCommand();
	if (command == Command::Exit) {
		return;
	}
	auto index = input_.GetSlotIndex(command);
	if (!index.has_value() || *index >= inventory.GetCount()) {
		AddMessage("Нет предмета с таким номером");
		return;
	}
	AddMessage(std::string("Использовано: ") + inventory.Get(*index).GetName());
	inventory.Use(*index, game.GetPlayer());
}

void GameController::CollectNotices(Game& game) {
	for (const std::string& notice : game.TakeNotices()) {
		AddMessage(notice);
	}
}

void GameController::SaveProgress(const GameProgress& progress) {
	try {
		save_.Save(progress);
		AddMessage("Игра сохранена");
	} catch (const std::exception& error) {
		AddMessage(std::string("Не удалось сохранить игру: ") + error.what());
	}
}

std::unique_ptr<GameProgress> GameController::TryLoadProgress() {
	try {
		auto loaded = save_.Load();
		AddMessage("Игра загружена");
		return loaded;
	} catch (const std::exception& error) {
		AddMessage(std::string("Не удалось загрузить игру: ") + error.what());
		return nullptr;
	}
}

void GameController::AddMessage(const std::string& text) {
	messages_.push_back(text);
}

void GameController::PrintMessages() {
	for (const std::string& message : messages_) {
		render_.ShowMessage(message);
	}
	messages_.clear();
}
