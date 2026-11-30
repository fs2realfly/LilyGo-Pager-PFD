# perf-fix1 — UI 流畅度优化第一版

基于 v1.2.0 源码（tlora_pfd_app.rar）修改。改动按约定顺序推进：
帧统计 → 显示平滑 → 原语加速/降频 → 记录与 KML 移出 UI 核。
**条带渲染（绕开 LVGL 整屏画布）未在本版**：推屏路径在 LilyGoLib 的
LV_Helper 里，不在这次的 rar 包内，盲改有黑屏风险。本版的 [PERF]
统计会先量化 render 与 flush 各占多少，再决定下一步是否值得动它。

## 改了什么

### 1. 帧耗时统计（pfd_engine.cpp / tlora_pfd_app.ino）
- 串口每 5 秒打印两行：
  - `[PERF] tick X/s, drawn Y/s, skipped Z, render avg A ms max B ms`
    （tick=渲染节拍，drawn=实际绘制帧率，render=CPU 绘制耗时）
  - `[PERF] lv_handler avg A ms max B ms calls N`
    （lv_task_handler 耗时，近似代表 LVGL 推屏 flush 成本）
- 回传这两行即可判断瓶颈在绘制还是推屏。

### 2. 显示平滑（pfd_engine.cpp / config.h）
- 显示层对 pitch/roll（τ=45ms）、速度/高度/VSI（τ=120ms）、
  航向（τ=100ms，sin/cos 圆周平滑）做基于 dt 的指数跟随。
- 只平滑显示值；记录器记录的仍是原始数据。
- 时间常数在 config.h 的 PFD_SMOOTH_TAU_* 可调；觉得跟手性不够就调小，
  觉得还抖就调大。

### 3. 帧跳过 + 状态栏降频 + 绘图原语加速（pfd_engine.cpp）
- 所有显示值变化小于阈值（config.h PFD_EPS_*）且状态栏未到期时，
  整帧跳过：不重绘、不推屏。静止台架时帧率开销趋近于零。
- 顶栏（GPS/时钟/电量/REC）降到 250ms 刷新一次；其内容变化率本就
  不超过这个节奏。底栏随罗盘重绘（它压在罗盘角上）。
- drawFastHLine 改为 32 位成对写像素；fillRect 改走快速行填充。
  姿态球逐行填充、刻度带背景、字形块绘制都会受益。

### 4. 主循环节流（tlora_pfd_app.ino）
- instance.loop()（I2C 键盘/电量扫描）节流到 50Hz。
- updateGPS()（TinyGPS 字段读取）节流到 20Hz；底层数据 10Hz，
  显示平滑负责插值。

### 5. 记录与 KML 移出 UI 核（flight_logger.cpp/.h / flight_data.h）
- logSample() 只把数据快照入队（无阻塞）；新增 Core 0 的 sd_writer
  任务负责格式化、写卡、flush。SD 卡顿不再卡 UI。
- 停录时先等队列排空（最长 3 秒）再关文件，不丢尾部记录；
  停录串口会报告 dropped 计数（队列满丢弃的样本数，正常应为 0）。
- KML 转换改为 Core 0 后台任务：停录后顶栏显示 [KML...]，
  转完回到 [SD RDY]；转换期间按 Q 不会启动新记录（串口有提示）。
- 若后台任务创建失败，自动回退为同步转换，不丢 KML。

## 验证状态
- pfd_engine.cpp 与 flight_logger.cpp 已通过主机端语法检查（桩头文件）。
- 完整编译需在本地 PlatformIO/Arduino 环境（依赖 LilyGoLib 与
  LilyGoLib-ThirdParty，不在 rar 内），刷入后请回传：
  1. 静止放置 30 秒的 [PERF] 两行输出；
  2. 手持晃动时的 [PERF] 输出；
  3. 录制 1 分钟后停录：是否显示 [KML...]、KML 是否正常生成、
     停录串口的 dropped 是否为 0。

## 下一步（fix2，待 PERF 数据）
- 若 lv_handler 占比 dominant：条带渲染/分区推屏（需要 LilyGoLib
  里的 LV_Helper 源码，请把 E:\GitHub Project\LilyGo Pager\LilyGoLib
  一并打包）。
- 若 render 占比 dominant：刻度带预渲染长带 + 数字图块缓存。

---

# perf-fix1.1 增补（依据 Rick 回传的实机 [PERF] 数据）

实测结论：`render avg ≈ 16.3 ms`，而 `lv_handler avg ≈ 130 ms` ——
瓶颈在推屏（flush），不在画图。全屏一帧约 130 ms，
整机只能跑到约 6.5 帧/秒。

本增补（不需要 LilyGoLib 源码即可生效的部分）：

- 状态栏单独帧：姿态/带/罗盘都没动、只有状态栏到期时，
  只重画顶栏 + 底栏信息条，并只让这两条区域失效
  （约占全屏 16%），不再整屏重推。
- 动态帧在未重画顶栏时，失效区域排除顶栏条带（省约 10%）。
- [PERF] 统计打印移到 render() 入口，三种帧（完整帧/状态栏帧/跳过帧）
  都计入，避免静止时统计行停更。

推屏本身提速（加大 DMA 缓冲 / 提高 SPI 时钟 / 条带直推）需要
LilyGoLib 的 LV_Helper 源码，属于 fix2。
