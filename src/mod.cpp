#include "mod.h"

#include <array>
#include <cstdint>
#include <filesystem>
#include <thread>

#include "ad2/ad2.h"
#include "ad2/ad2_addresses.h"
#include "debug/filesystem_logging.h"
#include "level_pool.h"
#include "overlay.h"
#include "debug/log.h"

// extern globals
HINSTANCE mod::dllModule = nullptr;

namespace
{
	constexpr std::string_view category = "mod";
	constexpr std::string_view unpackCategory = "unpack-gate";

	// When DLL loaded, the VMP stub has NOT run yet and not unpacked the game's executable yet.
	// Poll until the unpacked image is verifiable, checking the 20-byte prologue defined in ad2::addresses.
	constexpr int unpackTestIterations = 450;
	constexpr int unpackTestDelayMs = 45;
	constexpr int unpackMaxLogCount = 10;
	constexpr int unpackLogModulo = 5;

	bool WaitForUnpack()
	{
		const uint8_t* prologue = ad2::addresses::unpackPrologue.ToAddress<uint8_t>();
		auto tStart = std::chrono::high_resolution_clock::now();
		auto getDuration = [tStart]
		{
			auto tEnd = std::chrono::high_resolution_clock::now();
			return std::chrono::duration_cast<std::chrono::duration<double>>(tEnd - tStart).count();
		};

		int logCount = 0;
		for (int i = 0; i < unpackTestIterations; ++i)
		{
			if (memcmp(prologue, ad2::addresses::unpackedPrologue.data(), ad2::addresses::unpackedPrologue.size()) == 0)
			{
				debug::Log(unpackCategory, "Unpacked after {:.2f}s", getDuration());
				return true;
			}
			if ((i % unpackLogModulo == 0) && (++logCount <= unpackMaxLogCount))
			{
				debug::Log(unpackCategory, "Still packed after {:.2f}s ...", getDuration());
			}

			std::this_thread::sleep_for(std::chrono::milliseconds{unpackTestDelayMs});
		}

		debug::Log(unpackCategory, "TIMEOUT after {} - packed bytes at {}: {:02X} {:02X} {:02X} .. {:02X} {:02X} {:02X}", getDuration(),
		           ad2::addresses::unpackPrologue, prologue[0], prologue[1], prologue[2], prologue[17], prologue[18], prologue[19]);
		return false;
	}
}

void mod::Main()
{
	if (!debug::InitLog())
	{
		// TODO: Display error in overlay
		return;
	}

	if (!ad2::Init())
	{
		debug::Log(category, "ABORTING - ad2 not initialized");
		return;
	}

	debug::Log(category, "build {} {} | pid={} | dllModule={} ad2Module={}", __DATE__, __TIME__, GetCurrentProcessId(),
	           reinterpret_cast<void*>(dllModule), reinterpret_cast<void*>(ad2::ad2Module));

	// Read files from disk to build our level pool asap, since we are in a race condition against the game thread's unpack + file loading
	level_pool::Init();

	// Wait until VMP has unpacked the image in place
	if (!WaitForUnpack())
	{
		debug::Log(category, "ABORTING - game not unpacked");
		return;
	}

	// Initialize the overlay
	if (!overlay::Init())
	{
		debug::Log(category, "ABORTING - overlay not initialized");
		return;
	}

	// Install hooks
	level_pool::InstallHooks();
	if constexpr (debug::verboseLoggingEnabled)
	{
		debug::filesystem_logging::InstallHooks();
	}
}
