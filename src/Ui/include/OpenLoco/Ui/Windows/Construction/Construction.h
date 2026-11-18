#pragma once

#include "Map/Track/TrackModSection.h"
#include "Ui/Widgets/CaptionWidget.h"
#include "Ui/Widgets/FrameWidget.h"
#include "Ui/Widgets/ImageButtonWidget.h"
#include "Ui/Widgets/PanelWidget.h"
#include "Ui/Widgets/TabWidget.h"
#include "Ui/Window.h"
#include "Ui/WindowManager.h"
#include "Ui/Windows/Construction/ConstructionState.h"
#include <sfl/static_vector.hpp>

namespace OpenLoco::World
{
    struct RoadElement;
    struct TrackElement;
}

namespace OpenLoco::Ui::Windows::Construction
{
    namespace Common
    {
        enum widx
        {
            frame,
            caption,
            close_button,
            panel,
            tab_construction,
            tab_station,
            tab_signal,
            tab_overhead,
        };

        namespace Widx
        {
            constexpr WidgetId kFrame{ "frame" };
            constexpr WidgetId kCaption{ "caption" };
            constexpr WidgetId kCloseButton{ "close_button" };
            constexpr WidgetId kPanel{ "panel" };
            constexpr WidgetId kTabConstruction{ "tab_construction" };
            constexpr WidgetId kTabStation{ "tab_station" };
            constexpr WidgetId kTabSignal{ "tab_signal" };
            constexpr WidgetId kTabOverhead{ "tab_overhead" };
        }

        constexpr auto makeCommonWidgets(int32_t frameWidth, int32_t frameHeight, StringId windowCaptionId)
        {
            return makeWidgets(
                Widgets::Frame(Widx::kFrame, { 0, 0 }, { frameWidth, frameHeight }, WindowColour::primary),
                Widgets::Caption(Widx::kCaption, { 1, 1 }, { frameWidth - 2, 13 }, Widgets::Caption::Style::colourText, WindowColour::primary, windowCaptionId),
                Widgets::ImageButton(Widx::kCloseButton, { frameWidth - 15, 2 }, { 13, 13 }, WindowColour::primary, ImageIds::close_button, StringIds::tooltip_close_window),
                Widgets::Panel(Widx::kPanel, { 0, 41 }, { frameWidth, frameHeight - 41 }, WindowColour::secondary),
                Widgets::Tab(Widx::kTabConstruction, { 3, 15 }, { 31, 27 }, WindowColour::secondary, ImageIds::tab, StringIds::tab_track_road_construction),
                Widgets::Tab(Widx::kTabStation, { 34, 15 }, { 31, 27 }, WindowColour::secondary, ImageIds::tab, StringIds::tab_station_construction),
                Widgets::Tab(Widx::kTabSignal, { 65, 15 }, { 31, 27 }, WindowColour::secondary, ImageIds::tab, StringIds::tab_signal_construction),
                Widgets::Tab(Widx::kTabOverhead, { 96, 15 }, { 31, 27 }, WindowColour::secondary, ImageIds::tab, StringIds::tab_electrification_construction));
        }

        void prepareDraw(Window& self);
        void resetWindow(Window& self, WidgetIndex_t tabWidgetIndex);
        void switchTab(Window& self, WidgetIndex_t widgetIndex);
        void repositionTabs(Window& self);
        void drawTabs(Window& self, Gfx::DrawingContext& drawingCtx);
        void onClose(Window& self);
        void onTick(Window& self, GhostVisibilityFlags flag);
        void sub_4CD454();
        void setTrackOptions(const uint8_t trackType);
        void setDisabledWidgets(Window& self);
        void onOpen(Window& self, const std::any& params);
        void createConstructionWindow(bool activateWidgets);
        void sub_4A3A50();
        void setNextAndPreviousTrackTile(const World::TrackElement& elTrack, const World::Pos2& pos);
        void setNextAndPreviousRoadTile(const World::RoadElement& elRoad, const World::Pos2& pos);
        bool isPointCloserToNextOrPreviousTile(const Point& point, const Viewport& viewport);

