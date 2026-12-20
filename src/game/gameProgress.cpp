#include "gameProgress.h"

#include <stdexcept>
#include <utility>

GameProgress::GameProgress(GameMode mode):
	mode_(mode) {
	if (mode != GameMode::Random && mode != GameMode::Endless) {
		throw std::invalid_argument("Некорректный режим игры");
	}
}

GameProgress::GameProgress(const std::string& fixedLevelPath):
	mode_(GameMode::Fixed),
	fixedLevels_(std::in_place, random_, fixedLevelPath) {
}

GameProgress::GameProgress(const std::vector<std::vector<std::string>>& layouts):
	mode_(GameMode::Fixed),
	fixedLevels_(std::in_place, random_, layouts) {
}

GameMode GameProgress::GetMode() const {
	return mode_;
}

int GameProgress::GetLevelNumber() const {
	return levelNumber_;
}

const GameRules& GameProgress::GetRules() const {
	return game_ == nullptr ? rules_ : game_->GetRules();
}

void GameProgress::SetRules(const GameRules& rules) {
	if (game_ != nullptr) {
		throw std::logic_error("Правила партии задаются до создания уровня");
	}
	rules_ = rules;
}

Game* GameProgress::GetGame() {
	return game_.get();
}

const Game* GameProgress::GetGame() const {
	return game_.get();
}

RandomGenerator& GameProgress::GetRandom() {
	return random_;
}

const RandomGenerator& GameProgress::GetRandom() const {
	return random_;
}

FixedLevelSource& GameProgress::GetFixedLevels() {
	return fixedLevels_.value();
}

const FixedLevelSource& GameProgress::GetFixedLevels() const {
	return fixedLevels_.value();
}

void GameProgress::SetLevel(int number, std::unique_ptr<Game> game) {
	if (game == nullptr || number < 1 ||
		(mode_ == GameMode::Random && number > RANDOM_LEVEL_COUNT) ||
		(mode_ == GameMode::Fixed && static_cast<std::size_t>(number) > GetFixedLevels().GetLayouts().size())) {
		throw std::invalid_argument("Некорректный номер уровня");
	}
	levelNumber_ = number;
	game_ = std::move(game);
}
