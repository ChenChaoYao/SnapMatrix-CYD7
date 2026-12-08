# SnapMatrix-CYD7 🚀

[English](#english) | [繁體中文](#繁體中文)

---

<a name="繁體中文"></a>
## 🇹🇼 繁體中文

### 📖 專案簡介
**SnapMatrix-CYD7** 是一套專為 **Sunton / CYD (Cheap Yellow Display)** 系列開發板（原生支援 **7.0 吋 ESP32-8048S070** 與 **5.0 吋 ESP32-8048S050** 800×480 RGB 電容觸控螢幕）設計的 3D 印表機智慧儀表板與虛擬 LED 點陣顯示系統。

透過 WebSocket 即時連接 **Moonraker / Klipper**（支援 Snapmaker U1、Ideaformer IR3 V2 及各類標準 Klipper 3D 印表機），將機器運作狀態、噴頭/熱床溫度、列印進度、剩餘時間、風扇轉速等數據以現代科技感 UI 與像素風 32x8 虛擬 LED 點陣動畫生動呈現。

更內建 **MicroLink (Tailscale v2) VPN 穿透技術**，支援直接透過 Tailscale 跨網段遠端監控，並支援 **Subnet Router（子網路由）** 直接穿透至家中區域網路內的印表機。

---

### 🎬 實機運作展示 (Live Demo)

<p align="center">
  <img src="docs/demo_preview.gif" alt="SnapMatrix CYD7 實機運行展示" width="620">
</p>

#### 📺 實機展示影片
- **完整操作與虛擬點陣動態展示 (38 秒)**：  
  https://github.com/ChenChaoYao/SnapMatrix-CYD7/raw/main/docs/VID_20260901_230604.mp4  
  *(備用連結：[點此直接開啟 / 下載 MP4 影片](docs/VID_20260901_230604.mp4))*

- **畫面切換與過渡動態展示 (短片)**：  
  https://github.com/ChenChaoYao/SnapMatrix-CYD7/raw/main/docs/VID_20260901_230657.mp4  
  *(備用連結：[點此直接開啟 / 下載 MP4 影片](docs/VID_20260901_230657.mp4))*

---

### ✨ 核心特色

1. **🎨 32x8 虛擬像素 LED 點陣引擎**
   - 模擬真實點陣 LED 視覺光暈（Glow Halo）、高光反射（Specular Highlight）與熄滅底色。
   - 差異化局部更新（Differential Rendering）技術，極致流暢且零閃爍。
   - 豐富的動態狀態動畫：
     - 🔥 **熱床加溫**：動態熱浪波紋效果
     - 🌡️ **噴頭加熱**：漸層加熱與熔融滴落動畫
     - 📐 **自動調平**：水平感應探針巡檢動態
     - 🌊 **流量校準**：擠出測試動態波浪
     - 🖨️ **列印中**：動態噴頭往復擺動與實體層層堆疊
     - 🎆 **列印完成**：40 顆粒子系統全彩煙火慶祝特效

2. **⚡ 即時 Moonraker / Klipper 遙測連線**
   - 使用輕量化 WebSocket 即時雙向通訊，延遲低於 50ms。
   - 自動解析 G-code 狀態、列印進度百分比、層高、剩餘時間（ETA）、耗材狀態與機器型號/韌體版本。

3. **🌐 MicroLink Tailscale VPN 遠端穿透 & Subnet Router 跨網段支援**
   - 內建輕量化 **MicroLink (Tailscale v2)** 與 **WireGuard lwIP** 網路堆疊，支援直接透過 Tailscale IP (`100.x.y.z`) 跨網段安全連線。
   - 支援 **Subnet Router（子網路由閘道）穿透**：即使印表機位在遠端家中的私有 LAN（如 `192.168.x.x`），填寫子網閘道即可直接路由連線，無需公網 IP、DDNS 或開 Port。
   - 支援 Auth Key 一鍵入網與動態裝置命名（如 `snapmatrix-cyd7` 與 `snapmatrix-cyd5`）。

4. **🖨️ 多印表機機型獨立設定檔 (Multi-Profile Isolation)**
   - Web 控制面板支援多機型切換（Snapmaker U1 / Ideaformer IR3 V2 等）。
   - 切換機型時前端即時動態導入該機型專屬的 IP 位址、Tailscale 開關、Auth Key 與 Subnet 路由，並各自獨立持久化於 NVS，切換機型互不覆蓋。

5. **🔄 權威快照查詢與多機單調進度防抖 (Authoritative Sync)**
   - 連線建立時主動查詢 Moonraker 權威快照，解決多終端連線時的狀態延遲。
   - 進度單調防抖機制，保證列印進度與層數平滑遞增不跳動，確保多台 CYD 螢幕或 Web 端即時完全同步。

6. **⛅ 即時天氣與 NTP 數位時鐘**
   - 整合 Open-Meteo API，自動同步所在地即時氣溫、濕度與天氣狀態（晴天、多雲、雨天、打雷、降雪等專屬像素圖示）。
   - 待機與休眠時自動切換為高質感大字體 24 小時制 NTP 時鐘與即時天氣儀表。

7. **👆 GT911 電容式觸控與智慧節能**
   - **單擊觸控**：隨時一鍵在「工作儀表板」與「待機休眠模式」之間切換。
   - **自動休眠**：可自訂閒置時間（預設 10 分鐘，0 為不休眠）自動進入待機。
   - **智慧調光**：休眠滿 1 分鐘後自動將螢幕背光降至 30%，喚醒時瞬間恢復 100% 亮度。

8. **📱 現代化 Web 控制台與 ElegantOTA**
   - 支援 **WiFiManager** 熱點配網（熱點名稱：`SnapMatrix-CYD7-Setup`），手機連線即可設定 Wi-Fi 與印表機 IP。
   - 內建 Glassmorphism 毛玻璃質感的 Web 管理介面（Port 80）。
   - 支援 **ElegantOTA** 瀏覽器無線韌體更新（`/update`），無需插線即可空中升級。

9. **🖥️ Snapmaker U1 原生螢幕鏡像與遠端觸控（v1.4.0 新增）**
   - 整合 U1 螢幕串流鏡像與 GT911 電容觸控回傳（需 U1 擴充韌體開啟 `remote_screen`），透過儀表板右上角 **`U1螢幕`** 按鈕或 Web 面板 `/api/mirror` 一鍵切換，左側邊緣 **`<< 返回`** 觸控條即可回到儀表板。
   - 採用統一標準 RGB565 色彩管線、PSRAM 動態 PNG 解碼配置與精簡 16px 固定介面繁中字型（`SubsetFonts`，24px 粗體保留完整繁中字集以支援任意動態檔名），節省超過 570 KB Flash 與 50 KB 內部 SRAM。

---

### 🖥️ Web 控制面板介面 (Web UI)

裝置連上區域網路後，在瀏覽器輸入裝置的 IP 位址（例如 `http://192.168.1.150`），即可進入深色毛玻璃質感的控制面板：

<p align="center">
  <img src="docs/web_ui_dashboard.svg" alt="SnapMatrix Web Dashboard UI" width="520">
</p>

- **即時狀態看板**：即時顯示目前裝置 IP、印表機連線狀態、韌體版本（v1.4.1）、自動辨識之印表機型號與 ROM 版本、當前氣溫天氣狀況，以及 Tailscale 連線狀態。
- **支援印表機機型 (Profile)**：
  - **Snapmaker U1**：完整支援 4 耗材槽（T1~T4 色塊狀態、載入/卸載）、腔溫監測、熱床調平點進度（Bed Mesh）、印表機狀態代碼。
  - **Ideaformer IR3 V2**：專為傳送帶（Belt）印表機與標準 Klipper 定製，自動從 Metadata 計算總層數與進度（告別 0/0）、即時主機溫度、速度與流量倍率，以及單耗材名稱與累計使用米數。
- **Tailscale VPN 遠端穿透設定**：
  - 一鍵勾選啟用 Tailscale VPN。
  - 填寫 Tailscale Auth Key (`tskey-auth-...`)。
  - 自訂 Tailnet 裝置名稱（預設 `snapmatrix-cyd7` / `snapmatrix-cyd5`）。
  - 可選填子網路由閘道 IP（Subnet Router，例如 `100.64.121.55`），打通外部連回家中區域網路。
- **動態參數設定**：可線上即時切換印表機機型 Profile、變更 Moonraker IP 位址與螢幕自動休眠時間，點擊儲存即可熱套用重新連線。
- **OTA 無線韌體更新**：點擊「開啟 OTA 韌體無線更新」可進入 `/update` 頁面，免插傳輸線即可直接瀏覽器空中升級。

---

### 🛠️ 支援硬體規格

本專案原生支援 **Sunton / CYD (Cheap Yellow Display)** 兩款主流 800×480 RGB 觸控螢幕開發板，UI 佈局與像素比例 100% 完美共用：

| 項目 | 7.0 吋版本 (預設) | 5.0 吋版本 |
| :--- | :--- | :--- |
| **開發板型號** | **ESP32-8048S070** | **ESP32-8048S050** |
| **PlatformIO 環境** | `esp32-s3-cyd7` | `esp32-s3-cyd5` / `esp32-s3-cyd5-usb` |
| **主控晶片** | ESP32-S3-WROOM-1 (Dual-Core 240MHz) | ESP32-S3-WROOM-1 (Dual-Core 240MHz) |
| **螢幕解析度** | 7.0 吋 800×480 16-bit RGB 介面 LCD | 5.0 吋 800×480 16-bit RGB 介面 LCD |
| **觸控面板** | GT911 I2C 電容式觸控 | GT911 I2C 電容式觸控 |
| **記憶體配置** | 16MB Flash (QIO) + 8MB PSRAM (OPI) | 16MB Flash (QIO) + 8MB PSRAM (OPI) |
| **顯示驅動庫** | [LovyanGFX](https://github.com/lovyan03/LovyanGFX) (硬體 RGB DMA 加速) | [LovyanGFX](https://github.com/lovyan03/LovyanGFX) (硬體 RGB DMA 加速) |
| **通訊協議** | WebSocket, HTTP REST, NTP (UDP), MicroLink/WireGuard (VPN) | WebSocket, HTTP REST, NTP (UDP), MicroLink/WireGuard (VPN) |

---

### 🚀 快速開始

#### 1. 安裝環境
- 安裝 [Visual Studio Code](https://code.visualstudio.com/)
- 安裝 [PlatformIO IDE](https://platformio.org/) 延伸模組

#### 2. 下載與編譯
```bash
# 複製專案
git clone https://github.com/ChenChaoYao/SnapMatrix-CYD7.git
cd SnapMatrix-CYD7

# 依您的硬體型號選擇編譯與燒錄：
# ─── 7.0 吋 (ESP32-8048S070) 無線 OTA 燒錄 ───
pio run -e esp32-s3-cyd7 -t upload

# ─── 5.0 吋 (ESP32-8048S050) 無線 OTA 燒錄 ───
pio run -e esp32-s3-cyd5 -t upload

# ─── 5.0 吋 有線 USB 傳輸線燒錄 ───
pio run -e esp32-s3-cyd5-usb -t upload --upload-port /dev/ttyUSB0

# 開啟 Serial 監控視窗 (115200 baud)
pio device monitor
```

#### 3. 初始配網
1. 開機後若未連接 Wi-Fi，裝置會啟動名為 **`SnapMatrix-CYD7-Setup`** 的 Wi-Fi 熱點。
2. 使用手機或電腦連線至該熱點，瀏覽器將自動彈出設定網頁（或手動開啟 `192.168.4.1`）。
3. 選擇家中 Wi-Fi 並輸入密碼，填入 Moonraker 印表機的 IP 位址後儲存重啟。

#### 4. 網頁管理與 OTA 更新
- 在同一區域網路下的瀏覽器輸入裝置 IP（如 `http://192.168.1.50`）進入控制面板。
- 前往 `http://<裝置IP>/update` 即可上傳 `.bin` 韌體進行無線 OTA 更新。

---

<br>

---

<a name="english"></a>
## 🌐 English

### 📖 Introduction
**SnapMatrix-CYD7** is a smart 3D printer telemetry dashboard and virtual LED matrix display built for the **Sunton / CYD (Cheap Yellow Display)** family (natively supporting both **7.0" ESP32-8048S070** and **5.0" ESP32-8048S050** 800×480 RGB capacitive touch screens).

By connecting directly to **Moonraker / Klipper** (supporting Snapmaker U1, Ideaformer IR3 V2, and all standard Klipper-powered 3D printers) via low-latency WebSockets, it visualizes real-time print telemetry, nozzle/bed temperatures, progress, ETA, fan speeds, and dynamic 32x8 pixel-art LED animations on a sleek sci-fi dashboard.

It also features built-in **MicroLink (Tailscale v2) VPN tunneling**, enabling secure remote monitoring over Tailscale mesh networks and **Subnet Router** traversal to reach printers hosted on remote private LANs.

---

### 🎬 Live Demo

<p align="center">
  <img src="docs/demo_preview.gif" alt="SnapMatrix CYD7 Live Demo Preview" width="620">
</p>

#### 📺 Video Walkthroughs
- **Full Operational & Virtual Matrix Demo (38s)**:  
  https://github.com/ChenChaoYao/SnapMatrix-CYD7/raw/main/docs/VID_20260901_230604.mp4  
  *(Direct link: [Watch / Download MP4](docs/VID_20260901_230604.mp4))*

- **UI Transition & Touch Response Demo**:  
  https://github.com/ChenChaoYao/SnapMatrix-CYD7/raw/main/docs/VID_20260901_230657.mp4  
  *(Direct link: [Watch / Download MP4](docs/VID_20260901_230657.mp4))*

---

### ✨ Key Features

1. **🎨 32x8 Virtual Pixel Art LED Matrix Engine**
   - High-fidelity LED simulation featuring outer glow halos, specular center highlights, and realistic unlit LED wells.
   - Flicker-free differential rendering engine powered by LovyanGFX RGB DMA.
   - Dynamic pixel-art status animations:
     - 🔥 **Bed Heating**: Rising thermal wave simulation
     - 🌡️ **Nozzle Heating**: Thermal gradient & dripping molten filament
     - 📐 **Auto Bed Leveling**: Animated sweeping bed probe
     - 🌊 **Flow Calibration**: Dynamic extruded extrusion wave
     - 🖨️ **Printing**: Real-time oscillating printhead with layer accumulation
     - 🎆 **Print Complete**: 40-particle physics-based full-color firework celebration

2. **⚡ Real-Time Moonraker / Klipper Integration**
   - Sub-50ms latency bidirectional WebSocket communication.
   - Live parsing of print progress, current/target temperatures, layer height, remaining time, filament runout status, and printer ROM/model info.

3. **🌐 MicroLink Tailscale VPN Remote Access & Subnet Router Traversal**
   - Embedded lightweight **MicroLink (Tailscale v2)** and **WireGuard lwIP** network stack for direct secure access via Tailscale IP (`100.x.y.z`).
   - **Subnet Router Traversal**: Reach Moonraker printers located on remote home LANs (`192.168.x.x`) via a Subnet Router gateway with zero port-forwarding or public IP required.
   - Easy 1-click device onboarding via Tailscale Auth Key and customizable Tailnet device names (`snapmatrix-cyd7` / `snapmatrix-cyd5`).

4. **🖨️ Multi-Printer Isolated Configuration Profiles**
   - Web management dashboard supports dynamic printer switching (Snapmaker U1, Ideaformer IR3 V2, etc.).
   - Switching profiles dynamically loads printer IP, Tailscale settings, Auth Key, and Subnet Router, stored independently in NVS without overwriting.

5. **🔄 Authoritative Snapshot Query & Monotonic Multi-Device Sync**
   - Actively queries Moonraker authoritative snapshots upon connection, eliminating telemetry lag across multiple clients.
   - Monotonic progress debounce filter prevents fluctuating progress numbers and ensures multiple CYD displays remain in lockstep.

6. **⛅ Open-Meteo Live Weather & NTP Digital Clock**
   - Synchronizes local weather conditions (temperature, humidity, condition icons for sunny, cloudy, rainy, stormy, snowy).
   - High-contrast 24-hour NTP clock with weather readout during standby/screensaver.

7. **👆 GT911 Capacitive Touch & Smart Power Management**
   - **One-Tap Touch Toggle**: Switch instantly between Active Telemetry Dashboard and Standby Clock.
   - **Auto Standby**: Configurable idle timeout (default: 10 mins, 0 to disable).
   - **Auto Dimming**: Automatically steps backlight down to 30% after 1 minute in standby; restores 100% immediately on touch or when a new print starts.

8. **📱 Modern Web Control Panel & ElegantOTA**
   - **WiFiManager Captive Portal** (`SnapMatrix-CYD7-Setup`) for zero-code initial Wi-Fi & Printer IP configuration.
   - Dark-themed Glassmorphism web management dashboard (Port 80).
   - Integrated **ElegantOTA** wireless firmware update portal (`/update`).

9. **🖥️ Snapmaker U1 Native Screen Mirror & Remote Touch (New in v1.4.0)**
   - Integrated live PNG screen mirroring (`/screen/snapshot`) and bidirectional GT911 touch control (`/screen/touch`) for Snapmaker U1 Extended Firmware (`remote_screen`). Switch via the top-right **`U1螢幕`** button or `/api/mirror`, and tap the left **`<< 返回`** margin strip to return to the dashboard.
   - Unified RGB565 bus pipeline, PSRAM dynamic PNG decoder allocation, and subsetted 16px static UI Traditional Chinese U8g2 font (`SubsetFonts`, while keeping the full 24px bold Traditional Chinese font for arbitrary dynamic filenames), saving over 570 KB Flash and 50 KB internal SRAM.

---

### 🖥️ Web Management Dashboard (Web UI)

Once connected to your local network, navigate to the device's IP address (e.g., `http://192.168.1.150`) in any browser to access the modern Glassmorphism control panel:

<p align="center">
  <img src="docs/web_ui_dashboard.svg" alt="SnapMatrix Web Dashboard UI" width="520">
</p>

- **Real-time Telemetry Banner**: Live display of device IP, printer connection status, firmware version (v1.4.1), printer model/ROM auto-detected via Moonraker, current Open-Meteo weather, and Tailscale connection state.
- **Printer Model Profiles**:
  - **Snapmaker U1**: 4-slot filament system (T1~T4 slot status, load/unload), enclosure temperature, bed leveling mesh progress, and machine status codes.
  - **Ideaformer IR3 V2**: Tailored for belt printers and standard Klipper; computes total layers from metadata, displays host temperature, speed/flow factor, and spool usage.
- **Tailscale VPN Settings**:
  - Toggle Tailscale VPN remote access on/off.
  - Set Tailscale Auth Key (`tskey-auth-...`).
  - Configure device name (`snapmatrix-cyd7` / `snapmatrix-cyd5`).
  - Configure optional Subnet Router IP (e.g., `100.64.121.55`) to access remote printers on private LANs.
- **Dynamic Configuration**: Adjust Moonraker IP and screen standby timeout on the fly without reflashing.
- **OTA Firmware Updates**: Direct link to `/update` for seamless over-the-air firmware updates via browser.

---

### 🛠️ Hardware Specifications

| Component | 7.0-inch Version (Default) | 5.0-inch Version |
| :--- | :--- | :--- |
| **Model** | **ESP32-8048S070** | **ESP32-8048S050** |
| **PlatformIO Env** | `esp32-s3-cyd7` | `esp32-s3-cyd5` / `esp32-s3-cyd5-usb` |
| **MCU** | ESP32-S3-WROOM-1 (Dual-Core 240MHz) | ESP32-S3-WROOM-1 (Dual-Core 240MHz) |
| **Display** | 7.0-inch 800×480 16-bit RGB Interface LCD | 5.0-inch 800×480 16-bit RGB Interface LCD |
| **Touch** | GT911 I2C Capacitive Multi-touch | GT911 I2C Capacitive Multi-touch |
| **Memory** | 16MB Flash (QIO) + 8MB PSRAM (OPI) | 16MB Flash (QIO) + 8MB PSRAM (OPI) |
| **GFX Framework** | [LovyanGFX](https://github.com/lovyan03/LovyanGFX) (RGB DMA accelerated) | [LovyanGFX](https://github.com/lovyan03/LovyanGFX) (RGB DMA accelerated) |
| **Protocols** | WebSocket, HTTP REST, NTP (UDP), MicroLink/WireGuard (VPN) | WebSocket, HTTP REST, NTP (UDP), MicroLink/WireGuard (VPN) |

---

### 🚀 Getting Started

#### 1. Requirements
- [Visual Studio Code](https://code.visualstudio.com/)
- [PlatformIO IDE](https://platformio.org/) Extension

#### 2. Build & Flash
```bash
# Clone the repository
git clone https://github.com/ChenChaoYao/SnapMatrix-CYD7.git
cd SnapMatrix-CYD7

# Build and flash according to your hardware and preferred method:
# ─── 7.0-inch (ESP32-8048S070) Wireless OTA ───
pio run -e esp32-s3-cyd7 -t upload

# ─── 5.0-inch (ESP32-8048S050) Wireless OTA ───
pio run -e esp32-s3-cyd5 -t upload

# ─── 5.0-inch Wired USB Flashing ───
pio run -e esp32-s3-cyd5-usb -t upload --upload-port /dev/ttyUSB0

# Open Serial Monitor (115200 baud)
pio device monitor
```

#### 3. Initial Configuration
1. When powered on without saved credentials, the device creates an AP named **`SnapMatrix-CYD7-Setup`**.
2. Connect to the AP from your phone or PC (Captive portal will pop up automatically, or visit `192.168.4.1`).
3. Enter your Wi-Fi credentials and the IP address of your Moonraker printer, then save and reboot.

#### 4. Web Dashboard & OTA Updates
- Access the web portal by navigating to `http://<device-ip>` in your browser.
- Perform over-the-air firmware updates anytime at `http://<device-ip>/update`.

---

### 📜 License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
