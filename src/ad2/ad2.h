#pragma once

#include <windows.h>
#include <filesystem>
#include <unordered_map>
#include <enchantum/enchantum.hpp>

// Astro Duel 2 base game content
namespace ad2
{
	// AstroDuel2 executable module
	extern HINSTANCE ad2Module;

	// The game's resources directory ("Astro Duel 2/res")
	extern std::filesystem::path resourcesPath;

	bool Init();

#pragma region Game Data / Types
	#define ASSERT_OFFSET(T, f, offset) static_assert(offsetof(T, f) == (offset), #T "::" #f " offset mismatch")
	#define ASSERT_SIZE(T, size) static_assert(sizeof(T) == size, #T " size mismatch")

	constexpr int levelPoolCap = 12; // Maximum number of levels to select from in the versus level pool (Pilot Hunters / Team Annihilation)
	constexpr int levelDeathmatchCap = 20; // Maximum number of levels shown in the deathmatch level select UI

	enum class VersusMode
	{
		PilotHunters,
		TeamAnnihilation,
		Deathmatch,
		CashGrab
	};

	// See enchantum traits for min/max
	enum class WorldType
	{
		Invalid = 0,

		Mines,
		Frontier,
		Flare,
		DarkLab,
		EchoCity,
		Highrise,
		Sunken,
		Graveyard,
		GasRigs,
		MoonBase,
		Urspace,
		Void,
		Legacy,
		Up,
		Unsorted,
	};

	struct WorldData
	{
		uint8_t _pad0[12];
		int levelCount;
	};
	ASSERT_SIZE(WorldData, 16);

	struct TmxCache
	{
		void* vTable;
		std::string fallbackTmx;
		std::unordered_map<std::string, std::string> maps;
		std::unordered_map<std::string, std::string> mapsData;
	};
	ASSERT_SIZE(TmxCache, 168);

	struct Pilot
	{
		void* vTable;
		uint8_t _pad0[1992];
		int pilotsIndex; // index into GameLayer::pilots
		bool isShipActive;
		uint8_t _pad1[1048];
		uint32_t state; // 0 - player, 1 - bot, 2 - none
	};
	ASSERT_OFFSET(Pilot, pilotsIndex, 0x7D0);
	ASSERT_OFFSET(Pilot, isShipActive, 0x7D4);
	ASSERT_OFFSET(Pilot, state, 0xBF0);

	constexpr int GameLayer_PilotArraySize = 7;
	struct GameLayer // : cocos Layer
	{
		void* vTable;
		uint8_t _pad0[1190];
		uint8_t isInPlay;
		uint8_t _pad1[273];
		Pilot* pilots[GameLayer_PilotArraySize]; // index 0 unused?
		uint8_t _pad2[8648];
	};
	ASSERT_SIZE(GameLayer, 10176);
	ASSERT_OFFSET(GameLayer, isInPlay, 0x4AE);
	ASSERT_OFFSET(GameLayer, pilots, 0x5C0);

	struct VersusModeManager;

	#undef ASSERT_SIZE
	#undef ASSERT_OFFSET
#pragma endregion
}

template<>
struct enchantum::enum_traits<ad2::WorldType>
{
	constexpr static auto min = std::to_underlying(ad2::WorldType::Mines);
	constexpr static auto max = std::to_underlying(ad2::WorldType::Unsorted);
};
