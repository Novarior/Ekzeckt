#ifndef CORE_APPFN_CONST_H
#define CORE_APPFN_CONST_H

#define ENABLE 1
#define DISABLE 0

#define __MDEBUG__ ENABLE
namespace appfn {
namespace path {
namespace sfile {
const char app_name[] = "Ekzeckt";
const char f_logger[] = "logs.log";
const char f_backup[] = "backup_logs.log";
const char config_entitydata[] = "entitysdata.json";
const char config_inventory[] = "inventorydata.json";
const char config_playerdata[] = "playerdata.json";
const char config_window[] = "window.json";
const char config_noicedata[] = "noicedata.json";
const char config_gfxsettings[] = "gfxsettings.json";
};

namespace fonts { // fonts
const char data_debugfont_path[] = "fonts/Muli-Regular.ttf";
const char data_debugfont_path_02[] = "fonts/JetBrainsMono/JetBrainsMono-Regular.ttf";
const char data_gameproces_font_path[] = "fonts/Blackwood Castle.ttf";
const char data_gameproces_font_path_2[] = "fonts/Alamak.ttf";
const char data_gameproces_font_path_3[] = "fonts/712_serif.ttf";
const char data_gameproces_font_path_4[] = "fonts/Tektur-v1.005/static/Tektur-Regular.ttf";
};

namespace localisation { // localisation
const char localisation_UA[] = "localisation/UKR.json";
const char localisation_EN[] = "localisation/ENG.json";
};

namespace sprites { // sprites
const char texture_NULL[] = "textures/gui/nulltexture.png";
const char texture_SLIME[] = "sprites/Slime_01.png";
const char texture_PLAYER[] = "sprites/Slime_01.png";
};

namespace gui { // GUI textures
const char texture_CellInventory_path[] = "textures/textures/CellOutLine.png";
const char texture_background_mainmenu_lay_1[] = "textures/gui/Lay_1.png";
const char texture_background_mainmenu_lay_2[] = "textures/gui/Lay_2.png";
const char texture_background_mainmenu_lay_3[] = "textures/gui/Lay_3.png";
};

namespace textures { // textures
const char texture_DEEP_OCEAN[] = "textures/tiles/deep_ocean.png";
const char texture_OCEAN[] = "textures/tiles/ocean.png";
const char texture_SAND[] = "textures/tiles/sand.png";
const char texture_GRASS[] = "textures/tiles/grass.png";
const char texture_DIRT[] = "textures/tiles/dirt.png";
const char texture_STONE[] = "textures/tiles/stone.png";
const char texture_SNOW[] = "textures/tiles/snow.png";
const char texture_NULL[] = "textures/NULL_TEXTURE.png";
const char folder_Trees[] = "textures/Trees/";
};

namespace shaders { // textures
const char shader_sun_surface_01[] = "shaders/sSunSurface_01.frag";
const char shader_sun_surface_02[] = "shaders/sSunSurface_02.frag";
const char shader_blackhole[] = "shaders/sBlackHole.frag";
};

namespace sounds { // sounds
const char music_menu[] = "sounds/music/music_01.wav";
const char selbtn_menu[] = "sounds/sfx/selbtn_01.wav";
const char press_newg[] = "sounds/sfx/press_ng_01.wav";
const char press_btn[] = "sounds/sfx/press_btn_01.wav";
};

namespace scripts {
const char lua_test[] = "scripts/test.lua";
};
};
}; // namespace myConst

#endif // CORE_APPFN_CONST_H