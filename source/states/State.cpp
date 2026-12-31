#include "State.hpp"

/**
 * @brief Construct a new State:: State object
 *
 * @param state_data
 */
State::State(StateData* state_data)
	: IstateData(state_data),
	Itext(*FontManager::getFont(FontID::FONT_DEBUG_2), "",
		  IstateData->sd_characterSize_debug),
	IRenderSprite(TextureManager::getTexture(TextureID::TEXTURE_NULL)), IStateName("Base"),
	IdebugDetaiLevel(debugDetailLogLevel::DEFAULT) {
	// write log message what im here doing something
	appfn::Logger::logStatic("Start initilization state", "State::State()");

	// init variabless from state_data to curent state

	Iwindow = state_data->sd_Window;
	Istates = state_data->sd_States;
	IKeySupports = state_data->sd_KeySupports;
	// IKeyboard = state_data->sd_keyboard_prt;
	Iquit = false;
	Ipaused = false;
	Ikeytime = 0.f;
	IdebudTimer = 0.f;
	IkeytimeMax = 0.3f;
	IgridSize = state_data->sd_gridSize;
	// get access to volume manager from global state data like a shared pointer

	IstringStream.str("");
	Idebud = __MDEBUG__;
	auto& font = *FontManager::getFont(FontID::FONT_DEBUG_2);

	Itext.setFont(font);

	appfn::Logger::logStatic("End initilization state", "State::State()");
	initBuffer();
	initRenderDefines();
	resetView();

}

State::~State() { appfn::Logger::logStatic("destroy state", "State::~State()"); }

// Accessors
const bool State::getKeytime() {
	if (Ikeytime >= IkeytimeMax) {
		Ikeytime = 0.f;
		return true;
	}
	return false;
}

void State::updateKeytime(const float& delta_time) {
	if (Ikeytime < IkeytimeMax) Ikeytime += delta_time;
}

bool State::shouldRefreshDebutInfo(const float delta_time) {
	IdebudTimer += delta_time;
	if (IdebudTimer >= 0.25f) {
		IdebudTimer = 0.f;
		return true;
	}
	return false;
}
void State::updateDebugTextBase(const float& delta_time) {
	float deltaF = 1 / delta_time;
	IstringStream
		<< "\nver:\t" << CMAKE_PROJECT_VERSION
		<< "\nCurrent memory usage:\t" << appfn::MemoryUsageMonitor::formatMemoryUsage(appfn::MemoryUsageMonitor::getCurrentMemoryUsage())
		<< "\nCurrent State:\t" << IStateName
		<< "\nFPS Clock:\t" << appfn::FPS::getFPS();
	if (IdebugDetaiLevel == debugDetailLogLevel::MINIMAL ||
		IdebugDetaiLevel == debugDetailLogLevel::DEFAULT)
		return;
	IstringStream
		<< "\nDelta Time:\t" << delta_time
		<< "\nTime total:\t" << *IstateData->sd_elaspedTime
		<< "\nFPS delta:\t" << deltaF
		<< "\nFPS limit:\t" << IstateData->sd_gfxSettings.lock()->frameRateLimit
		<< "\nSD_WIN_Size:\t" << IstateData->sd_Window.lock()->getSize().x << " x " << IstateData->sd_Window.lock()->getSize().y
#if defined __MDEBUG__ >= 1
		<< "\nSD_WIN_View_Size:\t" << IstateData->sd_Window.lock()->getView().getSize().x << " x " << IstateData->sd_Window.lock()->getView().getSize().y
		<< "\nSD_WIN_Center:\t" << IstateData->sd_Window.lock()->getView().getCenter().x << " x " << IstateData->sd_Window.lock()->getView().getCenter().y
		<< "\nWIN_Size:\t" << Iwindow.lock()->getSize().x << " x " << Iwindow.lock()->getSize().y
		<< "\nWIN_View_Size:\t" << Iwindow.lock()->getView().getSize().x << " x " << Iwindow.lock()->getView().getSize().y
		<< "\nWIN_Center:\t" << Iwindow.lock()->getView().getCenter().x << " x " << Iwindow.lock()->getView().getCenter().y
		<< "\nrViev_Size:\t" << IView.getSize().x << " x " << IView.getSize().y
		<< "\nrSprite_Size:\t" << IRenderSprite.getTextureRect().size.x << " x " << IRenderSprite.getTextureRect().size.y
		<< "\nrSprite_Texture_Size:\t" << IRenderSprite.getTexture().getSize().x << " x " << IRenderSprite.getTexture().getSize().y
#endif // __MDEBUG__
		<< "\n"
		<< "\nAntialiasing:\t" << IstateData->sd_Window.lock()->getSettings().antiAliasingLevel
		<< "\nvSync:\t" << IstateData->sd_gfxSettings.lock()->verticalSync
		<< "\nMouse Pos Window:\t" << ImousePosWindow.x << " x " << ImousePosWindow.y
		<< "\nMouse Pos Screen:\t" << ImousePosScreen.x << " x " << ImousePosScreen.y
		<< "\nMouse Pos View:\t" << ImousePosView.x << " x " << ImousePosView.y
		<< "\nMouse Pos Grid:\t" << ImousePosGrid.x << " x " << ImousePosWindow.y;
}

void State::updateDebugText() {
	Itext.setString(IstringStream.str());
	IstringStream.str("");
}

