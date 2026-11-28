#include "ad2.h"

#include <MinHook.h>

#include "debug/log.h"

// extern globals
HINSTANCE ad2::ad2Module = nullptr;
std::filesystem::path ad2::resourcesPath;

namespace
{
	std::string_view category = "ad2";
}

bool ad2::Init()
{
	ad2Module = GetModuleHandleA(nullptr);

	// Cache the location of the resources directory
	char ad2ModulePathString[MAX_PATH] = {};
	if (GetModuleFileNameA(ad2Module, ad2ModulePathString, MAX_PATH))
	{
		std::filesystem::path ad2ModulePath = ad2ModulePathString;
		if (ad2ModulePath.has_parent_path())
		{
			resourcesPath = ad2ModulePath.parent_path().append("res");
		}
		else
		{
			debug::Log(category, "No parent path for ad2Module {}", ad2ModulePathString);
			return false;
		}
	}
	else
	{
		debug::Log(category, "GetModuleFileName for ad2Module FAILED");
		return false;
	}

	// Initialize Minhook for the ad2::functions hooking utilities
	if (MH_Initialize() != MH_OK)
	{
		debug::Log(category, "MH_Initialize FAILED");
		return false;
	}

	return true;
}
