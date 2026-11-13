set(private_files
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Chart.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Dropdown.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/LastMapWindowAttributes.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/ProgressBar.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/About.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/AboutMusic.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/BuildVehicle.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Cheats.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/CompanyFaceSelection.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/CompanyInfoPanel.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/CompanyList.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/CompanyWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Construction/Blueprints.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Construction/Common.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Construction/ConstructionTab.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Construction/OverheadTab.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Construction/SignalTab.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Construction/StationTab.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/DebugWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/DragVehiclePart.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/EditKeyboardShortcut.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/EditorStepController.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/EditorStatusLine.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Error.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/IndustryList.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/IndustryWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/KeyboardShortcuts.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/LandscapeGeneration.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/MapToolTip.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/MapWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/MessageWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/MusicJukebox.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/MusicSelection.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/NetworkStatus.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/News/Common.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/News/News.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/News/Ticker.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/ObjectLoadError.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/ObjectSelectionWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Options.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/ProgressBar.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/PromptBrowseWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/PromptOkCancelWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/PromptSaveWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/ScenarioOptions.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/ScenarioSelect.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/StationList.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/StationWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TerraForm.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TextInputWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TileInspector.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TimePanel.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TitleExit.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TitleLogo.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TitleMenu.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TitleOptions.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TitleVersion.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/ToolTip.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/ToolbarTop.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TownList.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/TownWindow.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Tutorial.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/Vehicle.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Windows/VehicleList.cpp"
)

set(public_link_libraries
    OpenLoco
)

set(msvc_private_compile_definitions
    _MBCS
    DEBUG_WIN32=1
    _CRT_SECURE_NO_WARNINGS
    _CRT_NONSTDC_NO_DEPRECATE
    _USE_MATH_DEFINES
    _WINSOCK_DEPRECATED_NO_WARNINGS
)

set(private_compile_definitions
    $<$<CXX_COMPILER_ID:MSVC>:${msvc_private_compile_definitions}>
)

loco_add_library(Ui STATIC
    PRIVATE_FILES
        ${private_files}
    PUBLIC_LINK_LIBRARIES
        ${public_link_libraries}
    PRIVATE_COMPILE_DEFINITIONS
        ${private_compile_definitions}
)

target_include_directories(Ui PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../OpenLoco/include/OpenLoco")

if (TARGET OpenLocoTests)
    target_link_libraries(OpenLocoTests PRIVATE Ui)
endif()
