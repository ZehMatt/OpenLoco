#include "Game.h"
#include "Audio/Audio.h"
#include "Config.h"
#include "EditorController.h"
#include "Environment.h"
#include "GameCommands/GameCommands.h"
#include "GameCommands/General/LoadSaveQuit.h"
#include "GameState.h"
#include "GameStateFlags.h"
#include "Input.h"
#include "Localisation/StringIds.h"
#include "Map/MapGenerator/MapGenerator.h"
#include "MultiPlayer.h"
#include "Objects/ObjectIndex.h"
#include "OpenLoco.h"
#include "S5/S5.h"
#include "Scenario/Scenario.h"
#include "Scenario/ScenarioOptions.h"
#include "SceneManager.h"
#include "Ui/ProgressBar.h"
#include "Ui/ToolManager.h"
#include "Ui/WindowManager.h"
#include "Ui/WindowType.h"
#include "World/CompanyManager.h"

namespace OpenLoco::Game
{
    // TODO: move into GameState?
    static std::string _activeSavePath; // 0x0050B745

    using Ui::Windows::PromptBrowse::browse_type;

    static void openBrowsePrompt(std::string path, StringId titleId, browse_type type, const char* filter, BrowseIntent intent)
    {
        Ui::WindowManager::open(Ui::WindowType::fileBrowserPrompt, intent, type, std::move(path), std::string(filter), titleId);
    }

    // 0x004416FF
    void loadSaveGameOpen()
    {
        auto path = Environment::getPath(Environment::PathId::save).make_preferred().u8string();

        openBrowsePrompt(path, StringIds::title_prompt_load_game, browse_type::load, S5::filterSV5, BrowseIntent::loadGame);
    }

    // 0x004417A7
    void loadLandscapeOpen()
    {
        auto path = Environment::getPath(Environment::PathId::landscape).make_preferred().u8string();

        openBrowsePrompt(path, StringIds::title_prompt_load_landscape, browse_type::load, S5::filterSC5, BrowseIntent::loadLandscape);
    }

    void loadHeightmapOpen()
    {
        fs::path basePath = Environment::getPath(Environment::PathId::heightmap);
        Environment::autoCreateDirectory(basePath);
        auto path = basePath.make_preferred().u8string();

        // TODO: make named constant for filter?
        openBrowsePrompt(path, StringIds::title_load_png_heightmap_file, browse_type::load, "*.png", BrowseIntent::loadHeightmap);
    }

    // 0x00441843
    void saveSaveGameOpen(BrowseIntent intent)
    {
        auto path = _activeSavePath;

        openBrowsePrompt(path, StringIds::title_prompt_save_game, browse_type::save, S5::filterSV5, intent);
    }

    // 0x004418DB
    void saveScenarioOpen()
    {
        auto path = Environment::getPath(Environment::PathId::scenarios) / Scenario::getOptions().scenarioName;
        auto savePath = path.u8string() + S5::extensionSC5;

        openBrowsePrompt(savePath, StringIds::title_prompt_save_scenario, browse_type::save, S5::filterSC5, BrowseIntent::saveScenario);
    }

    // 0x00441993
    void saveLandscapeOpen(BrowseIntent intent)
    {
        Scenario::getOptions().scenarioFlags &= ~Scenario::ScenarioFlags::landscapeGenerationDone;
        if (hasFlags(GameStateFlags::tileManagerLoaded))
        {
            Scenario::getOptions().scenarioFlags |= Scenario::ScenarioFlags::landscapeGenerationDone;
            Scenario::drawScenarioMiniMapImage();
        }

        auto path = Environment::getPath(Environment::PathId::landscape) / Scenario::getOptions().scenarioName;
        auto savePath = path.u8string() + S5::extensionSC5;

        openBrowsePrompt(savePath, StringIds::title_prompt_save_landscape, browse_type::save, S5::filterSC5, intent);
    }

