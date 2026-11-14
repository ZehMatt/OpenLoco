#include "Graphics/Colour.h"
#include "Graphics/TextRenderer.h"
#include "Ui.h"
#include "Ui/Widget.h"
#include "Ui/Window.h"
#include "Ui/WindowManager.h"
#include <OpenLoco/Version.hpp>

namespace OpenLoco::Ui::Windows::TitleVersion
{
    static const WindowEventList& getEvents();

    static constexpr auto kWidth = 512;
    static constexpr auto kHeight = 30;

    REGISTER_WINDOW(WindowType::openLocoVersion, Ui::Size(kWidth, kHeight), WindowFlags::stickToFront | WindowFlags::transparent | WindowFlags::noBackground | WindowFlags::framedWidgets);

    static void onOpen(Window& self)
    {
        self.x = 8;
        self.y = Ui::height() - kHeight;

        self.y = Ui::height() - self.height;
    }

    void open()
    {
        WindowManager::open(WindowType::openLocoVersion);
    }

    // 0x00439236
    static void draw([[maybe_unused]] Ui::Window& window, Gfx::DrawingContext& drawingCtx)
    {
        auto tr = Gfx::TextRenderer(drawingCtx);

        auto versionInfo = Version::getVersionInfo();
        auto point = Point(0, 0);
        tr.drawString(point, AdvancedColour(Colour::white).outline(), versionInfo.c_str());

        auto platformInfo = Version::getPlatformInfo();
        point.y += 12;
        tr.drawString(point, AdvancedColour(Colour::white).outline(), platformInfo.c_str());
    }

    static constexpr WindowEventList kEvents = {
        .draw = draw,
        .onOpen = onOpen,
    };

    static const WindowEventList& getEvents()
    {
        return kEvents;
    }
}