        [[nodiscard]] bool hasGhostVisibilityFlag(GhostVisibilityFlags flags);
        void setGhostVisibilityFlag(GhostVisibilityFlags flag);
        void toggleGhostVisibilityFlag(GhostVisibilityFlags flag);
        void unsetGhostVisibilityFlag(GhostVisibilityFlags flag);

        template<size_t NewCapacity, size_t LegacyCapacity>
        void copyToLegacyList(const sfl::static_vector<uint8_t, NewCapacity>& sflType, uint8_t (&legacyList)[LegacyCapacity])
        {
            static_assert(LegacyCapacity > NewCapacity);
            std::copy(sflType.begin(), sflType.end(), legacyList);
            legacyList[sflType.size()] = 0xFFU;
        }
    }

    namespace Construction
    {
        static constexpr Ui::Size kWindowSize = { 138, 276 };
        enum class TrackRoadPreviewFlags : uint8_t
        {
            none = 0U,
            skipTrackRoadSurfaces = 1U << 0,
            displayConstructionArrow = 1U << 1,
        };
        OPENLOCO_ENABLE_ENUM_OPERATORS(TrackRoadPreviewFlags);

        enum widx
        {
            left_hand_curve_very_small = 8,
            left_hand_curve_small,
            left_hand_curve,
            left_hand_curve_large,
            right_hand_curve_large,
            right_hand_curve,
            right_hand_curve_small,
            right_hand_curve_very_small,
            s_bend_dual_track_left,
            s_bend_left,
            straight,
            s_bend_right,
            s_bend_dual_track_right,
            steep_slope_down,
            slope_down,
            level,
            slope_up,
            steep_slope_up,
            bridge,
            bridge_dropdown,
            construct,
            remove,
            rotate_90,
            copy,
            paste,
        };

        namespace Widx
        {
            constexpr WidgetId kLeftHandCurveVerySmall{ "left_hand_curve_very_small" };
            constexpr WidgetId kLeftHandCurveSmall{ "left_hand_curve_small" };
            constexpr WidgetId kLeftHandCurve{ "left_hand_curve" };
            constexpr WidgetId kLeftHandCurveLarge{ "left_hand_curve_large" };
            constexpr WidgetId kRightHandCurveLarge{ "right_hand_curve_large" };
            constexpr WidgetId kRightHandCurve{ "right_hand_curve" };
            constexpr WidgetId kRightHandCurveSmall{ "right_hand_curve_small" };
            constexpr WidgetId kRightHandCurveVerySmall{ "right_hand_curve_very_small" };
            constexpr WidgetId kSBendDualTrackLeft{ "s_bend_dual_track_left" };
            constexpr WidgetId kSBendLeft{ "s_bend_left" };
            constexpr WidgetId kStraight{ "straight" };
            constexpr WidgetId kSBendRight{ "s_bend_right" };
            constexpr WidgetId kSBendDualTrackRight{ "s_bend_dual_track_right" };
            constexpr WidgetId kSteepSlopeDown{ "steep_slope_down" };
            constexpr WidgetId kSlopeDown{ "slope_down" };
            constexpr WidgetId kLevel{ "level" };
            constexpr WidgetId kSlopeUp{ "slope_up" };
            constexpr WidgetId kSteepSlopeUp{ "steep_slope_up" };
            constexpr WidgetId kBridge{ "bridge" };
            constexpr WidgetId kBridgeDropdown{ "bridge_dropdown" };
            constexpr WidgetId kConstruct{ "construct" };
            constexpr WidgetId kRemove{ "remove" };
            constexpr WidgetId kRotate90{ "rotate_90" };
            constexpr WidgetId kCopy{ "copy" };
            constexpr WidgetId kPaste{ "paste" };
        }

        // clang-format off
        constexpr uint64_t allTrack = {
            (1ULL << widx::left_hand_curve_very_small) |
            (1ULL << widx::left_hand_curve_small) |
            (1ULL << widx::left_hand_curve) |
            (1ULL << widx::left_hand_curve_large) |
            (1ULL << widx::right_hand_curve_large) |
            (1ULL << widx::right_hand_curve) |
            (1ULL << widx::right_hand_curve_small) |
            (1ULL << widx::right_hand_curve_very_small ) |
            (1ULL << widx::s_bend_dual_track_left) |
            (1ULL << widx::s_bend_left) |
            (1ULL << widx::straight) |
            (1ULL << widx::s_bend_right) |
            (1ULL << widx::s_bend_dual_track_right) |
            (1ULL << widx::steep_slope_down) |
            (1ULL << widx::slope_down) |
            (1ULL << widx::level) |
            (1ULL << widx::slope_up) |
            (1ULL << widx::steep_slope_up) | (1ULL << widx::copy) | (1ULL << widx::paste)
            };

