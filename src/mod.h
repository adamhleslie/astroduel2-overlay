#pragma once

#include <windows.h>

// Mod's core main function
namespace mod
{
	// Mod's DLL module
	extern HINSTANCE dllModule;

	// Mod's Main function run on a thread spun up on DllMain
	void Main();
}
