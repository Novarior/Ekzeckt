#ifndef AUDIO_MANAGER_HPP
#define AUDIO_MANAGER_HPP

#include "../tools/appfn_logger.hpp"
#include <map>

namespace gfx {
enum class SoundCategory {
	vol_MASTER,
	vol_SFX,
	vol_MUSIC,
	vol_AMBIENT,
	vol_ENTITY,
	vol_UI,
	vol_DIALOGUE,
	vol_FOLEY,
	vol_WEAPON,
	vol_ENVIRONMENT,
	vol_COUNT
};

class VolumeCollector {
private:
	// Рівні гучності
	std::map<SoundCategory, float> categoryVolumes = {
		{SoundCategory::vol_MASTER, 50.f},
		{SoundCategory::vol_SFX, 50.f},
		{SoundCategory::vol_MUSIC, 50.f},
		{SoundCategory::vol_AMBIENT, 50.f},
		{SoundCategory::vol_ENTITY, 50.f},
		{SoundCategory::vol_UI, 50.f},
		{SoundCategory::vol_DIALOGUE, 50.f},
		{SoundCategory::vol_FOLEY, 50.f},
		{SoundCategory::vol_WEAPON, 50.f},
		{SoundCategory::vol_ENVIRONMENT, 50.f}};

public:
	VolumeCollector() {
		// write log message what im here doing something
		appfn::Logger::logStatic("Start initilization VolumeCollector", "VolumeCollector::VolumeCollector()");
	}
	// set value Volume by category
	void setCategoryVolume(SoundCategory category, float volume) {
		categoryVolumes[category] = volume;
	}

	// get value Volume by category
	float getCategoryVolume(SoundCategory category) const {
		auto it = categoryVolumes.find(category);
		return it != categoryVolumes.end() ? it->second : 100.f;
	}

	// Scale for playback only; the slider and JSON use the raw preference.
	float getPlaybackVolume(SoundCategory category) const {
		const float raw = getCategoryVolume(category);
		return category == SoundCategory::vol_MASTER ? raw
			: raw * getCategoryVolume(SoundCategory::vol_MASTER) / 100.f;
	}

	// get all categories for next save to file
	const std::map<SoundCategory, float> getCategoryVolumes() const { return categoryVolumes; }

	// set all categories from other map
	void setCategoryVolumes(const std::map<SoundCategory, float>& category) { categoryVolumes = category; }

	// get size of map categoryVolumes
	const unsigned int getCategoriesSize() const { return static_cast<unsigned int>(SoundCategory::vol_COUNT); }
};
}; // namespace gfx

#endif // !AUDIO_MANAGER_HPP