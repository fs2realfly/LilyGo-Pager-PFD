# LilyGo T-LoRa Pager - 航空主飞行显示器 (PFD) 与飞行数据记录仪 (FDR)

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32--S3-orange.svg)](https://platformio.org/)
[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](LICENSE)
[![GitHub release](https://img.shields.io/badge/Release-v1.0.0-green.svg)](https://github.com/fs2realfly/LilyGo-Pager-PFD)

基于 **LilyGo T-LoRa Pager**（ESP32-S3 + Bosch BHI260AP + u-blox MIA-M10Q + 2.33" IPS 480×222 + MicroSD + TI BQ27220）开发的定制化便携航空主要飞行显示器（PFD）与黑匣子飞行数据记录系统。

---

![LilyGo T-LoRa Pager Cockpit Setup](tlora_pfd_app/Manual/images/device_cockpit_view.jpg)

---

## 🌟 核心特性 (Key Features)

### 1. 480 × 222 宽屏主飞行显示器 (PFD)
* **对标 Garmin 玻璃座舱风格**：30+ FPS 超平滑刷新，具备地平仪、俯仰阶梯线、滚转弧度、空速带（节 Knots）、高度带（英尺 MSL）、垂直升降速度（VSI）、360° 航向罗盘带与侧滑协调指示。
* **人工地平仪 (ADI)**：利用 Bosch BHI260AP 内置 32 位 Fuser2 核心硬件级传感器融合算法，100Hz 零延迟输出倾斜地平线、天蓝/地棕分区。
* **俯仰刻度梯 (Pitch Ladder)**：±30° 动态俯仰刻度线，抬升（Pitch Up）进入天蓝区域，下俯（Pitch Down）进入地棕区域，带水平指向弯角与角度数字标示。
* **十字象征号 (Miniature Aircraft)**：高对比度航空黄准星与飞机翼杆，带 1px 黑描边。
* **滚转标尺与侧滑指示 (Roll Scale & Slip Ball)**：顶部滚转刻度指针与随横向过载偏转的滑移小球 (Turn & Slip Indicator)。
* **左侧地速带 (Speed Tape)**：滚动速度刻度带，中心大字动态指示航速（支持节 Knots / km/h 切换）。
* **右侧高度带 (Altitude Tape)**：滚动海拔刻度带，动态指示 GPS 高度（支持英尺 ft / 米 m 切换）。
* **垂直升降速度指示器 (VSI)**：基于高度变化率动态显示爬升/下降率（ft/min）。
* **底部罗盘航向带 (Compass Tape)**：360° 滑动式罗盘带与中心黄色航向数字指示。
* **顶部状态栏**：实时显示 GNSS 3D 定位状态、卫星颗数、HDOP、UTC 原子钟时间、MicroSD 待命 `[SD RDY]` 与录制状态、电池电压与电量。
* **右下角 G 值过载表 (G-Meter)**：实时显示合成垂直加速度（如 `G: 1.02`）。

---

![PFD Display Interface](tlora_pfd_app/Manual/images/pfd_display_annotated.jpg)

---

### 2. 飞行黑匣子数据记录仪 (Flight Data Recorder)
* **一键记录 + Google Earth 3D 轨迹自动生成**：
  - 单击键盘 **`Q`** 键或按下旋转编码器滚轮中键，立即以 10Hz 高速记录 19 项全参数飞行数据到 MicroSD 卡（CSV 格式）。
  - **停止记录时，ESP32 自动在后台无损转换生成 Google Earth 3D 轨迹 `.kml` 文件**（例如 `FLIGHT_20261022_143000.kml`），直接导入 Google Earth 即可回放 3D 飞行航线与高度爬升动态。
* **记录字段规范**：
  ```csv
  Millis,Date,Time,Fix,Sats,HDOP,Lat,Lon,Alt_m,Speed_kmh,Course_deg,Roll_deg,Pitch_deg,Heading_deg,AccX_g,AccY_g,AccZ_g,GLoad,Bat_V
  ```

---

![Google Earth 3D Track](tlora_pfd_app/Manual/images/google_earth_track.jpg)

---

### 3. 一键无线 Wi-Fi 离线管理 (Web Manager)
* 单击键盘 **`Z`** 键，立即开启机载独立 SoftAP 热点（`TLora-Flight-Data`）。
* 使用手机、平板或笔记本电脑连接热点，访问 `http://192.168.4.1` 即可进入暗黑座舱风格管理页面：
  - 查看 MicroSD 剩余容量与记录统计；
  - 批量/单个下载飞行记录 CSV 与 3D 轨迹 KML 文件；
  - 离线单键触发 CSV 转 KML 重新生成。

---

![Web Manager UI](tlora_pfd_app/Manual/images/web_manager_ui.png)

---

### 4. 快捷交互与机身按键 (Physical Controls)

| 操作按键 | 操作方式 | 功能定义与说明 |
| :--- | :--- | :--- |
| **按键 `Q` / 滚轮中键** | 单击 | **飞行数据记录 开/关 (Record Toggle)**。右上角 `[* REC]` 闪烁；停止时自动生成 KML。 |
| **按键 `Z`** | 单击 | **Wi-Fi 热点 开/关 (Wi-Fi AP Toggle)**。底部提示 `WIFI: 192.168.4.1`。 |
| **侧边 BOOT 键** | 短按 (< 2秒) | **姿态仪水平校零 (Attitude Trim)**。当前手持或安装角度立即修正为水平基准（Pitch=0°, Roll=0°）。 |
| **侧边 BOOT 键** | 长按 (≥ 2秒) | **安全关机 / 极低功耗睡眠**。触发 PMIC 芯片进入 Ship Mode，待机电流降至 26µA。 |

---

## 📁 目录结构 (Repository Structure)

```
LilyGo-Pager-PFD/
├── README.md                   # 仓库主说明文档
├── driver/                     # USB CDC / JTAG / 串口驱动程序包
├── tlora_pfd_app/              # 主项目工程源码
│   ├── platformio.ini          # PlatformIO 项目配置（已预设编译宏与板型）
│   ├── boards/                 # 开发板规格与 16MB Flash 分区定义
│   ├── variants/               # 硬件引脚映射定义 (pins_arduino.h)
│   ├── config.h                # 界面布局、颜色、单位标尺与灵敏度配置
│   ├── flight_data.h           # 全局飞行与导航遥测数据结构
│   ├── pfd_engine.cpp/.h       # 高性能 PFD 绘图引擎（ST7796 帧缓冲区直推）
│   ├── flight_logger.cpp/.h    # MicroSD 卡高速 CSV 记录器与 KML 轨迹生成器
│   ├── flight_web_server.cpp/.h# 机载 Wi-Fi 离线日志管理 Web 服务器
│   ├── tlora_pfd_app.ino       # 主程序入口（双核任务调度与传感器解算）
│   └── Manual/                 # 完整产品介绍与用户操作手册
│       ├── LilyGo_TLora_PFD_User_Manual.pdf     # 简体中文版矢量 PDF 手册
│       ├── LilyGo_TLora_PFD_User_Manual_TW.pdf  # 繁体中文版矢量 PDF 手册
│       ├── User_Manual.md                       # 简体中文 Markdown 手册
│       ├── User_Manual_TW.md                    # 繁体中文 Markdown 手册
│       └── images/                              # 高清架构图、实拍图与矢量图
├── LilyGoLib/                  # LilyGo 官方驱动库 (Git Submodule)
├── LilyGoLib-PlatformIO/       # PlatformIO 板级支持 (Git Submodule)
└── LilyGoLib-ThirdParty/       # 传感器与无线支持库 (Git Submodule)
```

---

## 🚀 编译与烧录 (Build & Upload)

### 方式一：使用 PlatformIO (推荐)
1. 使用 VS Code 打开工程目录：`E:\GitHub Project\LilyGo Pager\tlora_pfd_app`。
2. 安装 PlatformIO IDE 插件。
3. 连接 LilyGo T-LoRa Pager 到电脑 USB 接口（使用随附 Type-C 数据线）。
4. 点击 VS Code 底部状态栏的 **Build (✓)** 编译，点击 **Upload (→)** 一键烧录固件。

### 方式二：使用 Arduino IDE
1. 安装 **Arduino IDE 2.x** 及 **ESP32 Core (v3.0.0 以上)**。
2. 将根目录的 `LilyGoLib` 与 `LilyGoLib-ThirdParty` 库复制至 `Documents/Arduino/libraries/`。
3. 打开 `tlora_pfd_app/tlora_pfd_app.ino`。
4. 开发板配置：
   - **Board**: `LilyGo-T-LoRa-Pager`
   - **USB CDC On Boot**: `Enabled`
   - **Partition Scheme**: `16M Flash (3MB APP/9.9MB FATFS)`
   - **PSRAM**: `OPI PSRAM`
5. 点击上传烧录。

---

## 📖 用户手册与详细文档

详细的使用指南与操作流程，请参阅：
* [简体中文版使用说明书 (Markdown)](tlora_pfd_app/Manual/User_Manual.md)
* [繁体中文版使用说明书 (Markdown)](tlora_pfd_app/Manual/User_Manual_TW.md)
* [简体中文完整版用户手册 (PDF 下载)](tlora_pfd_app/Manual/LilyGo_TLora_PFD_User_Manual.pdf)
* [繁体中文完整版用户手册 (PDF 下载)](tlora_pfd_app/Manual/LilyGo_TLora_PFD_User_Manual_TW.pdf)
