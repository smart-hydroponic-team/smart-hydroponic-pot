#include "web/ProvisioningValidator.h"

namespace ProvisioningValidator
{
    namespace
    {
        bool hasNonEmptyLength(const String& value)
        {
            return value.length() > 0;
        }
    }

    bool validate(const Config::ProvisioningConfig& config)
    {
        const String* fields[] = {
            &config.wifiSsid,
            &config.wifiPassword,
            &config.apiUsername,
            &config.apiPassword};

        for (const String* field : fields)
        {
            if (field == nullptr || !hasNonEmptyLength(*field))
            {
                return false;
            }
        }

        return true;
    }
}
