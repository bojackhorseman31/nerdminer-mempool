# NerdMiner Mempool

A fork of [BitMaker-hub/NerdMiner_v2](https://github.com/BitMaker-hub/NerdMiner_v2) (MIT licence) for the **LilyGO T-Display S3**, with screens inspired by [mempool.space](https://mempool.space). It is still a "lottery" Bitcoin solo miner: the odds of finding a block are astronomically low. Think of it as a learning project and a live Bitcoin network dashboard for your desk.

## Screens

Screens rotate automatically every 20 s (the top button jumps to the next one). All of them share the same header: BTC price and local time.

<table>
  <tr>
    <td width="50%" valign="top"><img src="docs/screens/1-mempool.png" width="100%" alt="1. Mempool"><br><b>1. Mempool</b> – pending blocks (coloured by fee rate) and recently mined blocks, plus your hashrate and best share vs the network</td>
    <td width="50%" valign="top"><img src="docs/screens/2-pools.png" width="100%" alt="2. Pools"><br><b>2. Pools</b> – blocks found per mining pool over the last week</td>
  </tr>
  <tr>
    <td width="50%" valign="top"><img src="docs/screens/3-hashrate.png" width="100%" alt="3. Hashrate &amp; difficulty"><br><b>3. Hashrate &amp; difficulty</b> – 1-year chart (14-day moving average + difficulty steps)</td>
    <td width="50%" valign="top"><img src="docs/screens/4-lightning.png" width="100%" alt="4. Lightning"><br><b>4. Lightning</b> – nodes per country, capacity, nodes, channels and average fee rate</td>
  </tr>
  <tr>
    <td width="50%" valign="top"><img src="docs/screens/5-summary.png" width="100%" alt="5. You vs the network"><br><b>5. You vs the network</b> – summary: your share of the network, block odds, expected time to a block, next difficulty adjustment…</td>
    <td width="50%"></td>
  </tr>
</table>

*Previews rendered with sample data; the device shows live data from the public mempool.space API.*

Data refresh: mempool every minute · pools every 30 min · chart and Lightning every hour.

## Installation

You need a **computer with Chrome or Edge** (flashing does not work from a phone) and a **USB-C data cable** (many cables are charge-only).

### 1. Download the firmware
Go to [**Releases**](../../releases/latest) and download `nerdminer-mempool-tdisplay-s3.bin`. It is published automatically on every change.

### 2. Put the board in download mode
With the board held so the **USB-C port is on the right**:
1. Unplug the USB cable.
2. Press and hold the **bottom button** (BOOT).
3. While holding it, plug the cable in; wait 1 s and release. The screen stays black – that is expected.

### 3. Flash it with esptool-js
1. Open <https://espressif.github.io/esptool-js/> and click **Connect**. Pick the port (*USB JTAG/serial debug unit*, *ESP32-S3*, `COMx` or `cu.usbmodem…`).
2. In the **Program** table:
   - **Flash Address:** `0x0` ⚠️ (the default `0x1000` is for the classic ESP32; the board will not boot with it).
   - **File:** `nerdminer-mempool-tdisplay-s3.bin`.
   - Flash Mode / Frequency / Size: **keep**. *Erase all*: unchecked.
3. Click **Program**. It must finish with `Hash of data verified.` and `Hard resetting via RTS pin...`.
4. Click **Disconnect**, then press **RST** (side button) or unplug and replug the USB cable.

> If "Connect" does not find the board: repeat step 2, try another cable, plug it straight into the computer (no hub) and close Arduino IDE or any other serial monitor.
> If it hangs on "Writing at…": Disconnect, set the baud rate to **115200** and try again.
> You do not need **Erase Flash** to update. Only use it if something goes wrong (black screen, boot loop): it also wipes the saved settings and your best-share record. Afterwards, flash again at `0x0`.

### 4. Configure the miner
On first boot (or after erasing the flash) the board creates a Wi-Fi network called **NerdMinerAP**:
1. Join it from your phone (password `MineYourCoins`). If the portal does not open by itself, browse to **http://192.168.4.1**.
2. Fill in:
   - Your home Wi-Fi.
   - Pool: `public-pool.io` or `pool.nerdminers.org`, port **3333**.
   - Your BTC address (if you ever hit a block, the reward goes there).
   - Time zone offset from UTC, e.g. **4** for Dubai or **1** for Spain (the "best share today" resets at your local midnight).
3. Save. Mining starts within 1–2 minutes; mempool data takes a little longer to show up the first time.

## Buttons and reset
With the **USB-C port on the right**:

| Action | Top button | Bottom button |
|---|---|---|
| Click | Next screen | Screen off / on |
| Double click | – | Rotate the screen |
| Hold **5 s** while running | **Wipes the settings** and starts NerdMinerAP again | – |
| Hold **while plugging in** the USB | **Configuration mode** (NerdMinerAP) keeping current settings | **Download mode** for flashing |

To update to a new version, repeat steps 1–3 (no Erase Flash): your settings are kept.

## For developers
- PlatformIO environment: `NerdminerV2` (`pio run -e NerdminerV2`). GitHub Actions builds it on every push and publishes the `latest` release.
- Screens: `src/drivers/displays/tDisplayDriver.cpp` (list `tDisplayCyclicScreens`); data: `src/monitor.cpp`. The original NerdMiner screens are still in the code, just out of the rotation.
- Rotation time: `-D AUTO_ROTATE_SCREENS_SEC=20` in `platformio.ini` (0 = no auto-rotation).
- The Lightning map places nodes at each country's centre (the API gives nodes per country); the lines between countries are decorative.
- Sync with upstream: `git remote add upstream https://github.com/BitMaker-hub/NerdMiner_v2 && git fetch upstream && git merge upstream/master`.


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
