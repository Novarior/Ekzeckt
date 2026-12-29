#include "MainMenu.hpp"

#include "EditorState.hpp"
#include "Process.hpp"
#include "settings.hpp"

void MainMenu::initBackground() {
	auto ws = Iwindow.lock()->getSize();
	sf::Texture tx;
	for (int i = 0; i < 3; i++)
		background_textures.push_back(sf::Texture());

	tx = TextureManager::getTexture("texture_background_lay_3");
	background_textures[0] = tx;
	tx = TextureManager::getTexture("texture_background_lay_2");
	background_textures[1] = tx;
	tx = TextureManager::getTexture("texture_background_lay_1");
	background_textures[2] = tx;

	// init background shapes
	for (size_t i = 0; i < 3; i++) {
		background_textures[i].setSmooth(true);
		backgrond_shapes.push_back(sf::RectangleShape());

		backgrond_shapes[i].setSize(sf::Vector2f(background_textures[i].getSize()));
		backgrond_shapes[i].setTexture(&background_textures[i], true);

		backgrond_shapes[i].setOrigin(
			sf::Vector2f(backgrond_shapes[i].getSize().x / 2, backgrond_shapes[i].getSize().y / 2));

		backgrond_shapes[i].setPosition(sf::Vector2f(
			static_cast<float>(ws.x) / 2 - (backgrond_shapes[i].getSize().x / 2) + backgrond_shapes[i].getOrigin().x,
			static_cast<float>(ws.y) / 2 - (backgrond_shapes[i].getSize().y / 2) + backgrond_shapes[i].getOrigin().y));
	}
	backgrond_shapes[0].scale(sf::Vector2f(2.f, 2.f));
}

void MainMenu::initButtons() {
	struct ButtonLINFO {
		std::string key;
		std::string text;

		ButtonLINFO(const char* k, std::string t): key(k), text(t) {}
	};

	auto ws = Iwindow.lock()->getSize();
	float offsetX = mmath::p2pX(5.f, static_cast<float>(ws.x));
	float offsetY = mmath::p2pX(5.f, static_cast<float>(ws.y));

	sf::Vector2f sizebutton{mmath::p2pX(15.f, (float)(ws.x)),mmath::p2pX(7.f, (float)(ws.y))};

	// Масив координат усіх кнопок
	std::vector<sf::Vector2f> buttonOffsets = {
		{offsetX * 15.5f, offsetY * 2}, // noice
		{offsetX * 15.5f, offsetY * 10}, // continue
		{offsetX * 15.5f, offsetY * 12}, // start
		{offsetX * 15.5f, offsetY * 14}, // settings
		{offsetX * 15.5f, offsetY * 18} // exit
	};

	// Дані про кнопки
	std::vector<ButtonLINFO> buttonData = {
		{"NOICE_BTN", helperText::Button::BUTTON_NOICE_EDITOR},
		{"CONT_BTN", helperText::Button::BUTTON_CONTINUE},
		{"START_BTN", helperText::Button::BUTTON_PLAY},
		{"SETTINGS_BTN", helperText::Button::BUTTON_OPTIONS},
		{"EXIT_BTN", helperText::Button::BUTTON_EXIT}};

	// У режимі налагодження додаємо кнопку для налагодження
#ifdef _DEBUG
	buttonData.push_back({"DRS_BTN", helperText::Button::BUTTON_DEBUG_ROOM_STATE});

	// Додаємо позицію кнопки налагодження
	buttonOffsets.push_back({offsetX, offsetY});
#endif
	//Створюємо кнопки в циклі за даними з масиву
	IGUILayout.resize(1);
	for (size_t i = 0; i < buttonData.size(); ++i) {
		const auto& button = buttonData[i];
		IGUILayout[0].emplace(button.key, new gui::Button(buttonOffsets[i], sizebutton, button.text));
	}
}

void MainMenu::initGUI() {
	Itext.setCharacterSize(IstateData->sd_characterSize_debug);
	IView.move(-IView.getCenter());
	initBackground();
	initButtons();
	initBackgroundSpiral();

}

void MainMenu::resetGUI() {
	// delete buttons
	if (!IGUILayout.empty())
		for (auto& lay : IGUILayout)
			for (auto& it : lay)
				delete it.second;
	IGUILayout.clear();

	backgrond_shapes.clear();
	sModel.reset();

	reCaclulateCharacterSize();

	initGUI();
	IstateData->sd_reserGUI = false;
}

void MainMenu::initBackgroundSpiral() {
	sModel = std::make_unique<SpiralModel>(sData);
}

