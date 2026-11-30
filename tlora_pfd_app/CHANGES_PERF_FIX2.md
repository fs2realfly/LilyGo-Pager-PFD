# perf-fix2 —— 绕开 LVGL 直推（依据 LilyGoLib 源码 + 实机 [PERF]）

## 根因（已在 LilyGoLib 源码中确认）

`LV_Helper_v9.cpp` 的 `beginLvglHelper()`：

- 绘图缓冲只有 **全屏的 1/6**（480×222÷6 ≈ 35 KB/块），PARTIAL 模式。
- 每帧流程：LVGL 把 PSRAM 里的 canvas 图像**逐块拷贝**进内部缓冲 →
  `disp_flush` 对每块做**软件字节交换**（`lv_draw_sw_rgb565_swap`）→
  `pushColors` 每块单独 `setAddrWindow`（3 条命令、各自带互斥锁与
  SPI 事务）+ 一次 `writeBytes`。

而 SPI 时钟其实是 **80 MHz**（`CONFIG_ARDUINO_SPI_MAX_FREQ` 默认值），
整帧 213 KB 的纯线速时间只要约 21 ms。实测 130 ms 里约 110 ms
耗在分块拷贝与逐块开销上，与时钟无关。

## 本版改法（只改 app，不动 LilyGoLib）

- 不再初始化 LVGL（`beginLvglHelper` 注释掉），引擎不再建 canvas。
- 引擎 render() 只画 PSRAM 帧缓冲，并按三条横带标记脏区：
  TOP（状态栏 22 行）/ MID（姿态+带，174 行）/ BOT（罗盘 26 行）。
- 主循环对每条脏带做一次原地字节交换 + 一次
  `instance.pushColors()` —— 单个 SPI 事务推完整带。
- 帧跳过、显示平滑、状态栏节流、记录/KML 后台化（fix1/fix1.1）全部保留。
- [PERF] 第二行改为 push 统计：
  `[PERF] push avg X ms max Y ms events N bands M`（events = 推屏次数）。

预期：动态帧 push 约 25 ms（线速 21 ms + 交换约 3 ms），
整帧 render 16 ms + push 25 ms ≈ 41 ms，动态帧率约 20+/s；
静止时仅状态栏带推送约 4 ms。

## 风险与回退

- 若屏幕颜色红蓝互换或花屏，说明字节交换方向与面板预期相反，
  把现象告诉我即可一行修正；回退 = 重新解压 perf-fix1.1 包覆盖编译。
- LVGL 库仍参与编译（platformio.ini 未改），只是运行时不再初始化，
  不影响回退。
