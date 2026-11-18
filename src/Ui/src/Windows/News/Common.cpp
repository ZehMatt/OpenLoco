#include "Audio/Audio.h"
#include "Config.h"
#include "Graphics/Colour.h"
#include "Message.h"
#include "MessageManager.h"
#include "Objects/InterfaceSkinObject.h"
#include "Objects/ObjectManager.h"
#include "SceneManager.h"
#include "Ui/Widgets/NewsPanelWidget.h"
#include "Ui/Windows/News/News.h"
#include "World/CompanyManager.h"

namespace OpenLoco::Ui::Windows::NewsWindow
{
    NewsState _nState{};

    void close(Window* self)
    {
        // Only affects the newspaper view; the ticker ignores this widget
        self->callOnMouseUp(Common::close_button, self->widgets[Common::close_button].id);
    }
}
