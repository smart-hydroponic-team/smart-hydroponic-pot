#include "config/ProvisioningManager.h"

#include <ArduinoJson.h>
#include <LittleFS.h>

#include "web/ProvisioningValidator.h"

namespace ProvisioningManager
{
    namespace
    {
        constexpr const char* CONFIG_FILE = "/provisioning.json";

        bool writeJsonFile(const JsonDocument& document)
        {
            File file = LittleFS.open(CONFIG_FILE, "w");
            if (!file)
            {
                return false;
            }

            const size_t bytesWritten = serializeJson(document, file);
            file.close();
            return bytesWritten > 0;
        }

        bool readJsonFile(JsonDocument& document)
        {
            if (!LittleFS.exists(CONFIG_FILE))
            {
                return false;
            }

            File file = LittleFS.open(CONFIG_FILE, "r");
            if (!file)
            {
                return false;
            }

            const DeserializationError error = deserializeJson(document, file);
            file.close();
            return !error;
        }
    }

    bool begin()
    {
        return LittleFS.begin();
    }

    bool saveConfig(const Config::ProvisioningConfig& config)
    {
        if (!ProvisioningValidator::validate(config))
        {
            return false;
        }

        JsonDocument document;
        document["wifi"]["ssid"] = config.wifiSsid;
        document["wifi"]["password"] = config.wifiPassword;
        document["api"]["username"] = config.apiUsername;
        document["api"]["password"] = config.apiPassword;

        return writeJsonFile(document);
    }

    bool loadConfig(Config::ProvisioningConfig& config)
    {
        JsonDocument document;
        if (!readJsonFile(document))
        {
            return false;
        }

        Config::ProvisioningConfig loadedConfig;
        loadedConfig.wifiSsid = document["wifi"]["ssid"].as<String>();
        loadedConfig.wifiPassword = document["wifi"]["password"].as<String>();
        loadedConfig.apiUsername = document["api"]["username"].as<String>();
        loadedConfig.apiPassword = document["api"]["password"].as<String>();

        if (!ProvisioningValidator::validate(loadedConfig))
        {
            return false;
        }

        config = loadedConfig;
        return true;
    }

    bool hasConfig()
    {
        Config::ProvisioningConfig config;
        return loadConfig(config);
    }

    bool clearConfig()
    {
        if (!LittleFS.exists(CONFIG_FILE))
        {
            return true;
        }

        return LittleFS.remove(CONFIG_FILE);
    }
}
