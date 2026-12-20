#ifndef SAVE_FORMAT_H
#define SAVE_FORMAT_H

#include "../third_party/nlohmann/json.hpp"

#include <array>

using SaveJson = nlohmann::ordered_json;

namespace SaveFormat {
inline constexpr int VERSION = 3;
inline constexpr int MAX_FIELD_SIZE = 10;
inline constexpr int MAX_CELL_STATUSES = 2;
inline constexpr int MAX_ROBOT_STATUSES = 4;
inline constexpr std::array DIFFICULTIES = {"easy", "normal", "hard"};
inline constexpr std::array MODIFIERS = {"one_ability_per_turn", "random_status_each_turn",
	"keep_statuses_between_levels", "no_ability_upgrades"};
inline constexpr std::array MODES = {"fixed", "random", "endless"};
inline constexpr std::array CELL_TYPES = {"normal", "slow", "wall"};
inline constexpr std::array TEAMS = {"player", "ally", "enemy"};
inline constexpr std::array ABILITIES = {"area_strike", "ranged_strike", "heal", "teleport"};
inline constexpr std::array STATUSES = {"slow", "overload", "burn", "shield", "item_pickup"};
inline constexpr std::array ITEMS = {"attack_boost", "energy_potion", "health_potion"};
}

#endif