void MainMenu::initSounds() {
	try {
		for (const auto& [category, soundKey, mapKey] :
			 {std::tuple{gfx::SoundCategory::vol_MUSIC, appfn::path::sounds::music_menu, "MAIN_MENU"},
			 {gfx::SoundCategory::vol_UI, appfn::path::sounds::selbtn_menu, "SELECT_MENU"},
			 {gfx::SoundCategory::vol_UI, appfn::path::sounds::press_newg, "PRESS_NEW_GAME"},
			 {gfx::SoundCategory::vol_UI, appfn::path::sounds::press_btn, "PRESS_BUTTON"}})
			if (!loadSoundtoBuffer(category, soundKey, mapKey)) {
				char tmp[256];
				sprintf(tmp, "%s", soundKey);
				throw std::exception(tmp);
			}
	} catch (std::exception& e) {
		appfn::Logger::logStatic("can't load: " + std::string(e.what()), "MainMenu::initSounds()", logType::LERROR);
	}

	// Upload sounds from buffer
	for (const auto& [mapKey, category] :
		 {std::pair{"MAIN_MENU", gfx::SoundCategory::vol_MUSIC},
		 {"SELECT_MENU", gfx::SoundCategory::vol_UI},
		 {"PRESS_NEW_GAME", gfx::SoundCategory::vol_UI},
		 {"PRESS_BUTTON", gfx::SoundCategory::vol_UI}}) {
		IsoundsMap.emplace(mapKey, IsoundBufferMap[category][mapKey]);
	}

	// set volume in sound map
	updateSounds(0.f);
}

MainMenu::MainMenu(StateData* statedata)
	: State(statedata) {
	IStateName = "MainMenu";
	// logger
	appfn::Logger::logStatic("MainMenu constructor", "MainMenu");
	initRenderDefines();
	initGUI();

	initButtons();
	initSounds();
	prepareShader();
}

MainMenu::~MainMenu() {
	appfn::Logger::logStatic("MainMenu destructor", "MainMenu");

	// delete buttons
	for (auto& lay : IGUILayout)
		for (auto& it : lay)
			delete it.second;
	IGUILayout.clear();

	backgrond_shapes.clear();
	IsoundsMap.clear();
	IsoundBufferMap.clear();
}

void MainMenu::updateDebugTextState(const float& delta_time) {
	IstringStream
		<< "\nVolume: "
		<< "\n\tMASTER: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_MASTER))
		<< "\n\tSFX: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_SFX))
		<< "\n\tMUSIC: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_MUSIC))
		<< "\n\tAMBIENT: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_AMBIENT))
		<< "\n\tENTITY: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_ENTITY))
		<< "\n\tUI: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_UI))
		<< "\n\tDIALOGUE: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_DIALOGUE))
		<< "\n\tFOLEY: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_FOLEY))
		<< "\n\tWEAPON: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_WEAPON))
		<< "\n\tENVIRONMENT: " + std::to_string(IstateData->sd_VolumeCollector.lock()->getCategoryVolume(gfx::SoundCategory::vol_ENVIRONMENT));
}

void MainMenu::update(const float& delta_time) {
	if (IstateData->sd_reserGUI) resetGUI();

	updateKeytime(delta_time);
	updateGUI(delta_time);
	updateMousePositions();
	updateInput(delta_time);
	updateButtons();
	updateSounds(delta_time);

	if (Idebud && shouldRefreshDebutInfo(delta_time) && IdebugDetaiLevel != debugDetailLogLevel::NONE) {
		updateDebugTextBase(delta_time);

		if (IdebugDetaiLevel >= debugDetailLogLevel::DEFAULT)
			updateDebugTextState(delta_time);
		updateDebugText();
	}

	//implimit with other way
	//sModel.get()->rotate(sf::degrees(-delta_time / 2.f));
}

void MainMenu::updateInput(const float& delta_time) {
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Slash) && sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) && getKeytime()) {
		if (IdebugDetaiLevel < static_cast<int>(debugDetailLogLevel::Count))
			IdebugDetaiLevel++;
		else
			IdebugDetaiLevel = 0;
		std::cout << "debugDetailLevel: " << IdebugDetaiLevel << std::endl;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Slash) && getKeytime())
		Idebud = !Idebud;
}

void MainMenu::updateButtons() {
	if (!IGUILayout.empty()) {
		sf::Vector2f pos = {float(ImousePosWindow.x), float(ImousePosWindow.y)};
		auto& it = IGUILayout[0];
		for (auto& q : it)
			q.second->update(0.0f, pos);
	}

	//	if (it.second->isPressed())
	//		if (IsoundsMap.find("PRESS_BUTTON")->second.getStatus() != sf::Sound::Status::Playing) IsoundsMap.at("PRESS_BUTTON").play(); // play sound once
	//	if (it.second->isHover())
	//		if (IsoundsMap.find("SELECT_MENU")->second.getStatus() != sf::Sound::Status::Playing) IsoundsMap.at("SELECT_MENU").play(); // play sound once
	//}

	if (IGUILayout[0]["EXIT_BTN"]->isPressed() && getKeytime())
		endState();

	if (IGUILayout[0]["START_BTN"]->isPressed() && getKeytime())
		Istates->push(new Process(IstateData, false));

	// if (buttons["CONT_BTN"]->isPressed() && getKeytime()) {
	// Istates->push(new Process(IstateData, true));
	// resetView();
	// }
	if (IGUILayout[0]["SETTINGS_BTN"]->isPressed() && getKeytime())
		Istates->push(new SettingsState(IstateData));

	if (IGUILayout[0]["NOICE_BTN"]->isPressed() && getKeytime())
		Istates->push(new EditorState(IstateData));
}

