# Frigus

Frigus es un firmware IoT abierto para monitoreo ambiental con dispositivos ESP8266 NodeMCU. Aprovisiona Wi-Fi con WiFiManager y publica telemetría JSON retenida en MQTT.

Incluye dos perfiles de compilación:

- **camera**: temperatura/humedad de aire con DHT11 y termistor NTC, para cámaras frigoríficas.
- **outdoor**: temperatura/presión con BMP180/BMP085 y sensor de lluvia analógico.

English version: [README.md](README.md).

> **Estado:** reconstruido a partir de prototipos usados anteriormente. El código es reproducible, pero cada instalación debe validarse con sus sensores y cableado reales.

## Inicio rápido

1. Instalá [PlatformIO](https://platformio.org/).
2. Copiá `include/secrets.example.h` como `include/secrets.h` y configurá credenciales MQTT e identidad del nodo.
3. Conectá el perfil elegido como indica [docs/HARDWARE.md](docs/HARDWARE.md).
4. Compilá y cargá:

```bash
pio run -e camera -t upload
pio run -e outdoor -t upload
```

El proyecto publica en `frigus/<sitio>/<dispositivo>/<métrica>`. Consultá [docs/MQTT.md](docs/MQTT.md).

## Seguridad

No guardes `secrets.h` en Git. Usá una credencial MQTT diferente por instalación y una contraseña OTA antes de exponer un nodo en una red compartida.

## Licencia

Distribuido bajo la [licencia MIT](LICENSE).