    // 0x0043BFF8
    void loadGame()
    {
        GameCommands::LoadSaveQuitGameArgs args{};
        args.loadQuitMode = LoadOrQuitMode::loadGamePrompt;
        args.saveMode = GameCommands::LoadSaveQuitGameArgs::SaveMode::closeSavePrompt;
        GameCommands::doCommand(args, GameCommands::Flags::apply);

        ToolManager::toolCancel();

        if (SceneManager::isEditorMode())
        {
            Game::loadLandscapeOpen();
        }
        else if (!SceneManager::isNetworked())
        {
            Game::loadSaveGameOpen();
        }
        else if (SceneManager::isNetworked())
        {
            // 0x0043C0DB
            if (CompanyManager::getControllingId() == GameCommands::getUpdatingCompanyId())
            {
                MultiPlayer::setFlag(MultiPlayer::flags::flag_4);
                MultiPlayer::setFlag(MultiPlayer::flags::flag_3);
            }
        }

        // 0x0043C0D1
        Gfx::invalidateScreen();
    }

    // 0x0043C182
    void quitGame()
    {
        GameCommands::resetCommandNestLevel();

        // Path for networked games; untested.
        if (SceneManager::isNetworked())
        {
            SceneManager::removeSceneFlags(SceneManager::Flags::networked);
            auto playerCompanyId = CompanyManager::getControllingId();
            auto previousUpdatingId = GameCommands::getUpdatingCompanyId();
            GameCommands::setUpdatingCompanyId(playerCompanyId);

            Ui::WindowManager::closeAllFloatingWindows();

            GameCommands::setUpdatingCompanyId(previousUpdatingId);
            SceneManager::addSceneFlags(SceneManager::Flags::networked);

            // If the other party is leaving the game, go back to the title screen.
            if (playerCompanyId != previousUpdatingId)
            {
                // 0x0043C1CD
                SceneManager::removeSceneFlags(SceneManager::Flags::networked);
                SceneManager::removeSceneFlags(SceneManager::Flags::networkHost);
                CompanyManager::setControllingId(CompanyId(0));
                CompanyManager::setSecondaryPlayerId(CompanyId::null);

                Gfx::invalidateScreen();
                ObjectManager::loadIndex();

                Ui::WindowManager::close(Ui::WindowType::options);
                Ui::WindowManager::close(Ui::WindowType::companyFaceSelection);
                Ui::WindowManager::close(Ui::WindowType::objectSelection);

                SceneManager::removeSceneFlags(SceneManager::Flags::editor);
                Audio::pauseSound();
                Audio::unpauseSound();

                if (Input::hasFlag(Input::Flags::rightMousePressed))
                {
                    Input::stopCursorDrag();
                    Input::resetFlag(Input::Flags::rightMousePressed);
                }

                Ui::WindowManager::reopen(Ui::WindowType::error, StringIds::error_the_other_player_has_exited_the_game, StringIds::null, FormatArgumentsBuffer(FormatArguments::common()));

                SceneManager::requestScene(SceneManager::SceneId::title);
                return;
            }
        }

        // 0x0043C1C8
        exitCleanly();
    }

    // 0x0043C0FD
    void returnToTitle()
    {
        if (SceneManager::isNetworked())
        {
            Ui::WindowManager::closeAllFloatingWindows();
        }

        Ui::WindowManager::close(Ui::WindowType::options);
        Ui::WindowManager::close(Ui::WindowType::companyFaceSelection);
        Ui::WindowManager::close(Ui::WindowType::objectSelection);
        Ui::WindowManager::close(Ui::WindowType::saveGamePrompt);

        SceneManager::removeSceneFlags(SceneManager::Flags::editor);
        Audio::stopAll();

        if (Input::hasFlag(Input::Flags::rightMousePressed))
        {
            Input::stopCursorDrag();
            Input::resetFlag(Input::Flags::rightMousePressed);
        }

        SceneManager::requestScene(SceneManager::SceneId::title);
    }