void MainMenu::updateGUI(const float& delta_time) {
	// update debug text


	// update GUI
	// backgrond_shapes[0].rotate(sf::degrees(delta_time));
	// backgrond_shapes[1].rotate(sf::degrees(-delta_time));
}

void MainMenu::prepareShader() {
	auto& sh_blhole = ShaderManager::getshader(ShaderID::SHADER_SUN_SURFACE_2);
	float cr_rad = sData->CoreRadius;
	sf::Glsl::Vec2 resolution = sf::Vector2f(IRenderTexture.getSize());
	sf::Glsl::Vec2 shapeSize = sf::Vector2f(cr_rad * 2.f, cr_rad * 2.f);
	sf::Glsl::Vec2 shapePos(-cr_rad, -cr_rad);
	float& time = *IstateData->sd_elaspedTime;

	// Pass object center and radius to shader
	sf::Glsl::Vec3 shapeColor({0.03f,0.04f,0.05f});
	sh_blhole.setUniform("iResolution", resolution);
	sh_blhole.setUniform("iShaderColor", shapeColor);
	sh_blhole.setUniform("iObjectPos", shapePos);
	sh_blhole.setUniform("iObjectRadius", cr_rad);
	sh_blhole.setUniform("iViewSize", IView.getSize());
	sh_blhole.setUniform("iViewCenter", IView.getCenter());
	sh_blhole.setUniform("iTime", time);
}

void MainMenu::updateShader() {
	//auto& sh_blhole = ShaderManager::getshader(ShaderID::SHADER_SUN_SURFACE_2);
	//float& time = *IstateData->sd_elaspedTime;
	//sf::Glsl::Vec3 shapeColor({0.03f,0.04f,0.05f});

	//sh_blhole.setUniform("iTime", time);
	//sh_blhole.setUniform("iShaderColor", shapeColor);

	auto& sh_blhole = ShaderManager::getshader(ShaderID::SHADER_SUN_SURFACE_2);
	float cr_rad = sData->CoreRadius;
	sf::Glsl::Vec2 resolution = sf::Vector2f(IRenderTexture.getSize());
	sf::Glsl::Vec2 shapeSize = sf::Vector2f(cr_rad * 2.f, cr_rad * 2.f);
	sf::Glsl::Vec2 shapePos(-cr_rad, -cr_rad);
	float& time = *IstateData->sd_elaspedTime;

	// Pass object center and radius to shader
	sf::Glsl::Vec3 shapeColor({0.03f,0.04f,0.05f});
	sh_blhole.setUniform("iResolution", resolution);
	sh_blhole.setUniform("iShaderColor", shapeColor);
	sh_blhole.setUniform("iObjectPos", shapePos);
	sh_blhole.setUniform("iObjectRadius", cr_rad);
	sh_blhole.setUniform("iViewSize", IView.getSize());
	sh_blhole.setUniform("iViewCenter", IView.getCenter());
	sh_blhole.setUniform("iTime", time);
}

void MainMenu::updateSounds(const float& delta_time) {
	// update for music menu
	for (const auto& [key, category] :
		 {std::pair{"MAIN_MENU", gfx::SoundCategory::vol_MUSIC},
		 {"SELECT_MENU", gfx::SoundCategory::vol_UI},
		 {"PRESS_NEW_GAME", gfx::SoundCategory::vol_UI},
		 {"PRESS_BUTTON", gfx::SoundCategory::vol_UI}}) {
		auto it = IsoundsMap.find(key);
		if (it != IsoundsMap.end())
			it->second.setVolume(IstateData->sd_VolumeCollector.lock()->getPlaybackVolume(category));
	}

	// check for playing music "main menu"
	if (IsoundsMap.find("MAIN_MENU")->second.getStatus() != sf::Sound::Status::Playing)
		IsoundsMap.find("MAIN_MENU")->second.play();

	// check for playing sound "select menu" when cursor on button

	// stop if lost focus on window
	if (!Iwindow.lock()->hasFocus())
		for (auto& it : IsoundsMap)
			it.second.pause();
}

void MainMenu::render(sf::RenderWindow& target) {
	IRenderTexture.clear();
	auto& sh_blhole = ShaderManager::getshader(ShaderID::SHADER_SUN_SURFACE_2);
	//for (auto& it : backgrond_shapes)
	//	IRenderTexture.draw(it);
	IRenderTexture.setView(IView);
	//IRenderTexture.draw(*sModel, &sh_blhole);
	IRenderTexture.setView(IRenderTexture.getDefaultView());


	if (!IGUILayout.empty())
		for (auto& lay : IGUILayout)
			for (auto& it : lay)
				IRenderTexture.draw(*it.second);

	//renderTexture.setView(target.getDefaultView());
	if (Idebud && IdebugDetaiLevel != debugDetailLogLevel::NONE) // debuging text render
		IRenderTexture.draw(Itext);

	IRenderTexture.display();
	target.draw(IRenderSprite);
}