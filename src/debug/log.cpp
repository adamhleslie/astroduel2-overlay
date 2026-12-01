#include "log.h"

#include <filesystem>
#include <shlobj_core.h>
#include <winnt.h>
#include <fstream>
#include <mutex>

// extern globals
std::mutex debug::detail::logMutex;
std::ofstream debug::detail::logStream;

bool debug::InitLog()
{
	// Construct the path to the log file
	std::filesystem::path logFilePath;
	{
		// Get the local app data path on windows, which our log file is relative to
		PWSTR appDataPath;
		if (SHGetKnownFolderPath(logFileFolderId, 0, nullptr, &appDataPath) != S_OK)
		{
			// Could not retrieve the local app data path
			CoTaskMemFree(appDataPath);
			return false;
		}
		logFilePath = std::filesystem::path{appDataPath};
		CoTaskMemFree(appDataPath);
	}
	logFilePath.append(logFile);

	if (!logFilePath.has_filename())
	{
		// No file provided
		return false;
	}

	if (logFilePath.has_parent_path())
	{
		std::error_code error;
		std::filesystem::create_directories(logFilePath.parent_path(), error);
		if (error.value())
		{
			// Could not create directories
			return false;
		}
	}

	detail::logStream.open(logFilePath, std::ofstream::out | std::ofstream::trunc);
	return detail::logStream.is_open();
}
