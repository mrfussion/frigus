# Hardware

Both profiles target an ESP8266 NodeMCU v2-compatible board.

| Profile | Connection | Pin | Notes |
|---|---|---:|---|
| camera | DHT11 data | D4 / GPIO2 | Add a pull-up if the module lacks one. |
| camera | NTC divider output | A0 | Default calculation uses a 12 kΩ series resistor; calibrate it. |
| outdoor | BMP180/BMP085 SDA | D2 / GPIO4 | I²C data. |
| outdoor | BMP180/BMP085 SCL | D1 / GPIO5 | I²C clock. |
| outdoor | Rain sensor analog output | A0 | Calibrate the wetness estimate for the sensor. |

Verify the analog-input voltage range of the actual NodeMCU board before connecting sensors.
