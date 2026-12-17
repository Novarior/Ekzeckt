#ifndef CORE
#define CORE

#include "header.h"
#include "tools/appfn_consts.h"

#include "dataCollector/_keybind_enum.h"
#include "dataCollector/_man_Volume.hpp"
#include "dataCollector/_man_graphics.hpp"
#include "dataCollector/_man_Texture.hpp"
#include "dataCollector/_man_Shader.hpp"
#include "dataCollector/_man_Fonts.hpp"

#include "../localisation/helperText.hpp"

#include "../states/State.hpp"
#include "../states/MainMenu.hpp"

#include "tools/appfn_pathtool.hpp"
#include "tools/appfn_logger.hpp"
#include "tools/appfn_fpsClock.hpp"



// class LuaVM{
// public:
// lua_State* L;

// LuaVM() {
//  L = luaL_newstate();
//  luaL_openlibs(L);
// };
// ~LuaVM(){ if (L) { lua_close(L); }}

// operator lua_State*() const { return L; }

// lua_State* operator->() const { return L;}
// };
///
/// @brief The "Core" class is responsible for managing the main game loop, handling events, updating game state, and rendering. It also manages resources such as textures, sounds, and fonts, and handles the loading and saving of game data. The Core class serves as the central hub for the game's functionality, coordinating various subsystems and ensuring smooth gameplay.
///
class Core {
private:
	// window <3
	std::shared_ptr<sf::RenderWindow> cr_Window;

	// Clock and time
	float cr_deltaTime;
	float cr_elapsedTime;
	sf::Clock cr_deltaClock;

	// Data (keyboard, Graph)
	// std::shared_ptr<keyboardOSX> cr_Keyboard;
	std::shared_ptr<std::map<std::string, uint16_t>> cr_KeySuppors;

	// VolCollector, sound buffer and sound map
	std::shared_ptr<gfx::VolumeCollector> cr_VolumeCollector;
	std::shared_ptr<std::map<std::string, sf::Sound>> cr_SoundMap;
	std::shared_ptr<std::map<std::string, sf::Sound>> cr_SoundBufferMap;

	// graphics settings
	std::shared_ptr<gfx::myGFXStruct> cr_gfxSettings;

	// just const float (no, actually very important item)))
	const float cr_gridSize = 16.f;

	// states styff
	StateData cr_Statedata;
	std::stack<State*> cr_State;

	// json data buffer
	nlohmann::json jsonBuffer;

	std::filesystem::path cr_ConfigPath;
	// lua state
	// LuaVM luaVM;

	// initilization functions
	void coreInitDirectories();
	void coreInitVariabless();
	void coreInitLocations();
	void coreInitKeyboard();
	void coreInitTextures();
	void coreInitShaders();
	void coreInitWindow();
	void coreInitLua();
	void coreInitKeyBind();

	void coreInitStateData();
	void coreInitState();

protected:
	// core functions
	bool cr_LoadData(std::filesystem::path path);
	bool cr_SaveData(std::filesystem::path path);

public:
	Core();
	virtual ~Core();
	void run();

	void updateEventsWindow();
	void updateDeltaTime();
	void updateSound();
	void updateShader();
	void update();
	void render();
};

#endif /* CORE */
