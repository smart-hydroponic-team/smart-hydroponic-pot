## Local configuration

The project requires a local `secrets.ini` file containing credentials used by the Wi-Fi provisioning access point.

### Setup

1. Copy `secrets.example.ini` and rename the copy to `secrets.ini`.
2. Open `secrets.ini`.
3. Configure the following variables:

| Variable | Description |
|---|---|
| `AP_SSID` | Name of the Wi-Fi network broadcast by the device during provisioning |
| `AP_PASSWORD` | Password required to connect to the provisioning network. Must contain at least **8 characters** (WPA2 requirement). |

**Important:** The access point password must be at least 8 characters long. Shorter passwords will prevent the access point from starting.

---

## HTTP Endpoints

The firmware exposes a local HTTP provisioning server (`ProvisioningServer` on port `80` in AP/AP+STA mode) and sends data to an external backend (`BackendHttp` over HTTPS).

### Local Provisioning Endpoints (`ProvisioningServer`)

#### `GET /api/health`
Checks whether the local provisioning HTTP server is running.

- **Response (`200 OK`):**
  ```json
  {
    "status": "ok"
  }
  ```

#### `GET /api/device`
Returns the unique device identifier (`device_id`) stored in `LittleFS`.

- **Responses:**
  - `200 OK`:
    ```json
    {
      "device_id": "<device-id>"
    }
    ```
  - `503 Service Unavailable` — `{"error":"Device ID not initialized"}`

#### `POST /api/provision`
Receives Wi-Fi credentials and the backend-issued device authentication token, validates non-empty fields via `ProvisioningValidator`, and saves them via `ProvisioningManager`.

- **Request body (`application/json`):**
  ```json
  {
    "wifi": {
      "ssid": "HomeWiFi",
      "password": "secret-wifi-password"
    },
    "device": {
      "token": "device-secret-token"
    }
  }
  ```
- **Responses:**
  - `200 OK` — `{"status":"received"}`
  - `400 Bad Request` — `{"error":"Invalid JSON"}` or `{"error":"Missing or empty fields"}`
  - `500 Internal Server Error` — `{"error":"Failed to save configuration"}`

---

### Backend Ingestion Endpoints (`BackendHttp`)

Requests sent by `BackendHttp` require `baseUrl`, `deviceId`, and `deviceToken` configured via `BackendHttp::begin(...)`, and include the following headers:

| Header | Description |
|---|---|
| `Content-Type` | `application/json` |
| `X-Device-Id` | Device identifier (`deviceId`) |
| `X-Device-Secret` | Device authentication token (`deviceToken`) |

#### `POST /api/v1/ingest/telemetry`
Sends current sensor readings and actuator states from the planter to the backend.

- **Request body (`application/json`):**
  ```json
  {
    "device_id": "<device-id>",
    "sensors": {
      "light_lux": [100.0, 120.0, 95.0, 110.0],
      "water_level_pct": 75.0,
      "salinity_ppm": 450.0,
      "temp_c": 22.5,
      "humidity_pct": 55.0
    },
    "actuators": {
      "stepper_angle_deg": 90,
      "leds_brightness": [128, 128, 64, 0]
    }
  }
  ```

#### `POST /api/v1/ingest/commands/{commandId}/ack`
Reports execution status and updated actuator state for a processed command (`{commandId}`).

- **Request body (`application/json`):**
  ```json
  {
    "command_id": "<command-id>",
    "status": "completed",
    "actuators": {
      "stepper_angle_deg": 90,
      "leds_brightness": [128, 128, 64, 0]
    }
  }
  ```
