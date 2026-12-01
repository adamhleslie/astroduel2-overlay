#pragma once

#include <MinHook.h>
#include <windows.h>

#include "ad2.h"
#include "ad2_memory_offset.h"
#include "debug/log.h"

namespace ad2::functions
{
	// Function declarations - do not call, they are not defined!
	// See template type usage in ad2::addresses
	WorldData* GetWorldData(WorldData* out, int worldType);
	void GetLevelPath(std::string* levelPathOut, int worldType, int levelNum, bool forUi);
	GameLayer* GetGameLayer();
	void DestroyShip(Pilot* pilot);
	VersusModeManager* GetVersusModeManager();
	void DecideRoundEnd(VersusModeManager* versusModeManager, bool force);

	namespace detail
	{
		constexpr std::string_view category = "hook";
	}

	// Hooks game function via Minhook.
	template<typename T>
	bool HookFunction(const MemoryOffset& target, T* hook, T*& original, const std::string& name)
	{
		LPVOID targetAddress = target.ToAddress();
		LPVOID hookAddress = reinterpret_cast<LPVOID>(hook);
		LPVOID* originalAddress = reinterpret_cast<LPVOID*>(&original);
		if (MH_CreateHook(targetAddress, hookAddress, originalAddress) != MH_OK)
		{
			debug::Log(detail::category, "{} - MH_CreateHook failed at {}", name, target);
			return false;
		}
		if (MH_EnableHook(targetAddress) != MH_OK)
		{
			debug::Log(detail::category, "{} - MH_EnableHook failed at {}", name, target);
			MH_RemoveHook(targetAddress);
			return false;
		}
		debug::Log(detail::category, "{} - Hook installed at {}", name, target);
		return true;
	}

	// Helper function to get the calling address of a hooked game function.
	// TODO: Refactor to use std::stacktrace
	inline void* GetCallerReturnAddress()
	{
		// Skip over the caller of this function, to their caller (the caller's call site)
		PVOID backTrace[1];
		RtlCaptureStackBackTrace(1, 1, backTrace, nullptr);
		return backTrace[0];
	}

	template<typename T>
		requires std::is_function_v<T>
	struct Hookable
	{
		using Type = T;

		Hookable(MemoryOffsetOfFunction<T> offset, std::string name) : offset{offset}, name{name} { }

		T* original = nullptr;
		MemoryOffsetOfFunction<T> offset;
		std::string name;

		template<typename... Args>
		auto operator()(Args&&... args) const
		{
			return offset()(std::forward<Args>(args)...);
		}

		bool Hook(T* hook)
		{
			return HookFunction(offset, hook, original, name);
		}
	};
}
