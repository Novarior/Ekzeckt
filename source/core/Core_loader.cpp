#include "Core.h"

#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <limits>
#include <utility>

namespace {
namespace fs = std::filesystem;
using gfx::SoundCategory;

constexpr std::array volumes{
	std::pair{"master", SoundCategory::vol_MASTER},
	std::pair{"sfx", SoundCategory::vol_SFX},
	std::pair{"music", SoundCategory::vol_MUSIC},
	std::pair{"ambient", SoundCategory::vol_AMBIENT},
	std::pair{"entity", SoundCategory::vol_ENTITY},
	std::pair{"ui", SoundCategory::vol_UI},
	std::pair{"dialogue", SoundCategory::vol_DIALOGUE},
	std::pair{"foley", SoundCategory::vol_FOLEY},
	std::pair{"weapon", SoundCategory::vol_WEAPON},
	std::pair{"environment", SoundCategory::vol_ENVIRONMENT}
};

void configError(const fs::path& path, const char* message) {
	std::cerr << "Config " << path << ": " << message << '\n';
}

bool readUnsigned(const json& section, const char* key, unsigned& value) {
	const auto field = section.find(key);
	if (field == section.end())
		return true;
	if (!field->is_number_integer() ||
		(!field->is_number_unsigned() && field->get<json::number_integer_t>() < 0) ||
		field->get<json::number_unsigned_t>() > (std::numeric_limits<unsigned>::max)())
		return false;
	value = field->get<unsigned>();
	return true;
}

bool readBool(const json& section, const char* key, bool& value) {
	const auto field = section.find(key);
	if (field == section.end())
		return true;
	if (!field->is_boolean())
		return false;
	value = field->get<bool>();
	return true;
}

bool loadWindowSettings(const json& config, gfx::myGFXStruct& settings) {
	const auto window = config.find("cr_window");
	if (window == config.end())
		return true;
	if (!window->is_object())
		return false;

	auto next = settings;
	const auto title = window->find("title");
	if (title != window->end()) {
		if (!title->is_string())
			return false;
		next.title = title->get<std::string>();
	}
	const auto resolution = window->find("resolution");
	if (resolution != window->end()) {
		auto size = next.resolution.size;
		if (!resolution->is_object() ||
			!readUnsigned(*resolution, "width", size.x) ||
			!readUnsigned(*resolution, "height", size.y) ||
			size.x == 0 || size.y == 0)
			return false;
		next.updateResolution(size);
	}
	if (!readBool(*window, "fullscreen", next.fullscreen) ||
		!readBool(*window, "verticalSync", next.verticalSync) ||
		!readUnsigned(*window, "frameRateLimit", next.frameRateLimit) ||
		!readUnsigned(*window, "antialiasingLevel", next.contextSettings.antiAliasingLevel))
		return false;
	settings = std::move(next);
	return true;
}

bool loadSoundVolumes(const json& config, gfx::VolumeCollector& collector) {
	const auto sound = config.find("cr_sound_volumes");
	if (sound == config.end())
		return true;
	if (!sound->is_object())
		return false;
	auto next = collector.getCategoryVolumes();
	for (const auto& [key, category] : volumes) {
		const auto field = sound->find(key);
		if (field == sound->end())
			continue;
		if (!field->is_number())
			return false;
		const double volume = field->get<double>();
		if (!std::isfinite(volume) || volume < 0 || volume > 100)
			return false;
		next[category] = static_cast<float>(volume);
	}
	collector.setCategoryVolumes(next);
	return true;
}

void saveWindowSettings(json& config, const gfx::myGFXStruct& settings) {
	auto& window = config["cr_window"];
	window["title"] = settings.title;
	window["resolution"]["width"] = settings.resolution.size.x;
	window["resolution"]["height"] = settings.resolution.size.y;
	window["fullscreen"] = settings.fullscreen;
	window["verticalSync"] = settings.verticalSync;
	window["frameRateLimit"] = settings.frameRateLimit;
	window["antialiasingLevel"] = settings.contextSettings.antiAliasingLevel;
}

void saveSoundVolumes(json& config, const gfx::VolumeCollector& collector) {
	auto& sound = config["cr_sound_volumes"];
	for (const auto& [key, category] : volumes)
		sound[key] = collector.getCategoryVolume(category);
}

bool writeConfig(const fs::path& path, const json& config) {
	// Write beside the destination, then replace it only after the stream closes successfully.
	const auto contents = config.dump(4);
	const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
	auto scratch = path;
	scratch += ".tmp-" + std::to_string(stamp);
	std::error_code ec;
	if (!fs::create_directory(scratch, ec)) {
		configError(path, "cannot create temporary write directory");
		return false;
	}
	const auto temp = scratch / "settings.json";
	std::ofstream stream(temp, std::ios::binary);
	if (stream)
		stream << contents << '\n';
	stream.close();
	const bool written = static_cast<bool>(stream);
	if (written)
		fs::rename(temp, path, ec);
	const bool committed = written && !ec;
	if (!committed)
		configError(path, "saving failed; the previous file was not replaced");
	std::error_code cleanup;
	fs::remove(temp, cleanup);
	fs::remove(scratch, cleanup);
	return committed;
}
}

bool Core::cr_LoadData(std::filesystem::path path) {
	std::ifstream file(path, std::ios::binary);
	if (!file) {
		configError(path, "cannot open for reading");
		return false;
	}
	const auto config = json::parse(file, nullptr, false);
	if (!config.is_object() || file.bad()) {
		configError(path, "expected a valid JSON object");
		return false;
	}
	const bool windowOk = loadWindowSettings(config, *cr_gfxSettings);
	const bool soundOk = loadSoundVolumes(config, *cr_VolumeCollector);
	if (!windowOk)
		configError(path, "invalid cr_window; kept previous values");
	if (!soundOk)
		configError(path, "invalid cr_sound_volumes; kept previous values");
	if (!windowOk || !soundOk)
		return false;
	jsonBuffer = config;
	return true;
}

bool Core::cr_SaveData(std::filesystem::path path) {
	if (path.empty())
		return false;
	try {
		auto config = jsonBuffer.is_object() ? jsonBuffer : json::object();
		saveWindowSettings(config, *cr_gfxSettings);
		saveSoundVolumes(config, *cr_VolumeCollector);
		if (!writeConfig(path, config))
			return false;
		jsonBuffer = std::move(config);
		return true;
	} catch (const std::exception& e) {
		configError(path, e.what());
		return false;
	}
}
