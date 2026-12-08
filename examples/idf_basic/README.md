# Pulsync IDF basic example

Native ESP-IDF project using the **same high-level API** as Arduino
(`Pulsync.setWiFi` / `begin` / `loop` / `enableAP`). Do not wire
`pulsync_wifi` / enroll / transport by hand.

## Build

```bash
cd examples/idf_basic
idf.py set-target esp32
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

Edit `main/main.cpp`: set your WiFi SSID/password and pairing code (`PUL-…`
from the portal).

## SoftAP + sketch HTTP

`enableAP` holds the shared SoftAP. This example serves plain HTTP on **port
8080**. Port **80** is reserved for the config captive portal — do not bind it
in your app, and do not call a second SoftAP API alongside Pulsync.
