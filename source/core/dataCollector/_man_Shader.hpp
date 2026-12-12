#ifndef _MAN_shader
#define _MAN_shader

#include "../header.h"
#include "../tools/appfn_logger.hpp"


enum class ShaderID {
	SHADER_NULL,
	SHADER_BLACKHOLE,
	SHADER_SUN_SURFACE,
	SHADER_SUN_SURFACE_2
};

struct ShaderIDMapping {
	static std::unordered_map<ShaderID, std::string> idToStringMap;

	static void initShaderIDMapping() {
		idToStringMap = {
			{ShaderID::SHADER_NULL, "shader_null"},
			{ShaderID::SHADER_BLACKHOLE, "shader_blackhole"},
			{ShaderID::SHADER_SUN_SURFACE, "shader_sun_surface_01"},
			{ShaderID::SHADER_SUN_SURFACE_2, "shader_sun_surface_02"}};
	}

	static std::string toString(ShaderID id) {
		auto it = idToStringMap.find(id);
		if (it != idToStringMap.end())
			return it->second;
		else
			return "shader_null";
	}
};

class ShaderManager {
private:
public:
	static inline void initialize() {
		ShaderIDMapping::initShaderIDMapping();
		initNULLshader();
	}

	static void initNULLshader() {
		sf::Shader shd;
		m_shader.emplace(ShaderIDMapping::toString(ShaderID::SHADER_NULL), std::move(shd));
	}

	// load shader with using "ShaderID"
	static inline bool loadshader(ShaderID ShaderID, const std::string& filePath, sf::Shader::Type _type = sf::Shader::Type::Fragment) {
		std::string shaderName = ShaderIDMapping::toString(ShaderID);
		if (shaderName == "shader_null") {
			appfn::Logger::logStatic("ThrowBack shader_NAME: " + filePath, "shaderManager::loadshader()", logType::LERROR);
			return false;
		}

		sf::Shader shader;
		if (shader.loadFromFile(appfn::PathTool::getPathResourcesDir().append(filePath), _type)) {
			// emplase loaded shader 
			m_shader.emplace(shaderName, std::move(shader));
			return true;
		} else {
			appfn::Logger::logStatic("failed to load: " + shaderName, "shaderManager::loadshader()", logType::LERROR);
			return false;
		}
	}

	// load shader with using "shaderName"
	static inline bool loadshader(const std::string& shaderName, const std::string& filePath, sf::Shader::Type _type = sf::Shader::Type::Fragment) {
		if (m_shader.find(shaderName) != m_shader.end()) {
			// if testure already exist, return true and log it
			appfn::Logger::logStatic("shader " + shaderName + " already loaded", "shaderManager::loadshader()", logType::LINFO);
			return true;
		}

		sf::Shader shader;
		if (shader.loadFromFile(appfn::PathTool::getPathResourcesDir().append(filePath), _type)) {
			// emplase loaded shader 
			m_shader.emplace(shaderName, std::move(shader));
			return true;
		} else {
			appfn::Logger::logStatic("failed to load: " + shaderName, "shaderManager::loadshader()", logType::LERROR);
			return false;
		}
	}

	static inline sf::Shader& getshader(ShaderID ShaderID) {
		std::string shaderName = ShaderIDMapping::toString(ShaderID);

		if (m_shader.find(shaderName) != m_shader.end()) {
			return m_shader[shaderName];
		} else { // shader with "shaderName" not exist, log this and return null
			appfn::Logger::logStatic("shader not found: " + shaderName + ", returning shader_NULL", "shaderManager::getshader()", logType::LWARNING);
			return m_shader["shader_null"];
		}
	}

	//	get null shader
	static inline sf::Shader& getshader() { return m_shader["shader_null"]; }

	// get shader with usage "shaderName" as ref, if not exist will be get null shader
	static inline sf::Shader& getshader(const std::string& shaderName) {
		if (m_shader.find(shaderName) != m_shader.end()) {
			return m_shader[shaderName];
		} else { // shader with "shaderName" not exist, log this and return null
			appfn::Logger::logStatic("shader not found: " + shaderName + ", returning shader_NULL", "shaderManager::getshader()", logType::LWARNING);
			return m_shader["shader_null"];
		}
	}
	// check if some shader with ID already exist
	static inline bool hasshader(ShaderID ShaderID) {
		return m_shader.find(ShaderIDMapping::toString(ShaderID)) != m_shader.end();
	}

	static inline bool hasshader(const std::string& shaderName) {
		return m_shader.find(shaderName) != m_shader.end();
	}

	~ShaderManager() { m_shader.clear(); }

	static std::unordered_map<std::string, sf::Shader> m_shader;
};
/*
	TODO: add example for usage
*/

#endif /* _MAN_shader */
