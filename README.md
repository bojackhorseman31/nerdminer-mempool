# NerdMiner Mempool

Fork de [BitMaker-hub/NerdMiner_v2](https://github.com/BitMaker-hub/NerdMiner_v2) (licencia MIT) para la **LilyGO T-Display S3**, con pantallas inspiradas en [mempool.space](https://mempool.space). Sigue siendo un minero solo de Bitcoin "de lotería": las probabilidades de encontrar un bloque son astronómicamente bajas, es un proyecto para aprender y para tener un panel de la red en la mesa.

## Pantallas

Rotan solas cada 20 s (el botón de arriba pasa a la siguiente). Todas comparten cabecera: precio de BTC y hora.

| | |
|---|---|
| ![Mempool](docs/screens/1-mempool.png) **1. Mempool** – bloques pendientes (color por comisión) y minados, tu hashrate y mejor share frente a la red | ![Pools](docs/screens/2-pools.png) **2. Pools** – bloques por pool en la última semana |
| ![Hashrate](docs/screens/3-hashrate.png) **3. Hashrate y dificultad** – gráfica de 1 año (media de 14 días + escalones de dificultad) | ![Lightning](docs/screens/4-lightning.png) **4. Lightning** – nodos por país, capacidad, nodos, canales y comisión media |
| ![Summary](docs/screens/5-summary.png) **5. You vs the network** – resumen: tu parte de la red, probabilidad de bloque, tiempo esperado, próximo ajuste… | |

*Imágenes generadas con datos de ejemplo; en la placa se ven los datos reales de la API pública de mempool.space.*

Refresco de datos: mempool cada 1 min · pools cada 30 min · gráfica y Lightning cada hora.

## Instalación

Necesitas un **ordenador con Chrome o Edge** (desde el móvil no se puede flashear) y un **cable USB-C de datos** (muchos cables solo cargan).

### 1. Descarga el firmware
En la sección [**Releases**](../../releases/latest) descarga `nerdminer-mempool-tdisplay-s3.bin`. Se publica automáticamente con cada cambio.

### 2. Pon la placa en modo descarga
Con la placa colocada con el **USB-C a la derecha**:
1. Desconecta el USB.
2. Mantén pulsado el **botón de abajo** (BOOT).
3. Sin soltarlo, conecta el cable; espera 1 s y suelta. La pantalla se queda en negro: es normal.

### 3. Flashea con esptool-js
1. Abre <https://espressif.github.io/esptool-js/> y pulsa **Connect**. Elige el puerto (*USB JTAG/serial debug unit*, *ESP32-S3*, `COMx` o `cu.usbmodem…`).
2. En la tabla **Program**:
   - **Flash Address:** `0x0` ⚠️ (por defecto pone `0x1000`, que es para el ESP32 clásico; con eso no arranca).
   - **File:** `nerdminer-mempool-tdisplay-s3.bin`.
   - Flash Mode / Frequency / Size: **keep**. *Erase all*: sin marcar.
3. Pulsa **Program**. Debe terminar con `Hash of data verified.` y `Hard resetting via RTS pin...`.
4. Pulsa **Disconnect** y luego **RST** (botón lateral), o desconecta y vuelve a conectar el USB.

> Si "Connect" no detecta la placa: repite el paso 2, prueba otro cable, conéctala directamente al PC (sin hub) y cierra Arduino IDE u otros monitores serie.
> Si se queda colgado en "Writing at…": Disconnect, cambia el baudrate a **115200** y vuelve a intentarlo.
> El botón **Erase Flash** no hace falta para actualizar. Úsalo solo si algo va mal (pantalla en negro, reinicios en bucle): borra también la configuración guardada y el récord de mejor share; después flashea de nuevo en `0x0`.

### 4. Configura el minero
Tras el primer arranque (o tras borrar la flash) la placa crea la Wi-Fi **NerdMinerAP**:
1. Conéctate desde el móvil (contraseña `MineYourCoins`). Si el portal no se abre solo, entra en **http://192.168.4.1**.
2. Rellena:
   - Tu Wi-Fi de casa.
   - Pool: `public-pool.io` o `pool.nerdminers.org`, puerto **3333**.
   - Tu dirección BTC (si algún día encontrara un bloque, el premio va ahí).
   - Zona horaria: por ejemplo **4** para Dubái o **1** para España (el "mejor share de hoy" se reinicia a tu medianoche).
3. Guarda. En 1–2 minutos empieza a minar; los datos de mempool tardan un poco más en aparecer la primera vez.

## Botones y reseteo
Con el **USB-C a la derecha**:

| Acción | Botón de arriba | Botón de abajo |
|---|---|---|
| Clic | Siguiente pantalla | Apagar / encender pantalla |
| Doble clic | – | Girar la pantalla |
| Mantener **5 s** con la placa encendida | **Borra la configuración** y vuelve a crear NerdMinerAP | – |
| Mantener **mientras conectas** el USB | Entra en **modo configuración** (NerdMinerAP) conservando lo guardado | **Modo descarga** para flashear |

Para actualizar a una versión nueva repite los pasos 1–3 (sin Erase Flash): la configuración se conserva.

## Para desarrolladores
- Entorno PlatformIO: `NerdminerV2` (`pio run -e NerdminerV2`). GitHub Actions lo compila en cada push y publica la release `latest`.
- Pantallas: `src/drivers/displays/tDisplayDriver.cpp` (lista `tDisplayCyclicScreens`); datos: `src/monitor.cpp`. Las pantallas originales de NerdMiner siguen en el código, solo están fuera de la rotación.
- Tiempo de rotación: `-D AUTO_ROTATE_SCREENS_SEC=20` en `platformio.ini` (0 = sin rotación automática).
- El mapa de Lightning sitúa los nodos en el centro de cada país (la API da nodos por país); las líneas entre países son decorativas.
- Sincronizar con el original: `git remote add upstream https://github.com/BitMaker-hub/NerdMiner_v2 && git fetch upstream && git merge upstream/master`.


---

# NerdSoloMiner

**The NerdSoloMiner v2**

This is a **free and open source project** that let you try to reach a bitcoin block with a small piece of hardware.

The main aim of this project is to let you **learn more about minery** and to have a beautiful piece of hardware in your desktop.

Original project https://github.com/valerio-vaccaro/HAN

![image](images/bgNerdMinerV2.png)

## Requirements

- TTGO T-Display S3 or any supported boards (check Build tutorial 👇)
- 3D BOX [here](3d_files/)

### Project description

**ESP32 implementing Stratum protocol** to mine on solo pool. Pool can be changed but originally works with [public-pool.io](https://web.public-pool.io) (where Nerdminers are supported).

This project was initialy developed using ESP32-S3, but currently support other boards. It uses WifiManager to modify miner settings and save them to SPIFF.
The microMiner comes with several screens to monitor it's working procedure and also to show you network mining stats.
Currently includes:

- NerdMiner Screen > Mining data of Nerdminer
- ClockMiner Screen > Fashion style clock miner
- GlobalStats Screen > Global minery stats and relevant data

This miner is multicore and multithreads, both cores are used to mine and several threads are used to implementing stratum work and wifi stuff.
Every time an stratum job notification is received miner update its current work to not create stale shares.

**IMPORTANT** Miner is not seen by all standard pools due to its low share difficulty. You can check miner work remotely using specific pools specified down or seeing logs via UART.

**_Current project is still in developement and more features will be added_**

## Build Tutorial

### Hardware requirements

- LILYGO T-Display S3 (original one) or any other supported boards
- 3D BOX [here](3d_files/)

#### Current Supported Boards

- LILYGO T-Display S3 ([Aliexpress link\*](https://s.click.aliexpress.com/e/_Ddy7739))
- ESP32-WROOM-32, ESP32-Devkit1.. ([Aliexpress link\*](https://s.click.aliexpress.com/e/_DCzlUiX))
- LILYGO T-QT pro ([Aliexpress link\*](https://s.click.aliexpress.com/e/_DBQIr43))
- LILYGO T-Display 1.14 ([Aliexpress link\*](https://s.click.aliexpress.com/e/_DEqGvSJ))
- LILYGO T-Display S3 AMOLED ([Aliexpress link\*](https://s.click.aliexpress.com/e/_DmOIK6j))
- LILYGO T-Display S3 AMOLED Touch ([Board Info](https://www.lilygo.cc/products/t-display-s3-amoled?variant=43532279939253))
- LILYGO T-Dongle S3 ([Aliexpress link\*](https://s.click.aliexpress.com/e/_DmQCPyj))
- ESP32-2432S028R 2,8" ([Aliexpress link\*](https://s.click.aliexpress.com/e/_DdXkvLv) / Dev support: @nitroxgas / ⚡jadeddonald78@walletofsatoshi.com)
- ESP32-cam ([Board Info](https://lastminuteengineers.com/getting-started-with-esp32-cam/) / Dev support: @elmo128)
- M5-StampS3 ([Aliexpress link\*](https://s.click.aliexpress.com/e/_DevABY3) / Dev support: @gyengus)
- Wemos Lolin S3 Mini ([Board Info](https://docs.platformio.org/en/latest/boards/espressif32/lolin_s3_mini.html))
- Wemos Lolin S2 Mini ([Board Info](https://docs.platformio.org/en/latest/boards/espressif32/lolin_s2_mini.html))
- Weact S3 Mini ([Board Info](https://github.com/WeActStudio/WeActStudio.ESP32S3-MINI))
- Weact ESP32-D0WD-V3 ([Board Info](https://github.com/WeActStudio/WeActStudio.ESP32CoreBoard))
- ESP32-S3 Devkit ([Board Info](https://docs.platformio.org/en/latest/boards/espressif32/esp32-s3-devkitm-1.html))
- ESP32-C3 Devkit ([Board Info](https://docs.platformio.org/en/latest/boards/espressif32/esp32-c3-devkitm-1.html))
- ESP32-C3 Super Mini ([Board Info](https://docs.platformio.org/en/latest/boards/espressif32/seeed_xiao_esp32c3.html))
- Waveshare ESP32-S3-GEEK ([Board Info](https://www.waveshare.com/wiki/ESP32-S3-GEEK))
- LILYGO T-HMI ([Aliexpress link\*](https://s.click.aliexpress.com/e/_oFII4s2)) / Dev support: @cosmicpsyop
- ESP32-C3 0.42 Inch OLED ([Aliexpress link\*](https://s.click.aliexpress.com/e/_oDmT4Id) / Dev support: @mrthiti / ⚡ wallet@thiti.dev)
- ESP32-S3 0.42 Inch OLED ([Aliexpress link\*](https://s.click.aliexpress.com/e/_oFIMUoh) / Dev support: @mrthiti / ⚡ wallet@thiti.dev)

\*Affiliate links

### Flash firmware

#### microMiners Flashtool [Recommended]

Easyiest way to flash firmware. Build your own miner using the folowing firwmare flash tool:

1. Get a TTGO T-display S3 or any other supported board
1. Go to NM2 flasher online: https://flasher.bitronics.store/ (recommend via Google Chrome incognito mode)

#### Standard tool

Create your own miner using the online firwmare flash tool **ESPtool** and one of the **binary files** that you will find in the `bin` folder.
If you want you can compile the entire project using Arduino, PlatformIO or Expressif IDF.

1. Get a TTGO T-display S3 or any supported board
1. Download this repository
1. Go to ESPtool online: https://espressif.github.io/esptool-js/
1. Load the firmware with the binary from one of the sub-folders of `bin` corresponding to your board.
1. Plug your board and select each file from the sub-folder (`.bin` files).

### Update firmware

Update NerdMiner firmware following same flashing steps but only using the file 0x10000_firmware.bin.

#### Build troubleshooting

1. Online [ESP Tool](https://espressif.github.io/esptool-js/) works with chrome, chromium, brave
1. ESPtool recommendations: use 115200bps
1. Build errors > If during firmware download upload stops, it's recommended to enter the board in boot mode. Unplug cable, hold right bottom button and then plug cable. Try programming
1. In extreme case you can "Erase all flash" on ESPtool to clean all current configuration before uploading firmware. There has been cases that experimented Wifi failures until this was made.
1. In case of ESP32-WROOM Boards, could be necessary to put your board on boot mode. Hold boot button, press reset button and then program.

## NerdMiner configuration

After programming, you will only need to setup your Wifi and BTC address.

Note: when BTC address of your selected wallet is not provided, mining will not be started.

#### Wifi Accesspoint


1. Connect to NerdMinerAP
   - AP: NerdMinerAP
   - PASS: MineYourCoins
1. Set up your Wifi Network
1. Add your BTC address
1. Change the password if needed

   - If you are using public-pool.io and you want to set a custom name to your worker you can append a string with format _.yourworkername_ to the address


#### SD card (if available)

1. Format a SD card using Fat32.
1. Create a file named "config.json" in your card's root, containing the the following structure. Adjust the settings to your needs:
```
{
  "SSID": "myWifiSSID",
  "WifiPW": "myWifiPassword",
  "PoolUrl": "public-pool.io",
  "PoolPort": 3333,
  "PoolPassword": "x",
  "BtcWallet": "walletID",
  "Timezone": 2,
  "SaveStats": false
}
```

1. Insert the SD card.
1. Hold down the "reset configurations" button as described below to reset the configurations and/or boot without settings in your nvmemory.
1. Power down to remove the SD card. It is not needed for mining.

#### Pool selection

Recommended low difficulty share pools:

| Pool URL          | Port  | Web URL                    | Status                                                             |
| ----------------- | ----- | -------------------------- | ------------------------------------------------------------------ |
| public-pool.io    | 3333 | https://web.public-pool.io | Open Source Solo Bitcoin Mining Pool supporting open source miners |
| pool.nerdminers.org    | 3333  | https://nerdminers.org     | The official Nerdminer pool site - Mantained by @golden-guy |
| pool.nerdminer.io | 3333  | https://nerdminer.io       | Mantained by CHMEX                                                 |
| pool.pyblock.xyz  | 3333  | https://pool.pyblock.xyz/  | Mantained by curly60e                                              |
| pool.sethforprivacy.com  | 3333  | https://pool.sethforprivacy.com/  | Mantained by @sethforprivacy - public-pool fork      |
| pool.stompi.de  | 3333  | http://web.stompi.de  | Mantained by @odinstar - public-pool fork      |
|pool.solomining.de| 3333  | https://pool.solomining.de/ | Mantained by https://x.com/solo_mining |

Other standard pools not compatible with low difficulty share:

| Pool URL                 | Port | Web URL                                   |
| ------------------------ | ---- | ----------------------------------------- |
| solo.ckpool.org          | 3333 | https://solo.ckpool.org/                  |
| btc.zsolo.bid            | 6057 | https://zsolo.bid/en/btc-solo-mining-pool |
| eu.stratum.slushpool.com | 3333 | https://braiins.com/pool                  |

### Buttons

#### One button devices:

- One click > change screen.
- Double click > change screen orientation.
- Tripple click > turn the screen off and on again.
- Hold 5 seconds > **reset the configurations and reboot** your NerdMiner.

#### Two button devices:

With the USB-C port to the right:

**TOP BUTTON**

- One click > change screen.
- Hold 5 seconds > top right button to **reset the configurations and reboot** your NerdMiner.
- Hold and power up > enter **configuration mode** and edit current config via Wifi. You could change your settings or verify them.

**BOTTOM BUTTON**

- One Click > turn the screen off and on again
- Double click > change orientation (default is USB-C to the right)

#### Build video

[![Ver video aquí](https://img.youtube.com/vi/POUT2R_opDs/0.jpg)](https://youtu.be/POUT2R_opDs)

## Developers

### Project guidelines

- Current project was adapted to work with PlatformIO
- Current project works with ESP32-S3 and ESP32-wroom.
- Partition squeme should be build as huge app
- All libraries needed shown on platform.ini

### Job done

- [x] Move project to platformIO
- [x] Bug rectangle on screen when 1milion shares
- [x] Bug memory leaks
- [x] Bug Reboots when received JSON contains some null values
- [x] Implement midstate sha256
- [x] Bug Wificlient DNS unresolved on Wifi.h
- [x] Code refactoring
- [x] Add blockHeight to screen
- [x] Add clock to show current time
- [x] Add new screen with global mining stats
- [x] Add pool support for low difficulty miners
- [x] Add best difficulty on miner screen
- [x] Add suport to standard ESP32 dev-kit / ESP32-WROOM
- [x] Code changes to support adding multiple boards
- [x] Add support to TTGO T-display 1.14
- [x] Add support to Amoled

### In process

- [ ] Create a daisy chain protocol via UART or I2C to support ESP32 hashboards
- [ ] Create new screen like clockMiner but with BTC price
- [ ] Add support to control BM1397
- [ ] Add password field in web configuration form

### Donations/Project contributions

If you would like to contribute and help dev team with this project you can send a donation to the following LN address ⚡teamnerdminer@getalby.com⚡ or using one of the affiliate links above.

If you want to order a fully assembled Nerdminer you can contribute to my job at 🛒[bitronics.store](https://bitronics.store)🛒

Enjoy
