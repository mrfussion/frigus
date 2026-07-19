# MQTT contract

Messages are retained below `frigus/<site>/<device>`.

| Suffix | Profile | Example |
|---|---|---|
| `availability` | all | `online` or `offline` |
| `status` | all | `{"uptime_seconds":3600,"wifi_rssi_dbm":-61}` |
| `air` | camera | `{"temperature_c":5.10,"humidity_percent":71.20}` |
| `thermistor` | camera | `{"temperature_c":4.25,"resistance_ohm":12750}` |
| `weather` | outdoor | `{"temperature_c":18.40,"pressure_hpa":1012.80}` |
| `rain` | outdoor | `{"raw":480,"wetness_percent":53}` |