void State::initRenderDefines() {
	auto ws = Iwindow.lock()->getSize();
	if (!IRenderTexture.resize({ws}))
		appfn::Logger::logStatic("renderTexture cannot be resize", "MainMenu::initRenderDefines()", logType::LERROR);

	IRenderTexture.setSmooth(true);
	IRenderSprite.setTextureRect(sf::IntRect({0, 0}, {static_cast<int>(IRenderTexture.getSize().x), static_cast<int>(IRenderTexture.getSize().y)}));
	IRenderSprite.setTexture(IRenderTexture.getTexture());

	IView.setSize(sf::Vector2f(static_cast<float>(ws.x), static_cast<float>(ws.y)));
	IView.setCenter(sf::Vector2f(static_cast<float>(ws.x) / 2, static_cast<float>(ws.y) / 2));

	Iwindow.lock()->setView(IView);
}

void State::syncRenderDefines() {
	initRenderDefines();
}

void State::resetView() {
	auto ws = Iwindow.lock()->getSize();
	IView.setSize(sf::Vector2f(static_cast<float>(ws.x), static_cast<float>(ws.y)));
	IView.setCenter(sf::Vector2f(static_cast<float>(ws.x) / 2, static_cast<float>(ws.y) / 2));
	IView.setRotation(sf::degrees(0.0f));
	Iwindow.lock()->setView(IView);
}

void State::moveView() {
	auto windowSize = sf::Vector2f(
		static_cast<float>(IstateData->sd_Window.lock()->getSize().x),
		static_cast<float>(IstateData->sd_Window.lock()->getSize().y)
	);
	auto viewSize = IView.getSize();

	// Calculate zoom scale factor
	float scaleX = viewSize.x / windowSize.x;
	float scaleY = viewSize.y / windowSize.y;
	auto zoomScale = sf::Vector2f(scaleX, scaleY);

	// Mouse movement in window coordinates scaled to view coordinates
	auto mouseDelta = sf::Vector2f(
		static_cast<float>(ImouseOldPosWindow.x - ImousePosWindow.x),
		static_cast<float>(ImouseOldPosWindow.y - ImousePosWindow.y)
	);

	// Apply zoom scale to get actual view offset
	sf::Vector2f offset = sf::Vector2f((mouseDelta.x * zoomScale.x), (mouseDelta.y * zoomScale.y));

	IView.move(offset);
}

void State::zoomView() {
	auto viewsize = IView.getSize();
	auto offset = float(ImouseOldPosWindow.x - ImousePosWindow.x);

	// Logarithmic zoom factor
	// log(1 + |offset|) gives smoother, non-linear scaling
	float zoomFactor = 1.f + std::log(1.f + std::abs(offset) * 0.005f);

	// Apply direction (zoom in/out)
	if (offset < 0) zoomFactor = 1.f / zoomFactor;

	float newWidth = viewsize.x / zoomFactor;
	float newHeight = viewsize.y / zoomFactor;

	newWidth = std::min(600'000.f, std::max(newWidth, 320.f));
	newHeight = std::min(600'000.f, std::max(newHeight, 180.f));

	float originalAspect = viewsize.x / viewsize.y;
	float newAspect = newWidth / newHeight;

	if (newAspect > originalAspect)
		newWidth = newHeight * originalAspect;
	else if (newAspect < originalAspect)
		newHeight = newWidth / originalAspect;

	IView.setSize({newWidth, newHeight});
}

// create shared maps with sounds and categoty, buffers and categoty
void State::initBuffer() {
	IsoundsMap = std::map<std::string, sf::Sound>();
	IsoundBufferMap = std::unordered_map<gfx::SoundCategory, std::map<std::string, sf::SoundBuffer>>();
}

// load sound to buffer
bool State::loadSoundtoBuffer(gfx::SoundCategory _soundcategory, std::filesystem::path _namepath, std::string _typename) {
	sf::SoundBuffer buffer;
	auto& bf = appfn::PathTool::getPathResourcesDir() += _namepath;
	if (!buffer.loadFromFile(bf)) {
		appfn::Logger::logStatic("Failed to load sound buffer", "State::loadSoundtoBuffer()", logType::LERROR);
		return false;
	}

	IsoundBufferMap[_soundcategory][_typename] = buffer;
	return true;
}

void State::reCaclulateCharacterSize() {
	auto ws = Iwindow.lock()->getSize();
	IstateData->sd_characterSize_debug = mmath::calcCharSize(ws.x, ws.y, 200U);
	IstateData->sd_characterSize_game_big = mmath::calcCharSize(ws.x, ws.y, 100U);
	IstateData->sd_characterSize_game_medium = mmath::calcCharSize(ws.x, ws.y, 120U);
	IstateData->sd_characterSize_game_small = mmath::calcCharSize(ws.x, ws.y, 150U);
}

void State::updateMousePositions(sf::View* view) {
	ImouseOldPosView = ImousePosView;
	ImouseOldPosWindow = ImousePosWindow;

	ImousePosScreen = sf::Mouse::getPosition();
	ImousePosWindow = sf::Mouse::getPosition(*Iwindow.lock());

	if (view)
		ImousePosView = Iwindow.lock()->mapPixelToCoords(ImousePosWindow, *view);
	else
		ImousePosView = Iwindow.lock()->mapPixelToCoords(ImousePosWindow);

	ImousePosGrid = sf::Vector2i(static_cast<int>(ImousePosView.x / IgridSize), static_cast<int>(ImousePosView.y / IgridSize));

	//Iwindow.lock()->setView(Iwindow.lock()->getDefaultView());
}

void State::setVolume(gfx::SoundCategory _category, const float _newVal) // Set volume for all categories
{
	IstateData->sd_VolumeCollector.lock()->setCategoryVolume(_category, _newVal);
	for (auto& it : IsoundsMap)
		it.second.setVolume(IstateData->sd_VolumeCollector.lock()->getPlaybackVolume(_category));
}