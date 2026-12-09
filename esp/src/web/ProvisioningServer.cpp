#include "web/ProvisioningServer.h"
#include "web/ProvisioningValidator.h"
#include "config/ProvisioningConfig.h"
#include "config/ProvisioningManager.h"
#include "identity/DeviceIdentity.h"
#include <ArduinoJson.h>
#include <WebServer.h>

namespace ProvisioningServer
{
    WebServer server(80);

    void start()
    {
        server.on("/api/health", HTTP_GET, []()
                  { server.send(200, "application/json", "{\"status\":\"ok\"}"); });

        server.on("/api/device", HTTP_GET, []()
                  {
            const String id = DeviceIdentity::getId();
            if (id.isEmpty()) {
                server.send(503, "application/json", "{\"error\":\"Device ID not initialized\"}");
                return;
            }

            JsonDocument response;
            response["device_id"] = id;

            String json;
            serializeJson(response, json);
            server.send(200, "application/json", json); });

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
            config.deviceToken = document["device"]["token"].as<String>();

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
