# LilyGo T-LoRa Pager - 航空主飞行显示器 (PFD) 与飞行数据记录仪

基于 **LilyGo T-LoRa Pager** (ESP32-S3 + BHI260AP + MIA-M10Q + ST7796 480×222 + MicroSD) 开发的定制化便携航空仪表与飞行黑匣子数据记录系统。

---

## 🌟 核心特性

1. **480 × 222 宽屏主飞行显示器 (PFD)**
   - **人工地平仪 (ADI)**：利用 Bosch BHI260AP 内置 32 位 Fuser2 核心硬件传感器融合，零延迟输出倾斜地平线、天蓝/地棕分区。
   - **俯仰刻度梯 (Pitch Ladder)**：±30° 动态俯仰刻度线，带水平指向弯角与角度数字标示。
   - **十字象征号 (Miniature Aircraft)**：高对比度航空黄准星与飞机翼杆，带 1px 黑描边。
   - **滚转标尺与侧滑指示 (Roll Scale & Slip Ball)**：顶部滚转刻度指针与随横向过载偏转的滑移小球 (Turn & Slip Indicator)。
   - **左侧地速带 (Speed Tape)**：滚动速度刻度带，中心大字动态指示航速（支持节 Knots / km/h 切换）。
   - **右侧高度带 (Altitude Tape)**：滚动海拔刻度带，动态指示 GPS 高度（支持英尺 ft / 米 m 切换）。
   - **垂直升降速度指示器 (VSI)**：基于高度变化率动态显示爬升/下降率（ft/min）。
   - **底部罗盘航向带 (Compass Tape)**：360° 滑动式罗盘带与中心黄色航向数字指示。
   - **顶部状态栏**：实时显示 GNSS 3D 定位状态、卫星颗数、HDOP、UTC 时间、MicroSD 录制状态、电池电压与电量。
   - **右下角 G 值过载表 (G-Meter)**：实时显示合成垂直加速度（如 `G: 1.02`）。

2. **飞行黑匣子数据记录仪 (Flight Data Recorder)**
   - 支持向 MicroSD (TF) 卡写入标准 CSV 飞行动力学与航迹数据（默认 10Hz）。
   - 自动在 `/flight_logs` 目录下按 UTC 日期时间生成日志文件（如 `FLIGHT_20261021_064512.csv`）。
   - 记录字段包括：
     ```csv
     Millis,Date,Time,Fix,Sats,HDOP,Lat,Lon,Alt_m,Speed_kmh,Course_deg,Roll_deg,Pitch_deg,Heading_deg,AccX_g,AccY_g,AccZ_g,GLoad,Bat_V
     ```

3. **快捷交互操控**
   - **旋转编码器按键 (GPIO 7)**：单击即可开启 / 停止飞行数据记录（屏幕状态栏 `[* REC]` 闪烁提示）。
   - **BOOT 按键 (GPIO 0)**：在地面平放或座舱安装就位时按下，自动校准水平基准（姿态置零 Trim）。

---

## 📁 目录结构

```
tlora_pfd_app/
├── platformio.ini              # PlatformIO 项目配置（已配置芯片、板型与编译宏）
├── boards/
│   └── lilygo-t-lora-pager.json # 开发板规格与内存分区定义
├── variants/
│   └── lilygo_tlora_pager/
│       └── pins_arduino.h      # 硬件引脚映射
├── src/
│   ├── config.h                # 界面布局、颜色、单位、灵敏度配置
│   ├── flight_data.h           # 全局飞行与导航数据结构
│   ├── pfd_engine.h            # 高性能 PFD 绘图引擎头文件
│   ├── pfd_engine.cpp          # 地平仪、速度/高度带、罗盘、光栅扫描渲染器实现
│   ├── flight_logger.h         # MicroSD 卡数据记录器声明
│   ├── flight_logger.cpp       # CSV 记录器写入与文件管理
│   └── main.cpp                # 系统主循环、传感器融合与多任务调度
└── tlora_pfd_app.ino           # Arduino IDE 兼容工程入口
```

---

## 🚀 编译与烧录

### 方式一：使用 PlatformIO (推荐)
1. 在 VS Code 中打开本工程目录 `tlora_pfd_app`。
2. 确保已安装 PlatformIO 扩展插件。
3. 连接 LilyGo T-LoRa Pager 到电脑 USB-C 端口。
4. 点击 VS Code 左下角 PlatformIO **Build (✓)** 编译，点击 **Upload (→)** 烧录。

### 方式二：使用 Arduino IDE
1. 安装 **Arduino IDE** 以及 **ESP32 Core (v3.3.0 或更高版本)**。
2. 将工作区根目录的 [LilyGoLib](file:///e:/GitHub%20Project/LilyGo%20Pager/LilyGoLib) 与 [LilyGoLib-ThirdParty](file:///e:/GitHub%20Project/LilyGo%20Pager/LilyGoLib-ThirdParty) 中的库复制到 `Documents/Arduino/libraries/`。
3. 打开 `tlora_pfd_app.ino`。
4. 开发板配置：
   - **Board**: `LilyGo-T-LoRa-Pager`
   - **USB CDC On Boot**: `Enabled`
   - **Partition Scheme**: `16M Flash (3MB APP/9.9MB FATFS)`
   - **Board Revision**: `Radio-SX1262` (根据硬件选择)
5. 点击上传即可。
