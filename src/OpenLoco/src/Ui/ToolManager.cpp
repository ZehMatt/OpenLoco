#include "Ui/ToolManager.h"
#include "GameState.h"
#include "Input.h"
#include "Map/MapSelection.h"
#include "Ui/ToolManager.h"
#include "Ui/WindowManager.h"

using namespace OpenLoco::Ui;
using namespace OpenLoco::World;

namespace OpenLoco::ToolManager
{
    static Ui::WindowIdentity _toolWindowIdentity = 0;               // 0x00523390
    static Ui::WindowType _toolWindowType = Ui::WindowType::main;  // 0x00523392
    static Ui::CursorId _toolWindowCursor = Ui::CursorId::pointer; // 0x00523393
    static uint16_t _toolWidgetIndex = 0;                          // 0x00523394

    Window* toolGetActiveWindow()
    {
        if (!Input::hasFlag(Input::Flags::toolActive))
        {
            return nullptr;
        }

        return WindowManager::find(_toolWindowType, _toolWindowIdentity);
    }

    bool isToolActive(Ui::WindowType type)
    {
        if (!Input::hasFlag(Input::Flags::toolActive))
        {
            return false;
        }

        return _toolWindowType == type;
    }

    bool isToolActive(Ui::WindowType type, Ui::WindowIdentity number)
    {
        if (!isToolActive(type))
        {
            return false;
        }

        return _toolWindowIdentity == number;
    }

    bool isToolActive(Ui::WindowType type, Ui::WindowIdentity number, int16_t widgetIndex)
    {
        if (!isToolActive(type, number))
        {
            return false;
        }
        return getToolWidgetIndex() == widgetIndex;
    }

    // 0x004CE367
    // tool (al)
    // widgetIndex (dx)
    // w (esi)
    bool toolSet(const Ui::Window& w, int16_t widgetIndex, CursorId cursorId)
    {
        if (Input::hasFlag(Input::Flags::toolActive))
        {
            if (w.type == _toolWindowType && w.identity == _toolWindowIdentity && widgetIndex == _toolWidgetIndex)
            {
                toolCancel();
                return false;
            }
            else
            {
                toolCancel();
            }
        }

        Input::setFlag(Input::Flags::toolActive);
        Input::resetFlag(Input::Flags::flag6);
        ToolManager::setToolCursor(cursorId);
        ToolManager::setToolWindowType(w.type);
        ToolManager::setToolWindowIdentity(w.identity);
        ToolManager::setToolWidgetIndex(widgetIndex);
        return true;
    }

    // 0x004CE3D6
    void toolCancel()
    {
        if (Input::hasFlag(Input::Flags::toolActive))
        {
            Input::resetFlag(Input::Flags::toolActive);

            World::mapInvalidateSelectionRect();
            World::mapInvalidateMapSelectionFreeFormTiles();

            resetMapSelectionFlag(MapSelectionFlags::enable | MapSelectionFlags::enableConstruct | MapSelectionFlags::enableConstructionArrow | MapSelectionFlags::unk_03 | MapSelectionFlags::unk_04);

            if (ToolManager::getToolWidgetIndex() >= 0)
            {
                // Invalidate tool widget
                Ui::WindowManager::invalidateWidget(ToolManager::getToolWindowType(), ToolManager::getToolWindowIdentity(), ToolManager::getToolWidgetIndex());

                // Abort tool event
                Window* w = Ui::WindowManager::find(ToolManager::getToolWindowType(), ToolManager::getToolWindowIdentity());
                if (w != nullptr)
                {
                    // TODO: Handle widget ids properly for tools.
                    w->callToolAbort(ToolManager::getToolWidgetIndex(), WidgetId::none);
                }
            }
        }
    }

    void toolCancel(Ui::WindowType type, Ui::WindowIdentity number)
    {
        if (!isToolActive(type, number))
        {
            return;
        }

        toolCancel();
    }

    Ui::WindowIdentity getToolWindowIdentity()
    {
        return _toolWindowIdentity;
    }
    void setToolWindowIdentity(Ui::WindowIdentity toolWindowIdentity)
    {
        _toolWindowIdentity = toolWindowIdentity;
    }

    Ui::WindowType getToolWindowType()
    {
        return _toolWindowType;
    }
    void setToolWindowType(Ui::WindowType toolWindowType)
    {
        _toolWindowType = toolWindowType;
    }

    Ui::CursorId getToolCursor()
    {
        return _toolWindowCursor;
    }
    void setToolCursor(Ui::CursorId toolWindowCursor)
    {
        _toolWindowCursor = toolWindowCursor;
    }

    int16_t getToolWidgetIndex()
    {
        return _toolWidgetIndex;
    }
    void setToolWidgetIndex(uint16_t toolWidgetIndex)
    {
        _toolWidgetIndex = toolWidgetIndex;
    }
}
