#pragma once

#include "Localisation/FormatArguments.hpp"
#include "Localisation/StringManager.h"
#include "Ui/Window.h"
#include "Ui/WindowType.h"
#include <cstdint>

namespace OpenLoco::Ui::Windows::TextInput
{
    struct OpenParams
    {
        WindowType callerType;
        WindowIdentity callerIdentity;
        StringId title;
        StringId message;
        StringId value;
        int16_t callingWidget;
        FormatArgumentsBuffer valueArgs{};
        uint32_t inputSize = StringManager::kUserStringSize - 1;
        FormatArgumentsBuffer commonArgs{ FormatArguments::common() };
    };
}
