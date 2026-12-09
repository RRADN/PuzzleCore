cmake_minimum_required(VERSION 3.30)
project(ADN_ENGINE VERSION 0.2.1 LANGUAGES CXX)

set(SDL3_VERSION "3.0")

# Find or download SDL from a suitable location
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # On Linux, use your package manager to fetch SDL Libraries
    find_package(SDL3 REQUIRED)
    find_package(SDL3_image REQUIRED)
    find_package(Python3 REQUIRED)

    if (NOT SDL3_FOUND)
        message(FATAL_ERROR "Unable to find SDL3 on your system. Install it using your package manager.")
    endif()
elseif(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    # On Windows, we can use a pre-compiled SDL library stored in the project directory
    set(SDL3_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/external/SDL3/include)
    set(SDL3_LIBRARY ${CMAKE_SOURCE_DIR}/external/SDL3/lib/x64/SDL3.lib)
    include_directories(${SDL3_INCLUDE_DIR})

    set(SDL3_IMAGE_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/external/SDL3_image/include)
    set(SDL3_IMAGE_LIBRARY ${CMAKE_SOURCE_DIR}/external/SDL3_image/lib/x64/SDL3_image.lib)
    include_directories(${SDL3_INCLUDE_DIR}) 
endif()

# PuzzleCore gameplay logic (no SDL dependencies, unit tested on its own)
set(GAME_LOGIC_SOURCES
    src/game/logic/level.cpp
    src/game/logic/profile.cpp
    src/game/logic/bottle.cpp
    src/game/logic/board.cpp
    src/game/logic/levelCatalog.cpp
    src/game/logic/gameSession.cpp
    src/game/logic/profileStore.cpp
    src/game/logic/saveGame.cpp
    src/game/logic/historyStore.cpp
    src/game/logic/storagePaths.cpp
    src/game/logic/starRating.cpp
    src/game/util/textUtils.cpp
)

# PuzzleCore game layer (SDL3 rendering, input and game flow)
set(GAME_SOURCES
    src/core/timer/timer.cpp

    src/logic/input/mouse.cpp

    src/game/render/textRenderer.cpp
    src/game/render/boardRenderer.cpp
    src/game/render/uiRenderer.cpp
    src/game/render/pourAnimation.cpp
    src/game/game.cpp
)

add_executable(${PROJECT_NAME}
    #app
    src/main.cpp
    src/app/app.cpp

    #src/core/timer/timer.cpp
    
    #window
    src/platform/window/sdlWindow.cpp
    
    #events
    src/platform/events/sdlEvents.cpp
    src/platform/events/guiEvents.cpp
    src/platform/events/eventsManager.cpp

    #rendering
    src/platform/rendering/renderManager.cpp
    src/platform/rendering/textures/textureManager.cpp

    #context
    src/platform/context/contextManager.cpp

    #gui
    src/platform/gui/guiManager.cpp
    src/platform/gui/rendering/guiBackend.cpp
    src/platform/gui/rendering/guiRender.cpp
    src/platform/gui/styles/guiStyle.cpp
    src/platform/gui/windows/windowsManager.cpp
    
    #gui Windows
    src/platform/gui/windows/scene.cpp
    src/platform/gui/windows/inspector.cpp

    #entities
    src/entities/primitive/entity.cpp
    
    #collision
    src/logic/systems/collisions/collision.cpp
    src/logic/systems/collisions/collisionManager.cpp
    
    #input logic
    src/logic/input/inputManager.cpp
    src/logic/input/keysManager.cpp

    #game
    ${GAME_LOGIC_SOURCES}
    ${GAME_SOURCES}
)

#headless logic tests (no SDL)
add_executable(puzzlecore_tests
    tests/test_main.cpp
    tests/test_core.cpp
    tests/test_persistence.cpp
    tests/test_session.cpp
    ${GAME_LOGIC_SOURCES}
)

target_include_directories(puzzlecore_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/game
    ${CMAKE_SOURCE_DIR}/tests
)

# Headless integration smoke test: the same Window/Render/Input/Game objects
# as the app, clicked through the real screens with the SDL dummy driver.
add_executable(puzzlecore_smoke
    tests/smoke_game.cpp
    src/platform/window/sdlWindow.cpp
    src/platform/rendering/renderManager.cpp
    src/platform/rendering/textures/textureManager.cpp
    src/logic/input/inputManager.cpp
    src/logic/input/keysManager.cpp
    ${GAME_LOGIC_SOURCES}
    ${GAME_SOURCES}
)

target_include_directories(puzzlecore_smoke PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/game
)

target_compile_features(puzzlecore_tests PRIVATE cxx_std_17)
target_compile_features(puzzlecore_smoke PRIVATE cxx_std_17)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/game
)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME puzzlecore_logic COMMAND puzzlecore_tests)
    add_test(NAME puzzlecore_smoke COMMAND puzzlecore_smoke)
    set_tests_properties(puzzlecore_smoke PROPERTIES
        ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy"
        TIMEOUT 30
    )
endif()

#imgui
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/external/imgui)

target_sources(${PROJECT_NAME} PRIVATE

    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp

    ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
target_compile_features(puzzlecore_tests PRIVATE cxx_std_17)

#script execute
add_custom_target(generate_assets ALL
    COMMAND
        ${Python3_EXECUTABLE}
        ${CMAKE_SOURCE_DIR}/src/scripts/generator.py

    WORKING_DIRECTORY
        ${CMAKE_SOURCE_DIR}

    COMMENT "Generating asset files..."
)

add_dependencies(${PROJECT_NAME} generate_assets)

#memory leak detector
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(${PROJECT_NAME} PRIVATE
        -g3
        -O0
        -fno-omit-frame-pointer
        -fno-inline
        -fsanitize=address
    )

    target_link_options(${PROJECT_NAME} PRIVATE
        -fsanitize=address
    )
endif()

# Linking SDL libraries
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL3::SDL3 
    SDL3_image::SDL3_image
    )

target_link_libraries(puzzlecore_smoke PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_link_libraries(${PROJECT_NAME} ${SDL3_LIBRARY} ${SDL3_IMAGE_LIBRARY})
    target_link_libraries(puzzlecore_smoke ${SDL3_LIBRARY} ${SDL3_IMAGE_LIBRARY})

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/external/SDL3/lib/x64/SDL3.dll
        ${CMAKE_SOURCE_DIR}/external/SDL3_image/lib/x64/SDL3_image.dll
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()

#copy assets to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)