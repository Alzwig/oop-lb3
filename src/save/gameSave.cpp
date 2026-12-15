#include "gameSave.h"
#include "levelSave.h"

#include <filesystem>
#include <fstream>
#include <random>
#include <sstream>
#include <stdexcept>

namespace {
const std::streamoff MAX_FILE_SIZE = 1024 * 1024;
}

GameSave::GameSave(const std::string& path):
	path_(path) {
}

void GameSave::Save(const GameProgress& progress) const {
	const Game* game = progress.GetGame();
	if (game == nullptr || game->GetCurrentTeam() != Team::Player || game->IsDefeat()) {
		throw std::runtime_error("Сохраниться можно во время хода игрока");
	}
	const GameRules& rules = game->GetRules();
	SaveJson modifiers = SaveJson::array();
	for (GameModifier modifier : rules.GetModifiers()) {
		modifiers.push_back(SaveFormat::MODIFIERS.at(static_cast<int>(modifier)));
	}
	LevelSave levelSave;
	SaveJson data = {
		{"version", SaveFormat::VERSION},
		{"mode", SaveFormat::MODES.at(static_cast<int>(progress.GetMode()))},
		{"levelNumber", progress.GetLevelNumber()},
		{"rules", {
			{"difficulty", SaveFormat::DIFFICULTIES.at(static_cast<int>(rules.GetDifficulty()))},
			{"modifiers", std::move(modifiers)}
		}},
		{"level", levelSave.Write(*game)}
	};
	if (progress.GetMode() == GameMode::Fixed) {
		data["fixedLevels"] = progress.GetFixedLevels().GetLayouts();
	}
	std::ostringstream randomState;
	progress.GetRandom().WriteState(randomState);
	data["randomState"] = randomState.str();

	std::string contents = data.dump(2) + "\n";
	if (contents.size() > static_cast<std::size_t>(MAX_FILE_SIZE)) {
		throw std::runtime_error("Сохранение слишком большое");
	}
	std::filesystem::path temporaryPath = path_ + "." + std::to_string(std::random_device{}()) + ".tmp";
	try {
		std::ofstream file(temporaryPath, std::ios::binary);
		file << contents;
		file.close();
		if (!file) {
			throw std::runtime_error("Не удалось записать файл сохранения");
		}
		std::filesystem::rename(temporaryPath, path_);
	} catch (...) {
		std::error_code error;
		std::filesystem::remove(temporaryPath, error);
		throw;
	}
}

std::unique_ptr<GameProgress> GameSave::Load() const {
	SaveJson data;
	try {
		data = SaveJson::parse(ReadFile());
	} catch (const SaveJson::parse_error& error) {
		throw std::runtime_error("Некорректный JSON в файле " + path_ + ", байт " + std::to_string(error.byte));
	}

	SaveReader reader(data);
	int version = reader.ReadNumber("version", 1, SaveFormat::VERSION);
	GameMode mode = static_cast<GameMode>(reader.ReadChoice("mode", SaveFormat::MODES));
	int levelNumber = reader.ReadNumber("levelNumber", 1);
	std::unique_ptr<GameProgress> progress;
	if (mode == GameMode::Fixed) {
		const auto& layouts = reader.ReadArray("fixedLevels", 1, std::numeric_limits<int>::max());
		progress = std::make_unique<GameProgress>(layouts.get<std::vector<std::vector<std::string>>>());
	} else {
		progress = std::make_unique<GameProgress>(mode);
	}
	if (version >= 3) {
		progress->SetRules(ReadRules(data.at("rules")));
	}
	RandomGenerator& random = progress->GetRandom();
	std::istringstream randomState(reader.ReadString("randomState"));
	random.ReadState(randomState);
	randomState >> std::ws;
	if (!randomState.eof()) {
		throw std::runtime_error("Лишние данные в состоянии генератора случайных чисел");
	}

	LevelSave levelSave;
	const SaveJson& level = data.at("level");
	auto game = levelSave.Read(level, random, progress->GetRules());
	if (version >= 3) {
		game->RestorePlayerAbilityUsed(SaveReader(level).ReadFlag("playerAbilityUsed"));
	}
	progress->SetLevel(levelNumber, std::move(game));
	return progress;
}

GameRules GameSave::ReadRules(const SaveJson& data) const {
	SaveReader reader(data);
	Difficulty difficulty = static_cast<Difficulty>(reader.ReadChoice("difficulty", SaveFormat::DIFFICULTIES));
	std::vector<GameModifier> modifiers;
	for (const auto& entry : reader.ReadArray("modifiers", 0, static_cast<int>(SaveFormat::MODIFIERS.size()))) {
		if (!entry.is_string()) {
			throw std::runtime_error("Имя модификатора должно быть строкой");
		}
		std::string name = entry.get<std::string>();
		auto modifier = std::find(SaveFormat::MODIFIERS.begin(), SaveFormat::MODIFIERS.end(), name);
		if (modifier == SaveFormat::MODIFIERS.end()) {
			throw std::runtime_error("Неизвестный модификатор игры: " + name);
		}
		modifiers.push_back(static_cast<GameModifier>(modifier - SaveFormat::MODIFIERS.begin()));
	}
	return GameRules(difficulty, modifiers);
}

std::string GameSave::ReadFile() const {
	std::ifstream file(path_, std::ios::binary | std::ios::ate);
	if (!file) {
		throw std::runtime_error("Не удалось открыть файл " + path_);
	}
	std::streamoff size = file.tellg();
	if (size <= 0 || size > MAX_FILE_SIZE) {
		throw std::runtime_error("Некорректный размер файла сохранения");
	}
	file.seekg(0);
	std::string contents(static_cast<std::size_t>(size), '\0');
	if (!file.read(contents.data(), size)) {
		throw std::runtime_error("Не удалось прочитать файл сохранения");
	}
	return contents;
}
