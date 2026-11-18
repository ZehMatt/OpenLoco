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

    // 0x00428F8B
    void open(MessageId messageIndex)
    {
        bool isOld = false;
        auto news = MessageManager::get(messageIndex);
        if (news == nullptr)
        {
            return;
        }

        if ((news->timeActive != 0) && (SceneManager::getSceneAge() >= 10))
        {
            isOld = true;
        }

        MessageManager::setActiveIndex(messageIndex);

        const auto& mtd = getMessageTypeDescriptor(news->type);

        if (!isOld)
        {
            auto messageSubType = mtd.criticality;

            if (messageSubType == MessageCriticality::majorCompany)
            {
                if (news->companyId != CompanyManager::getControllingId())
                {
                    messageSubType = MessageCriticality::majorCompetitor;
                }
            }

            if (messageSubType == MessageCriticality::minorCompany)
            {
                if (news->companyId != CompanyManager::getControllingId())
                {
                    messageSubType = MessageCriticality::minorCompetitor;
                }
            }

            auto newsSettings = Config::get().newsSettings[static_cast<uint8_t>(messageSubType)];

            if (newsSettings == Config::NewsType::none)
            {
                news->setActive(false);
                return;
            }

            if (newsSettings == Config::NewsType::ticker)
            {
                _nState.numCharsToDisplay = 0;

                WindowManager::open(WindowType::news, Variant::ticker, false);

                return;
            }
        }

        if (!isOld)
        {
            Audio::SoundId soundId = Audio::SoundId::notification;

            if (!Config::get().audio.playNewsSounds)
            {
                soundId = Audio::SoundId::null;
            }
            else if (news->companyId == CompanyId::null || news->companyId == CompanyManager::getControllingId())
            {
                soundId = mtd.sound;
            }

            if (soundId != Audio::SoundId::null)
            {
                int32_t pan = Ui::width() / 2;
                Audio::playSound(soundId, Audio::ChannelId::ui, pan);
            }
        }

        if (mtd.hasFlag(MessageTypeFlags::isGeneralNews))
        {
            WindowManager::open(WindowType::news, Variant::news2, isOld);
        }
        else
        {
            WindowManager::open(WindowType::news, Variant::news1, isOld);
        }
    }

    // 0x0042AC27
    void openLastMessage()
    {
        if (MessageManager::getActiveIndex() != MessageId::null)
        {
            auto message = MessageManager::get(MessageManager::getActiveIndex());
            if (message->isActive())
            {
                // If the current active message was user selected then remove from queue of active messages
                if (message->isUserSelected())
                {
                    message->setActive(false);
                }
            }
        }

        MessageManager::setActiveIndex(MessageId::null);
        WindowManager::close(WindowType::news, 0);

        if (MessageManager::getNumMessages() != 0)
        {
            auto message = MessageManager::get(MessageId(MessageManager::getNumMessages() - 1));
            message->setUserSelected();
            message->timeActive++;

            NewsWindow::open(MessageId(MessageManager::getNumMessages() - 1));
        }
    }

    void close(Window* self)
    {
        // Only affects the newspaper view; the ticker ignores this widget
        self->callOnMouseUp(Common::close_button, self->widgets[Common::close_button].id);
    }
}
