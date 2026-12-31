#ifndef MAINMENU
#define MAINMENU

#include "State.hpp"


#include "../core/cmakever.h"

#include "../Content/GalaxyModel/SpaceWorld.h"

#include "../localisation/helperText.hpp"

#include "../GUI/GUI_Component.hpp"
#include "../GUI/components/button.hpp"
#include "../GUI/tools/textbox.hpp"

// The MainMenu class represents the game's main menu
class MainMenu: public State {
private:
	std::unique_ptr<SpaceWorld> sBackgroundModel;
	sf::Angle sBGRotationAngle;

	// Initialization methods
	void initButtons(); // Initialize buttons
	void initBackground(); // Initialize background
	void initGUI(); // Initialize GUI
	void initSounds(); // Initialize sounds

	void initDebugElements();

	// Elements for start

public:
	MainMenu(StateData* sDate); // Constructor
	virtual ~MainMenu(); // Destructor

	void updateDebugTextState(const float& delta_time) override;

	void resetGUI() override; // Reset GUI

	// Update methods
	void update(const float& delta_time); // Update state
	void updateInput(const float& delta_time); // Update input
	void updateSounds(const float& delta_time); // Update sounds
	void updateButtons();   // Update buttons
	void updateGUI(const float& delta_time); // Update GUI
	void handleEvent(const sf::Event& event);

	void prepareShader() override;
	void updateShader() override;

	void render(sf::RenderWindow& target); // Render

	//virtual size_t getMemoryUsage() const { return sizeof(*this); }
};
#endif /* MAINMENU */