        constexpr uint64_t allConstruction = {
            allTrack |
            (1ULL << widx::bridge) |
            (1ULL << widx::bridge_dropdown) |
            (1ULL << widx::construct) |
            (1ULL << widx::remove) |
            (1ULL << widx::rotate_90)
        };
        //clang-format on

        std::span<const Widget> getWidgets();

        void activateSelectedConstructionWidgets();
        void tabReset(Window& self);
        void drawTrack(const World::Pos3& pos, uint16_t selectedMods, uint8_t trackType, uint8_t trackPieceId, uint8_t rotation, TrackRoadPreviewFlags flags, Gfx::DrawingContext& drawingCtx);
        void drawRoad(const World::Pos3& pos, uint16_t selectedMods, uint8_t trackType, uint8_t trackPieceId, uint8_t rotation, TrackRoadPreviewFlags flags,Gfx::DrawingContext& drawingCtx);
        void removeTrackGhosts();
        void removeBlueprintGhosts();
        const WindowEventList& getEvents();
    }

    namespace Station
    {
        enum widx
        {
            station = 8,
            station_dropdown,
            image,
            rotate,
        };

        namespace Widx
        {
            constexpr WidgetId kStation{ "station" };
            constexpr WidgetId kStationDropdown{ "station_dropdown" };
            constexpr WidgetId kImage{ "image" };
            constexpr WidgetId kRotate{ "rotate" };
        }

        std::span<const Widget> getWidgets();

        void tabReset(Window& self);
        void removeStationGhost();
        const WindowEventList& getEvents();
    }

    namespace Signal
    {
        enum widx
        {
            signal = 8,
            signal_dropdown,
            both_directions,
            single_direction,
            auto_mode,
            step_label,
            step_value,
            signal_placement_step_decrease,
            signal_placement_step_increase,
        };

        namespace Widx
        {
            constexpr WidgetId kSignal{ "signal" };
            constexpr WidgetId kSignalDropdown{ "signal_dropdown" };
            constexpr WidgetId kBothDirections{ "both_directions" };
            constexpr WidgetId kSingleDirection{ "single_direction" };
            constexpr WidgetId kAutoMode{ "auto_mode" };
            constexpr WidgetId kStepLabel{ "step_label" };
            constexpr WidgetId kStepValue{ "step_value" };
            constexpr WidgetId kStepDecrease{ "step_decrease" };
            constexpr WidgetId kStepIncrease{ "step_increase" };
        }

        constexpr uint64_t kHoldableWidgets = (1ULL << widx::signal_placement_step_decrease) | (1ULL << widx::signal_placement_step_increase);

        constexpr uint8_t kDefaultSignalPlacementStepSize = 4;
        constexpr uint8_t kMaxSignalPlacementStepSize = 64;

        std::span<const Widget> getWidgets();

        void tabReset(Window& self);
        void removeSignalGhost();
        const WindowEventList& getEvents();
    }

    namespace Overhead
    {
        enum widx
        {
            checkbox_1 = 8,
            checkbox_2,
            checkbox_3,
            checkbox_4,
            image,
            track,
            track_dropdown,
        };

        namespace Widx
        {
            constexpr WidgetId kCheckbox1{ "checkbox_1" };
            constexpr WidgetId kCheckbox2{ "checkbox_2" };
            constexpr WidgetId kCheckbox3{ "checkbox_3" };
            constexpr WidgetId kCheckbox4{ "checkbox_4" };
            constexpr WidgetId kImage{ "image" };
            constexpr WidgetId kTrack{ "track" };
            constexpr WidgetId kTrackDropdown{ "track_dropdown" };
        }

        std::span<const Widget> getWidgets();

        void tabReset(Window& self);
        void removeTrackModsGhost();
        const WindowEventList& getEvents();
    }
}
