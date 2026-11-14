#include "EditorController.h"
#include "Graphics/TextRenderer.h"
#include "Objects/ObjectManager.h"
#include "Ui/Widget.h"
#include "Ui/Widgets/Wt3Widget.h"
#include "Ui/WindowManager.h"

namespace OpenLoco::Ui::Windows::EditorStatusLine
{
    enum widx
    {
        frame,
    };

    namespace Widx
    {
        constexpr WidgetId kFrame{ "frame" };
    }

    static constexpr Ui::Size kWindowSize = { 140, 32 };

    static constexpr auto widgets = makeWidgets(
        Widgets::Wt3Widget(Widx::kFrame, { 0, 0 }, kWindowSize, WindowColour::primary)

    );

    REGISTER_WINDOW(WindowType::editorStatusLine, kWindowSize, WindowFlags::stickToFront | WindowFlags::transparent | WindowFlags::noBackground);

    static const WindowEventList& getEvents();

    static void onOpen(Window& self)
    {
        self.x = (Ui::width() - kWindowSize.width) / 2;
        self.y = Ui::height() - kWindowSize.height;

        self.setWidgets(widgets);
        self.initScrollWidgets();
        self.setColour(WindowColour::primary, AdvancedColour(Colour::mutedSeaGreen).translucent());
        self.setColour(WindowColour::secondary, AdvancedColour(Colour::mutedSeaGreen).translucent());
        self.setColour(WindowColour::tertiary, AdvancedColour(Colour::mutedSeaGreen).translucent());

        self.y = Ui::height() - self.height;
        self.x = (std::max(Ui::width(), 640) - self.width) / 2;
    }

    void open()
    {
        WindowManager::open(WindowType::editorStatusLine);
    }

    static void draw(Window& self, Gfx::DrawingContext& drawingCtx)
    {
        auto& widget = self.widgets[widx::frame];
        auto point = Point(widget.midX(), self.height - 12);

        auto tr = Gfx::TextRenderer(drawingCtx);
        auto stepStringId = EditorController::getCurrentStepString();
        tr.drawStringCentred(point, self.getColour(WindowColour::tertiary).opaque().outline(), stepStringId);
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
