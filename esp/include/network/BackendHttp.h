#pragma once

#include <Arduino.h>

namespace BackendHttp
{
    struct TelemetryPayload
    {
        float lightLux[4];
        float waterLevelPct;
        float salinityPpm;
        float tempC;
        float humidityPct;
        int stepperAngleDeg;
        int ledsBrightness[4];
    };

    struct HttpResponse
    {
        int statusCode;
        String body;
    };

    void begin(const String& baseUrl, const String& deviceId, const String& deviceToken);
    HttpResponse postTelemetry(const TelemetryPayload& payload);
    HttpResponse postCommandAck(const String& commandId, const String& status, int stepperAngleDeg, const int ledsBrightness[4]);
}