    // 0x0043C427
    void confirmSaveGame(LoadOrQuitMode promptSaveType)
    {
        ToolManager::toolCancel();

        if (SceneManager::isEditorMode())
        {
            Game::saveLandscapeOpen(BrowseIntent::saveLandscapeAndContinue);
        }
        else if (!SceneManager::isNetworked())
        {
            Game::saveSaveGameOpen(BrowseIntent::saveGameAndContinue);
        }
        else
        {
            // 0x0043C511
            GameCommands::do_72();
            MultiPlayer::setFlag(MultiPlayer::flags::flag_2);

            switch (promptSaveType)
            {
                case LoadOrQuitMode::loadGamePrompt:
                    MultiPlayer::setFlag(MultiPlayer::flags::flag_13); // intend to load?
                    break;
                case LoadOrQuitMode::returnToTitlePrompt:
                    MultiPlayer::setFlag(MultiPlayer::flags::flag_14); // intend to return to title?
                    break;
                case LoadOrQuitMode::quitGamePrompt:
                    MultiPlayer::setFlag(MultiPlayer::flags::flag_15); // intend to quit game?
                    break;
            }
        }

        // 0x0043C411
        Gfx::invalidateScreen();
    }

    // 0x0043C446
    static bool saveGame(const std::string& filename)
    {
        auto path = fs::u8path(filename).replace_extension(S5::extensionSV5);
        _activeSavePath = path.u8string();

        S5::SaveFlags flags = S5::SaveFlags::none;
        if (Config::get().exportObjectsWithSaves)
        {
            flags = S5::SaveFlags::packCustomObjects;
        }

        if (!S5::exportGameStateToFile(path, flags))
        {
            Ui::WindowManager::reopen(Ui::WindowType::error, StringIds::error_game_save_failed, StringIds::null, FormatArgumentsBuffer(FormatArguments::common()));
            return false;
        }

        return true;
    }

    static void continueAfterSave()
    {
        GameCommands::LoadSaveQuitGameArgs args{};
        args.loadQuitMode = LoadOrQuitMode::loadGamePrompt;
        args.saveMode = GameCommands::LoadSaveQuitGameArgs::SaveMode::dontSave;
        GameCommands::doCommand(args, GameCommands::Flags::apply);
    }

    bool saveLandscape(const std::string& filename)
    {
        // 0x0043C4B3
        auto path = fs::u8path(filename).replace_extension(S5::extensionSC5);
        _activeSavePath = path.u8string();

        bool saveResult = !S5::exportGameStateToFile(path, S5::SaveFlags::scenario);
        if (saveResult)
        {
            Ui::WindowManager::reopen(Ui::WindowType::error, StringIds::landscape_save_failed, StringIds::null, FormatArgumentsBuffer(FormatArguments::common()));
        }

        return saveResult;
    }

    void onBrowseComplete(BrowseIntent intent, const std::optional<std::string>& result)
    {
        switch (intent)
        {
            case BrowseIntent::loadGame:
                if (result)
                {
                    // 0x0043C033
                    auto path = fs::u8path(*result).replace_extension(S5::extensionSV5);
                    _activeSavePath = path.u8string();

                    SceneManager::requestSceneLoad(SceneManager::SceneId::gameplay, path, S5::LoadFlags::none);
                }
                return;

            case BrowseIntent::loadLandscape:
                if (result)
                {
                    // 0x0043C087
                    auto path = fs::u8path(*result).replace_extension(S5::extensionSC5);
                    _activeSavePath = path.u8string();

                    // 0x004424CE
                    SceneManager::requestSceneLoad(SceneManager::SceneId::editor, path, S5::LoadFlags::landscape);
                }
                return;

            case BrowseIntent::loadHeightmap:
                if (result)
                {
                    World::MapGenerator::setPngHeightmapPath(fs::u8path(*result));
                    Ui::WindowManager::invalidate(Ui::WindowType::landscapeGeneration);
                }
                return;

            case BrowseIntent::saveGame:
                if (!result)
                {
                    // Cancelled by user
                    Gfx::invalidateScreen();
                    return;
                }
                saveGame(*result);
                return;

            case BrowseIntent::saveGameAndContinue:
                if (result && saveGame(*result))
                {
                    continueAfterSave();
                }
                return;

            case BrowseIntent::saveLandscape:
                if (result)
                {
                    saveLandscape(*result);
                    Gfx::invalidateScreen();
                }
                return;

            case BrowseIntent::saveLandscapeAndContinue:
                if (result && saveLandscape(*result))
                {
                    // load landscape
                    continueAfterSave();
                }
                return;

            case BrowseIntent::saveScenario:
                if (result)
                {
                    EditorController::saveScenario(*result);
                }
                return;
        }
    }

