# Frigus

Frigus is open IoT telemetry firmware for environmental monitoring with ESP8266 NodeMCU devices. It provisions Wi-Fi with WiFiManager and publishes retained JSON telemetry to MQTT.

It provides two build profiles:

- **camera**: DHT11 air temperature/humidity and an NTC thermistor, for refrigerated chambers.
- **outdoor**: BMP180/BMP085 temperature/pressure and an analog rain sensor.

Spanish version: [README.es.md](README.es.md).

> **Status:** rebuilt from earlier field prototypes. The source is reproducible, but every deployment must be validated with its actual sensors and wiring.

## Quick start

1. Install [PlatformIO](https://platformio.org/).
2. Copy `include/secrets.example.h` to `include/secrets.h` and configure MQTT credentials and node identity.
3. Wire the selected profile as described in [docs/HARDWARE.md](docs/HARDWARE.md).
4. Build and upload:

```bash
pio run -e camera -t upload
pio run -e outdoor -t upload
```

The project publishes to `frigus/<site>/<device>/<metric>`. See [docs/MQTT.md](docs/MQTT.md).

## Security

Never commit `secrets.h`. Use a unique MQTT credential for each deployment and set an OTA password before exposing a node on a shared network.

## License

Distributed under the [MIT License](LICENSE).
