# HTWatering

HTW Berlin, Naturwissenschaftlich-technisches Projektlabor, SoSe 2024

## Setup

PlatformIO, TTGO LoRa32 V2.1

Nach dem Klonen einmal `git submodule update --init --recursive` ausführen.

`src/credentials.example.hpp` nach `src/credentials.hpp` kopieren und
`DEV_EUI`, `JOIN_EUI` und `APP_KEY` aus der TTN-Konsole eintragen (Hex ohne Leerzeichen).

```sh
pio run
pio run -t upload
```
