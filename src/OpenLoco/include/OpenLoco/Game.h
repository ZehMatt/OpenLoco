#pragma once

#include <OpenLoco/Core/FileSystem.hpp>
#include <cstdint>
#include <optional>
#include <string>

namespace OpenLoco
{
    enum class GameStateFlags : uint32_t;

    enum class LoadOrQuitMode : uint16_t
    {
        loadGamePrompt,
        returnToTitlePrompt,
        quitGamePrompt,
    };
}

namespace OpenLoco::Game
{
    enum class BrowseIntent : uint8_t
    {
        loadGame,
        loadLandscape,
        loadHeightmap,
        saveGame,
        saveGameAndContinue,
        saveLandscape,
        saveLandscapeAndContinue,
        saveScenario,
    };

    void loadSaveGameOpen();
    void loadLandscapeOpen();
    void loadHeightmapOpen();
    void saveSaveGameOpen(BrowseIntent intent);
    void saveScenarioOpen();
    void saveLandscapeOpen(BrowseIntent intent);
    void onBrowseComplete(BrowseIntent intent, const std::optional<std::string>& result);

    void loadGame();
    void quitGame();
    void returnToTitle();
    void confirmSaveGame(LoadOrQuitMode promptSaveType);
    bool saveLandscape(const std::string& filename);

    void onDropFile(const std::string& path);
    void loadDroppedFile(const fs::path& path);

    std::string getActiveSavePath();
    void setActiveSavePath(std::string path);

    GameStateFlags getFlags();
    void setFlags(GameStateFlags flags);
    bool hasFlags(GameStateFlags flags);
    void removeFlags(GameStateFlags flags);
}
