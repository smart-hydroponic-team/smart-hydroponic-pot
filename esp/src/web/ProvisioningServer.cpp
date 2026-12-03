

#include "web/ProvisioningServer.h"
#include "web/ProvisioningValidator.h"
#include "config/ProvisioningConfig.h"
#include "config/ProvisioningManager.h"
#include <ArduinoJson.h>
#include <WebServer.h>

namespace ProvisioningServer
{
    WebServer server(80);

    void start()
    {
        server.on("/api/health", HTTP_GET, []()
                  { server.send(200, "application/json", "{\"status\":\"ok\"}"); });

        server.on("/api/provision", HTTP_POST, []()
                  {
            JsonDocument document;

            DeserializationError error = deserializeJson(document, server.arg("plain"));

            if (error) {
                server.send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
                return;
            }

            Config::ProvisioningConfig config;

            config.wifiSsid = document["wifi"]["ssid"].as<String>();
            config.wifiPassword = document["wifi"]["password"].as<String>();
            config.apiUsername = document["api"]["username"].as<String>();
            config.apiPassword = document["api"]["password"].as<String>();

            if (!ProvisioningValidator::validate(config)) {
                server.send(400, "application/json", "{\"error\":\"Missing or empty fields\"}");
                return;
            }

            if (!ProvisioningManager::saveConfig(config)) {
                server.send(500, "application/json", "{\"error\":\"Failed to save configuration\"}");
                return;
            }

            server.send(200, "application/json", "{\"status\":\"received\"}"); });

        server.begin();
    }

    void stop()
    {
        server.stop();
    }

    void handleClient()
    {
        server.handleClient();
    }
}
