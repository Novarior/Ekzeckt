#ifndef CORE_APPFN_PATH_H
#define CORE_APPFN_PATH_H

#include <filesystem>
#include <iostream>
#include <sstream>

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#include <pwd.h>
#include <unistd.h>
#elif _WIN32
#include <Windows.h>
#include <shlobj.h>
#endif


namespace appfn {
class PathTool {
private:
	static std::filesystem::path pResources;
	static std::filesystem::path pDocuments;
public:
	PathTool() {}
	~PathTool() {}
	// init path for exe folder and FOLDERID_SavedGames
	static void initialise();
	static std::filesystem::path initPathHomeDirectory();
	static std::filesystem::path initPathApplicationDirectory();

	static bool createAppSaveDirectories();

	static std::filesystem::path getPathDocumentsDirectory();
	static std::filesystem::path getPathResourcesDir();
};
};
#endif /* CORE_PATH_TEST_H */