    void onDropFile(const std::string& pathString)
    {
        if (!(SceneManager::isTitleMode() || SceneManager::isPlayMode() || SceneManager::isEditorMode()))
        {
            return;
        }

        fs::path path = fs::canonical(pathString);

        if (!fs::is_regular_file(path))
        {
            // Just ignore whatever was dropped
            // TODO open error window? Use dropped folders (fs::is_directory) if browse prompt is open?
            return;
        }

        FormatArguments args{};

        // push name of file
        {
            char* buffer_2039 = StringManager::getBufferString(StringIds::buffer_2039);
            auto name = path.stem().make_preferred().u8string();
            strncpy(&buffer_2039[0], name.c_str(), 512);
            args.push(StringIds::buffer_2039);
        }

        // Check file extension - is it a save file?
        if (S5::matchesFilter(path, S5::filterSV5))
        {
            if (SceneManager::isEditorMode())
            {
                // Loading saves in the scenario editor doesn't work so give an error message instead
                Ui::WindowManager::reopen(Ui::WindowType::error, StringIds::error_saves_cant_be_loaded_in_editor, StringIds::null, FormatArgumentsBuffer(FormatArguments::common()));
                return;
            }

            Ui::WindowManager::open(Ui::WindowType::confirmationPrompt, Ui::WindowType::main, Ui::WindowIdentity{ 0 }, StringIds::title_dropped_file, StringIds::load_save_file_prompt, FormatArgumentsBuffer(args), StringIds::load_save_file_confirm, std::any(path));
            return;
        }

        // Is it a scenario/landscape file?
        if (S5::matchesFilter(path, S5::filterSC5))
        {
            if (SceneManager::isEditorMode())
            {
                // Prompt to load landscape/scenario file to edit.

                Ui::WindowManager::open(Ui::WindowType::confirmationPrompt, Ui::WindowType::main, Ui::WindowIdentity{ 0 }, StringIds::title_dropped_file, StringIds::load_landscape_file_prompt, FormatArgumentsBuffer(args), StringIds::load_landscape_file_confirm, std::any(path));
                return;
            }

            // Prompt to play scenario.
            // TODO check that it is a scenario and not just a 'landscape'

            Ui::WindowManager::open(Ui::WindowType::confirmationPrompt, Ui::WindowType::main, Ui::WindowIdentity{ 0 }, StringIds::title_dropped_file, StringIds::load_scenario_file_prompt, FormatArgumentsBuffer(args), StringIds::load_scenario_file_confirm, std::any(path));
            return;
        }

        Ui::WindowManager::reopen(Ui::WindowType::error, StringIds::error_invalid_file_type, StringIds::null, FormatArgumentsBuffer(FormatArguments::common()));
        return;
    }

    void loadDroppedFile(const fs::path& path)
    {
        if (S5::matchesFilter(path, S5::filterSV5))
        {
            SceneManager::requestSceneLoad(SceneManager::SceneId::gameplay, path, S5::LoadFlags::none);
            return;
        }

        if (SceneManager::isEditorMode())
        {
            SceneManager::requestSceneLoad(SceneManager::SceneId::editor, path, S5::LoadFlags::landscape);
            return;
        }

        Scenario::loadAndStart(path);
    }

    std::string getActiveSavePath()
    {
        return _activeSavePath;
    }

    void setActiveSavePath(std::string path)
    {
        _activeSavePath = std::move(path);
    }

    GameStateFlags getFlags()
    {
        return getGameState().flags;
    }

    void setFlags(GameStateFlags flags)
    {
        getGameState().flags = flags;
    }

    bool hasFlags(GameStateFlags flags)
    {
        return (getFlags() & flags) != GameStateFlags::none;
    }

    void removeFlags(GameStateFlags flags)
    {
        setFlags(getFlags() & ~flags);
    }
}
