#include "appfn_pathtool.hpp"
#include "appfn_consts.h"

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#include <pwd.h>
#include <unistd.h>
#elif defined(_WIN32)
#include <Windows.h>
#include <shlobj.h>
#endif
#include <iostream>
std::filesystem::path appfn::PathTool::pResources;
std::filesystem::path appfn::PathTool::pDocuments;

void appfn::PathTool::initialise() {
	namespace fs = std::filesystem;
	// main/basic function for formations path for next movaments in needed directories
	// first App folder
	// 2nd path to usr/doc/Appname (test on MacOSX or unix like)
#ifdef __APPLE__

#elif defined(_WIN32)
	// ask where we from was called (path to "appFolder"/resources)
	pResources = initPathApplicationDirectory() / "resouces";
	// "hey syscall, we need path for saaving our shit, tell wheere we can do it, thx"
	// (c) Novarior
	pDocuments = initPathHomeDirectory();
#endif
}

std::filesystem::path appfn::PathTool::initPathHomeDirectory() {
	std::filesystem::path buff;
#ifdef __APPLE__
	if (const passwd* user = getpwuid(getuid()); user && user->pw_dir)
		buff = std::filesystem::path(user->pw_dir) / "Library" / "Application Support" / "Ekzeckt";
	return buff;
#elif defined(_WIN32)
	PWSTR path = nullptr;
	if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_SavedGames, 0, nullptr, &path)) && path)
		buff = std::filesystem::path(path) / appfn::path::sfile::app_name;
	CoTaskMemFree(path);
	return buff;
#endif
	if (pDocuments.empty())
		std::cerr << "Could not find the Ekzeckt settings directory.\n";
	return buff;
}

std::filesystem::path appfn::PathTool::initPathApplicationDirectory() {
	std::filesystem::path buffer;
#ifdef __APPLE__
	CFURLRef resourceURL = CFBundleCopyResourcesDirectoryURL(CFBundleGetMainBundle());
	if (!resourceURL) {
		std::cerr << "App canno't get acsess to resources" << std::endl;
		return;
	}

	char resourcePath[PATH_MAX];
	if (!CFURLGetFileSystemRepresentation(resourceURL, true, reinterpret_cast<UInt8*>(resourcePath), PATH_MAX)) {
		CFRelease(resourceURL);
		std::cerr << "App Can't convert data to path" << std::endl;
		return;
	}

	CFRelease(resourceURL);
	pResources = resourcePath;
#elif _WIN32
#if defined(_MSC_VER)
	wchar_t path[1024] = {0};
	// ask system where from was run app and tell "we need path to us"
	GetModuleFileNameW(nullptr, path, FILENAME_MAX);
	buffer = path;
	// + res folder
	buffer = std::filesystem::path(buffer).parent_path();

	return buffer;
#else
	char path[FILENAME_MAX];
	ssize_t count = readlink("/proc/self/exe", path, FILENAME_MAX);
	pResources std::filesystem::path(std::string(path, (count > 0) ? count : 0)) / fResoures;
#endif
#endif /* SYSTEMFUNCTIONUNIX */
#ifdef _DEBUG
	std::wcout << "initPHR():: " << pResources << '\n';
#endif
}

bool appfn::PathTool::createAppSaveDirectories() {
	namespace fs = std::filesystem;
	std::error_code ec;
	const fs::path dir = pDocuments;

	try {
		if (!fs::is_directory(dir))
			std::cerr << "Expected a correct namepath for directories.\n";

		if (fs::is_directory(dir) && fs::exists(dir)) {
			std::cout << "PASS: Directories exist, no need recreate\n";
			return true;
		}

		const bool adc = fs::create_directories(dir, ec);
		if (!adc || !fs::is_directory(dir) || ec) {
			std::cerr << "FAIL: first run did not create any folders: " << ec.message() << '\n';
			return false;
		}
		std::cout << "PASS: was created " << dir << '\n';
	} catch (const std::filesystem::filesystem_error& e) {
		std::cerr << "FAIL: " << e.what() << '\n';
		return false;
	}
	return true; /// allpass
}


std::filesystem::path appfn::PathTool::getPathDocumentsDirectory() {
	return pDocuments;
}

std::filesystem::path appfn::PathTool::getPathResourcesDir() {
	return pResources;
}