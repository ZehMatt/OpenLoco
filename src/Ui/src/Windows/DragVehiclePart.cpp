#include "Entities/EntityManager.h"
#include "Graphics/DrawingContext.h"
#include "Graphics/RenderTarget.h"
#include "Input.h"
#include "OpenLoco.h"
#include "Ui/ToolTip.h"
#include "Ui/Widget.h"
#include "Ui/Widgets/Wt3Widget.h"
#include "Ui/WindowManager.h"
#include "Vehicles/Vehicle.h"
#include "Vehicles/VehicleBogie.h"
#include "Vehicles/VehicleDraw.h"

namespace OpenLoco::Ui::Windows::DragVehiclePart
{
    enum widx
    {
        frame
    };

    namespace Widx
    {
        constexpr WidgetId kFrame{ "frame" };
    }

    // 0x00522504
    static constexpr auto widgets = makeWidgets(
        Widgets::Wt3Widget(Widx::kFrame, { 0, 0 }, { 150, 60 }, WindowColour::primary)

    );

    REGISTER_WINDOW(WindowType::dragVehiclePart, Ui::Size(150, 60), WindowFlags::transparent | WindowFlags::stickToFront);

    static Vehicles::VehicleBogie* _dragCarComponent = nullptr; // 0x0113614E
    static EntityId _dragVehicleHead = EntityId::null;          // 0x01136156

    static const WindowEventList& getEvents();

    static void onClose([[maybe_unused]] Window& self)
    {
        _dragCarComponent = nullptr;
        _dragVehicleHead = EntityId::null;
    }

    static void onTick(Window& self)
    {
        if (WindowManager::find(WindowType::vehicle, enumValue(_dragVehicleHead)) == nullptr)
        {
            // Parent window no longer exists; close ourselves
            WindowManager::close(&self);
        }
    }

    // 0x004B62FE
    static Ui::CursorId cursor(Window& self, [[maybe_unused]] const WidgetIndex_t widgetIdx, [[maybe_unused]] const WidgetId id, [[maybe_unused]] const int16_t x, [[maybe_unused]] const int16_t y, [[maybe_unused]] const Ui::CursorId fallback)
    {
        self.height = 0; // Set to zero so that skipped in window find
        Vehicle::Details::scrollDrag(Input::getScrollLastLocation());
        self.height = 60;
        return CursorId::dragHand;
    }

    // 0x004B6271
    static void onMove(Window& self, [[maybe_unused]] const int16_t x, [[maybe_unused]] const int16_t y)
    {
        const auto height = self.height;
        self.height = 0; // Set to zero so that skipped in window find
        Vehicle::Details::scrollDragEnd(Input::getScrollLastLocation());
        // Reset the height so that invalidation works correctly
        self.height = height;

        WindowManager::invalidate(WindowType::vehicle, enumValue(_dragVehicleHead));
        WindowManager::close(&self);
    }

    // 0x004B6197
    static void draw(Ui::Window& self, Gfx::DrawingContext& drawingCtx)
    {
        if (drawingCtx.pushClip(Ui::Rect(0, 0, self.width, self.height)))
        {
            Vehicles::Vehicle train(_dragVehicleHead);
            for (auto& car : train.cars)
            {
                if (car.front == _dragCarComponent)
                {
                    drawVehicleInline(drawingCtx, car, { 0, 19 }, VehicleInlineMode::basic, VehiclePartsToDraw::bogies);
                    drawVehicleInline(drawingCtx, car, { 0, 19 }, VehicleInlineMode::basic, VehiclePartsToDraw::bodies);
                    break;
                }
            }
            drawingCtx.popClip();
        }
    }

    // 0x004B3B7E
    static void onOpen(Window& self, const std::any& params)
    {
        const auto& [frontId] = std::any_cast<const std::tuple<EntityId>&>(params);

        auto* front = EntityManager::get<Vehicles::VehicleBogie>(frontId);
        if (front == nullptr)
        {
            WindowManager::close(&self);
            return;
        }

        _dragCarComponent = front;
        _dragVehicleHead = front->head;
        WindowManager::invalidate(WindowType::vehicle, enumValue(front->head));

        uint16_t width = 0;
        Vehicles::Vehicle train(front->head);
        for (auto& car : train.cars)
        {
            if (car.front == front)
            {
                width = getWidthVehicleInline(car);
                break;
            }
        }

        auto pos = Ui::ToolTip::getTooltipMouseLocation();
        pos.y -= 30;
        pos.x -= width / 2;

        self.x = pos.x;
        self.y = pos.y;
        self.setSizeFixed({ width, 60 });

        self.setWidgets(widgets);
        self.widgets[widx::frame].right = self.width - 1;

        Input::windowPositionBegin(Ui::ToolTip::getTooltipMouseLocation().x, Ui::ToolTip::getTooltipMouseLocation().y, &self, widx::frame);
    }

    static constexpr WindowEventList kEvents = {
        .onClose = onClose,
        .onTick = onTick,
        .cursor = cursor,
        .onMove = onMove,
        .draw = draw,
        .onOpen = onOpen,
    };

    static const WindowEventList& getEvents()
    {
        return kEvents;
    }

    Vehicles::VehicleBogie* getDragCarComponent()
    {
        return _dragCarComponent;
    }
}
