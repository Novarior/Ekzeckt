# Встановлення мінімальної версії CMake
cmake_minimum_required(VERSION 3.10.0)
project(Ekzeckt VERSION 0.0.12)

# Встановлення мінімальної версії стандарту C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Встановлення типу збірки
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/Debug)
else()
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/Bundle)
endif()

# Додавання всіх файлів проєкту
file(GLOB_RECURSE SOURCE_PROJECT_FILES source/*.cpp source/*.mm)

# Пошук бібліотеки SFML
find_package(SFML 3.0.2 REQUIRED COMPONENTS Graphics Audio Network System)
message("SFML was found = ${SFML_FOUND}")

# Пошук бібліотеки nlohmann_json
find_package(nlohmann_json 3.12.0 REQUIRED)
if(NOT nlohmann_json_FOUND)
    message(FATAL_ERROR "nlohmann_json was not found")
else()
    message(STATUS "nlohmann_json was found")
endif()

# Функція для копіювання фреймворків до пакета застосунку
function(copy_to_bundle target)
    get_filename_component(framework_name ${target} NAME)
    set(destination "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Ekzeckt.app/Contents/Frameworks/${framework_name}")
    add_custom_command(
        TARGET Ekzeckt POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${target} ${destination}
        COMMENT "Copying framework ${framework_name} to bundle"
    )
endfunction()

# Пошук файлів у папці ресурсів
file(GLOB_RECURSE MY_APP_RESOURCES source/res/*)
foreach(file IN LISTS MY_APP_RESOURCES)
    file(RELATIVE_PATH relative_path ${CMAKE_CURRENT_SOURCE_DIR}/source/res ${file})
    get_filename_component(dir ${relative_path} DIRECTORY)
    set_source_files_properties(${file} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources/${dir}")
endforeach()

# Налаштування значка застосунку
set(METADATA_DIR ${CMAKE_SOURCE_DIR}/metadata)
set(MY_APP_ICON ${CMAKE_SOURCE_DIR}/metadata/ico.png)
set_source_files_properties(${MY_APP_ICON} PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")

# Генерація cmakever.h
set(Template_ver metadata/cmakever.h.in)
configure_file(${Template_ver} ${CMAKE_CURRENT_BINARY_DIR}/../source/core/cmakever.h)

if(APPLE)
    # Увімкнення Objective-C++ для файлів .mm
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -ObjC++")
    
    # Налаштування файлу plist для пакета застосунку
    set(DATA_BUNDLE_BUNDLE_NAME "Ekzeckt")
    set(DATA_BUNDLE_GUI_IDENTIFIER "com.ekzeckt")
    set(DATA_BUNDLE_COPYRIGHT "© 2026 GitHub: Novarior")
    set(DATA_BUNDLE_INFO_STRING "Ekzeckt")
    set(DATA_BUNDLE_BUNDLE_VERSION "${CMAKE_PROJECT_VERSION}")
    string(CONCAT DATA_BUNDLE_SHORT_VERSION_STRING "v" ${CMAKE_PROJECT_VERSION_MINOR} "." ${CMAKE_PROJECT_VERSION_PATCH})

    set(DATA_BUNDLE_ICON_NAME "ico.png")
    set(DATA_BUNDLE_ICON_FILE ${CMAKE_SOURCE_DIR}/metadata/ico.png)

    configure_file(${METADATA_DIR}/Info.plist.in ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Info.plist)

    # Збірка застосунку
    add_executable(Ekzeckt MACOSX_BUNDLE ${SOURCE_PROJECT_FILES} ${MY_APP_RESOURCES} ${Template_ver} ${DATA_BUNDLE_ICON_FILE})
    # Налаштування прапорців компіляції залежно від типу збірки
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(Ekzeckt PUBLIC -g)
    else()
        target_compile_options(Ekzeckt PUBLIC -O3)
    endif()

    # Компонування з бібліотеками
    target_link_libraries(Ekzeckt PRIVATE 
        SFML::Graphics
        SFML::Audio
        SFML::Network
        SFML::System
        nlohmann_json::nlohmann_json
        "-framework Carbon"
        "-framework Cocoa"

    )

    # Info.plist і RPATH для пакета застосунку
    set_target_properties(Ekzeckt PROPERTIES
        INSTALL_RPATH "@executable_path/../Frameworks"
        BUILD_WITH_INSTALL_RPATH TRUE
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Info.plist
    )
   
    # Копіювання бібліотек SFML до пакета застосунку
    foreach(library IN LISTS SFML_LIBRARY_DIRS)
        copy_to_bundle(${library})
    endforeach()

    # Підписування застосунку за допомогою codesign
    set(CODESIGN_IDENTITY "-" CACHE STRING "Identity for codesign (default ad-hoc)")
    set(CODESIGN_ENTITLEMENTS "${CMAKE_SOURCE_DIR}/metadata/entitlements.plist")

    if(EXISTS "${CODESIGN_ENTITLEMENTS}")
        add_custom_command(TARGET Ekzeckt POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E echo "Signing Ekzeckt.app with identity ${CODESIGN_IDENTITY}"
            COMMAND codesign --deep --force --verbose --sign "${CODESIGN_IDENTITY}" --entitlements "${CODESIGN_ENTITLEMENTS}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Ekzeckt.app"
            COMMENT "Code signing Ekzeckt.app"
        )
    else()
        add_custom_command(TARGET Ekzeckt POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E echo "Signing Ekzeckt.app with identity ${CODESIGN_IDENTITY} (no entitlements file found)"
            COMMAND codesign --deep --force --verbose --sign "${CODESIGN_IDENTITY}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Ekzeckt.app"
            COMMENT "Code signing Ekzeckt.app"
        )
    endif()
endif()