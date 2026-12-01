#pragma once

#include "ad2.h"
#include "ad2_functions.h"
#include "ad2_memory_offset.h"

namespace ad2::addresses
{
	constexpr MemoryOffsetOfFunction<decltype(functions::GetWorldData)> getWorldData{0x2AE190};
	constexpr MemoryOffsetOfFunction<decltype(functions::GetLevelPath)> getLevelPath{0x26C1C0};
	constexpr MemoryOffsetOfFunction<decltype(functions::GetGameLayer)> getGameLayer{0x193290};
	constexpr MemoryOffsetOfFunction<decltype(functions::DestroyShip)> destroyShip{0x20D600};
	constexpr MemoryOffsetOfFunction<decltype(functions::GetVersusModeManager)> getVersusModeManager{0x26B450};
	constexpr MemoryOffsetOfFunction<decltype(functions::DecideRoundEnd)> decideRoundEnd{0x27C2E0};

	constexpr MemoryOffsetOfType<VersusMode> versusMode{0x5B9FF0};
	constexpr MemoryOffsetOfType<TmxCache*> tmxCache{0x5DE838};

	constexpr MemoryOffset iatRegionStart{0x47E000};
	constexpr MemoryOffset iatRegionEnd{0x495A00};

	// 20-byte prologue, accurate post-VMP unpack
	constexpr MemoryOffset unpackPrologue{0x26CCE0};
	constexpr std::array<uint8_t, 20> unpackedPrologue =
	{
		0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x6C, 0x24, 0x10,
		0x48, 0x89, 0x74, 0x24, 0x18, 0x48, 0x89, 0x7C, 0x24, 0x20
	};
}
