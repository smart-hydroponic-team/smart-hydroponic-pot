#include "network/BackendHttp.h"

#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

namespace BackendHttp
{
    namespace
    {
        String baseUrl;
        String deviceId;
        String deviceToken;

        HttpResponse sendJsonPost(const String& path, const String& payload)
        {
            HttpResponse response{-1, ""};

            if (baseUrl.isEmpty() || deviceId.isEmpty() || deviceToken.isEmpty())
            {
                return response;
            }

            WiFiClientSecure client;
            client.setInsecure();

            HTTPClient http;
            String url = baseUrl + path;

            if (!http.begin(client, url))
            {
                return response;
            }

            http.addHeader("Content-Type", "application/json");
            http.addHeader("X-Device-Id", deviceId);
            http.addHeader("X-Device-Secret", deviceToken);

            response.statusCode = http.POST(payload);
            if (response.statusCode > 0)
            {
                response.body = http.getString();
            }

            http.end();
            return response;
        }
    }

    void begin(const String& url, const String& id, const String& token)
    {
        baseUrl = url;
        deviceId = id;
        deviceToken = token;

        while (baseUrl.endsWith("/"))
        {
            baseUrl.remove(baseUrl.length() - 1);
        }
    }

    HttpResponse postTelemetry(const TelemetryPayload& payload)
    {
        JsonDocument doc;
        doc["device_id"] = deviceId;

        JsonArray lights = doc["sensors"]["light_lux"].to<JsonArray>();
        for (int i = 0; i < 4; ++i)
        {
            lights.add(payload.lightLux[i]);
        }

        doc["sensors"]["water_level_pct"] = payload.waterLevelPct;
        doc["sensors"]["salinity_ppm"] = payload.salinityPpm;
        doc["sensors"]["temp_c"] = payload.tempC;
        doc["sensors"]["humidity_pct"] = payload.humidityPct;

        doc["actuators"]["stepper_angle_deg"] = payload.stepperAngleDeg;

        JsonArray leds = doc["actuators"]["leds_brightness"].to<JsonArray>();
        for (int i = 0; i < 4; ++i)
        {
            leds.add(payload.ledsBrightness[i]);
        }

        String json;
        serializeJson(doc, json);

        return sendJsonPost("/api/v1/ingest/telemetry", json);
    }

    HttpResponse postCommandAck(
        const String& commandId,
        const String& status,
        int stepperAngleDeg,
        const int ledsBrightness[4])
    {
        JsonDocument doc;
        doc["command_id"] = commandId;
        doc["status"] = status;
        doc["actuators"]["stepper_angle_deg"] = stepperAngleDeg;

        JsonArray leds = doc["actuators"]["leds_brightness"].to<JsonArray>();
        for (int i = 0; i < 4; ++i)
        {
            leds.add(ledsBrightness[i]);
        }

        String json;
        serializeJson(doc, json);

        return sendJsonPost("/api/v1/ingest/commands/" + commandId + "/ack", json);
    }
}
