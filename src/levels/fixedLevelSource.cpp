#include "fixedLevelSource.h"
#include "../statuses/itemPickupStatus.h"
#include "../statuses/statusFactory.h"

#include <fstream>
#include <stdexcept>

FixedLevelSource::FixedLevelSource(RandomGenerator& random, const std::string& path):
	random_(random) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("Не удалось открыть файл уровней: " + path);
	}
	std::vector<std::string> rows;
	std::string line;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (line.empty()) {
			AddLayout(rows);
			rows.clear();
		} else {
			rows.push_back(line);
		}
	}
	if (!file.eof()) {
		throw std::runtime_error("Ошибка чтения файла уровней: " + path);
	}
	AddLayout(rows);
	if (layouts_.empty()) {
		throw std::runtime_error("В файле нет уровней");
	}
}

FixedLevelSource::FixedLevelSource(RandomGenerator& random,
	const std::vector<std::vector<std::string>>& layouts):
	random_(random) {
	for (const auto& rows : layouts) {
		AddLayout(rows);
	}
	if (layouts_.empty()) {
		throw std::runtime_error("В сохранении нет фиксированных карт");
	}
}

const std::vector<std::vector<std::string>>& FixedLevelSource::GetLayouts() const {
	return layouts_;
}

void FixedLevelSource::AddLayout(const std::vector<std::string>& rows) {
	if (rows.empty()) {
		return;
	}
	int players = 0;
	int enemies = 0;
	std::string levelName = "Уровень " + std::to_string(layouts_.size() + 1);
	if (rows.size() > 10 || rows.front().size() > 10) {
		throw std::runtime_error(levelName + ": поле не должно быть больше 10 × 10");
	}
	for (const std::string& row : rows) {
		if (row.size() != rows.front().size()) {
			throw std::runtime_error(levelName + ": строки разной длины");
		}
		for (char symbol : row) {
			if (std::string(".#~PAETbsohi").find(symbol) == std::string::npos) {
				throw std::runtime_error(levelName + ": неизвестный символ " + symbol);
			}
			if (symbol == 'P') {
				++players;
			}
			if (symbol == 'E' || symbol == 'T') {
				++enemies;
			}
		}
	}
	if (players != 1 || enemies == 0) {
		throw std::runtime_error(levelName + ": требуется один игрок и хотя бы один враг");
	}
	layouts_.push_back(rows);
}

std::unique_ptr<Game> FixedLevelSource::Create(int levelNumber, Game* previousLevel, const GameRules& rules) const {
	if (levelNumber < 1) {
		throw std::invalid_argument("Номер уровня должен быть положительным");
	}
	if (static_cast<std::size_t>(levelNumber) > layouts_.size()) {
		return nullptr;
	}
	const auto& rows = layouts_[levelNumber - 1];
	int width = static_cast<int>(rows.front().size());
	int height = static_cast<int>(rows.size());
	auto game = std::make_unique<Game>(width, height, random_, rules);
	Position playerStart(0, 0);
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			Position position(x, y);
			if (rows[y][x] == 'P') {
				playerStart = position;
			} else {
				PlaceCell(*game, position, rows[y][x]);
			}
		}
	}
	game->AddPlayer(playerStart, previousLevel);
	return game;
}

void FixedLevelSource::PlaceCell(Game& game, const Position& position, char symbol) const {
	switch (symbol) {
		case '.':
			return;
		case '#':
			game.SetCell(position, Cell(CellType::Wall));
			return;
		case '~':
			game.SetCell(position, Cell(CellType::Slow));
			return;
		case 'A':
			game.AddAlly(position);
			return;
		case 'E':
		case 'T':
			game.AddEnemy(position, 1, symbol == 'E' ? AbilityType::Heal : AbilityType::Teleport);
			return;
		case 'i': {
			Cell cell(CellType::Normal);
			cell.AddStatus(ItemPickupStatus(ItemType::HealthPotion));
			game.SetCell(position, cell);
			return;
		}
		default:
			break;
	}

	StatusType status;
	switch (symbol) {
		case 'b': status = StatusType::Burn; break;
		case 's': status = StatusType::Slow; break;
		case 'o': status = StatusType::Overload; break;
		case 'h': status = StatusType::Shield; break;
		default: throw std::invalid_argument("Неизвестный символ уровня");
	}
	Cell cell(CellType::Normal);
	cell.AddStatus(*StatusFactory().Create(status));
	game.SetCell(position, cell);
}
