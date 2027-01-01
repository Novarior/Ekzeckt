#ifndef CPP_STATE_NOICEVIEW_HPP
#define CPP_STATE_NOICEVIEW_HPP

#include "State.hpp"

#include "editModes/NoiceViewer.hpp"

#include "../core/math/models fractal/LSystem.hpp"
#include "../core/dataCollector/_man_Shader.hpp"

#include "../Content/Map/TileMap.hpp"
#include "../Content/GalaxyModel/SolarMapView.hpp"
#include "../Content/GalaxyModel/SpiralModel.hpp"
#include "../Content/GalaxyModel/SpaceWorld.h"

#include "../GUI/GUI_Component.hpp"
#include "../GUI/components/button.hpp"
#include "../GUI/components/selector.hpp"
#include "../GUI/components/staticSelector.hpp"
#include "../GUI/components/slider.hpp"
#include "../GUI/components/checkbox.hpp"
#include "../GUI/tools/textbox.hpp"


enum cViewGen {
	vNoice = 0,
	vLSystem,
	vSpaceWorld,
	vAll,
	vCount
};
// The EditorState class represents the state of the game editor
class EditorState: public State {
private:
	// GUI elements (buttons, selectors, etc)
	bool showTabmenu;    // Flag to show or hide the tab menu
	int current_View_Generator; // Current view generator
	sf::RectangleShape tabShape;   // Shape of the tab
	// Map of static selectors

	std::array<std::string, 4> strCurrentViewGen;
	// Variables
	NoiceViewer* m_NoiceViewer;  // Noise viewer
	NoiceData* m_noiceData; // Noise data
	std::unique_ptr<TileMap> m_tileMap; // tile map
	// trees
	LSystem* myLS; // L-system for generating trees

	std::unique_ptr<SpaceWorld> spaseWorld_uptr;
	std::shared_ptr<StarData> starDataBuffer;

	sf::VertexArray toStar;
	SolarMapView solarviewer;

	std::vector<std::map<std::string, gui::SliderFloat*>> staticSelector;
	std::vector<std::map<std::string, gui::SliderUInt*>> staticSelectorUInt;
	gui::Selector* selector; // Current selector


	// Initialization functions
	void initGUI();			// init all GUI layout
	void initButtons();		// Initialize buttons
	void initSelectors();	// Initialize selectors
	void initTabMenu();		// Initialize tab menu
	void initTabMenuCheckbox();		// Initialize tab menu
	void initDebugVertex();

	void initNoice();		// Initialize noise
	void initMathMoodels();
	void initSpiralMathModel();
	void initSolarViewer();
	void initSolarViewerButtons();
	void initLSystemMathModel();

	void initDebugText();	// Initialize debug text

	// Update functions
	void saveTreeAsImage(sf::RenderWindow& window);  // Save tree as image
	sf::IntRect findNonTransparentRect(const sf::Image& image); // Find non-transparent rectangle in an image
	virtual size_t getMemoryUsage() const { return sizeof(*this); }

	std::shared_ptr<StarData> getModelInfo();
	void updateModelInfo(std::stringstream& ss);

public:
	EditorState(StateData* statedata); // Constructor
	virtual ~EditorState();  // Destructor

	void updateDebugTextState(const float& delta_time) override;

	void resetGUI() override;

	void update(const float& delta_time);			// Update state
	void updateInput(const float& delta_time);		// Update input
	void updateButtons(const float& delta_time);	// Update buttons
	void updateSounds(const float& delta_time);		// Update sounds
	void updateDebugVertex();
	void handleEvent(const sf::Event& event);

	void prepareShader() override;
	void updateShader() override;

	// Render functions
	void renderTabMenu(sf::RenderTarget& target);	// Render tab menu
	void render(sf::RenderWindow& target);			// Render state
};
#endif