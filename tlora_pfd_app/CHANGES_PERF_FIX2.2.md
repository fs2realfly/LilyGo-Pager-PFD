# perf-fix2.2 —— 暂存直推（依据 fix2.1 实机 [PERF]）

实机数据（fix2.1）：push avg ≈ 49 ms/事件，drawn ≈ 12/s。
一帧动态带（MID+BOT ≈ 187 KB）在 80 MHz 下线速只要约 24 ms，
多出的约 25 ms 是 PSRAM 往返：fix2/2.1 对帧缓冲做了
交换→推送→换回 共多次 PSRAM 全带扫描，外加 Arduino SPI 从
PSRAM 源发数时的分块拷贝开销。

本版改法：

- 帧缓冲永远不原地交换、也不直接推送（fix2.1 的翻色问题从
  结构上消失，交换回来那步也省了）。
- 新增 48 行内部 RAM 暂存缓冲（480×48×2 ≈ 46 KB，DMA 能力）：
  每条带分块从帧缓冲拷入暂存、拷贝同时完成字节交换（只扫一遍
  PSRAM），再从内部 RAM 以 pushColors 推送（DMA 快速路径）。
- [PERF] 口径不变，可直接对比 push avg。

预期：push 约 26~30 ms/事件，动态帧率约 20/s。
若仍觉跟随慢，下一杠杆是平滑时间常数（config.h PFD_SMOOTH_TAU_*）
与 33 ms 渲染门，与推屏无关，需另行实测决定。
