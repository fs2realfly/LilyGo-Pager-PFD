# -*- coding: utf-8 -*-
"""
Generate a beautiful, print-optimized HTML and PDF User Manual for LilyGo T-LoRa Pager PFD & FDR.
"""

import os
import sys
import base64
import subprocess
import pymupdf  # PyMuPDF

manual_dir = r"e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual"
img_dir = os.path.join(manual_dir, "images")

def get_base64_image(filename):
    p = os.path.join(img_dir, filename)
    if not os.path.exists(p):
        print(f"Warning: Image {filename} not found at {p}")
        return ""
    with open(p, "rb") as f:
        data = f.read()
    ext = os.path.splitext(filename)[1].lower().replace(".", "")
    if ext == "jpg": ext = "jpeg"
    b64 = base64.b64encode(data).decode('utf-8')
    return f"data:image/{ext};base64,{b64}"

b64_cockpit = get_base64_image("device_cockpit_view.jpg")
b64_hardware = get_base64_image("device_hardware_front.png")
b64_annotated = get_base64_image("pfd_display_annotated.jpg")
b64_real = get_base64_image("real_pfd_display.jpg")
b64_vector_ui = get_base64_image("pfd_display_ui.png")
b64_kml = get_base64_image("google_earth_track.jpg")
b64_web = get_base64_image("web_manager_ui.png")



html_content = f"""<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<title>LilyGo T-LoRa Pager 航空主要飞行显示器与记录仪使用说明书</title>
<style>
  @page {{
    size: A4 portrait;
    margin: 18mm 16mm 18mm 16mm;
  }}

  * {{
    box-sizing: border-box;
  }}

  body {{
    font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", "PingFang SC", "Hiragino Sans GB", "Microsoft YaHei", sans-serif;
    color: #1e293b;
    background: #ffffff;
    line-height: 1.6;
    font-size: 10.5pt;
    margin: 0;
    padding: 0;
  }}

  /* Page Break Utilities */
  .page-break {{
    page-break-after: always;
    break-after: page;
  }}
  .no-break {{
    page-break-inside: avoid;
    break-inside: avoid;
  }}

  /* ================= COVER PAGE ================= */
  .cover-container {{
    min-height: 250mm;
    display: flex;
    flex-direction: column;
    justify-content: space-between;
    padding: 10mm 5mm 5mm 5mm;
  }}

  .cover-header {{
    border-bottom: 3px solid #0284c7;
    padding-bottom: 12px;
  }}

  .cover-brand {{
    font-size: 13pt;
    font-weight: 700;
    letter-spacing: 2px;
    color: #0284c7;
    text-transform: uppercase;
  }}

  .cover-title {{
    font-size: 26pt;
    font-weight: 800;
    color: #0f172a;
    line-height: 1.25;
    margin: 15px 0 8px 0;
  }}

  .cover-subtitle {{
    font-size: 14pt;
    font-weight: 600;
    color: #475569;
    margin-bottom: 12px;
  }}

  .badge-row {{
    display: flex;
    gap: 8px;
    margin-top: 10px;
    flex-wrap: wrap;
  }}

  .badge {{
    background: #e0f2fe;
    color: #0369a1;
    border: 1px solid #bae6fd;
    padding: 4px 10px;
    border-radius: 4px;
    font-size: 9pt;
    font-weight: 600;
  }}

  .cover-hero {{
    margin: 15px 0;
    text-align: center;
  }}

  .cover-hero img {{
    width: 100%;
    max-height: 125mm;
    object-fit: cover;
    border-radius: 8px;
    box-shadow: 0 10px 25px -5px rgba(0, 0, 0, 0.2);
    border: 1px solid #cbd5e1;
  }}

  .cover-footer {{
    background: #0f172a;
    color: #f8fafc;
    border-radius: 6px;
    padding: 14px 20px;
    display: flex;
    justify-content: space-between;
    align-items: center;
    font-size: 9.5pt;
  }}

  .cover-meta-item {{
    display: flex;
    flex-direction: column;
  }}
  .cover-meta-label {{
    color: #94a3b8;
    font-size: 8pt;
    text-transform: uppercase;
  }}
  .cover-meta-val {{
    font-weight: 600;
    color: #38bdf8;
  }}

  /* ================= HEADINGS ================= */
  h1 {{
    font-size: 18pt;
    font-weight: 800;
    color: #0f172a;
    border-left: 5px solid #0284c7;
    padding-left: 10px;
    margin-top: 24px;
    margin-bottom: 14px;
  }}

  h2 {{
    font-size: 13.5pt;
    font-weight: 700;
    color: #1e293b;
    border-bottom: 1.5px solid #e2e8f0;
    padding-bottom: 6px;
    margin-top: 20px;
    margin-bottom: 12px;
  }}

  h3 {{
    font-size: 11pt;
    font-weight: 700;
    color: #0369a1;
    margin-top: 14px;
    margin-bottom: 8px;
  }}

  p {{
    margin-top: 0;
    margin-bottom: 10px;
    text-align: justify;
  }}

  /* ================= TABLES ================= */
  table {{
    width: 100%;
    border-collapse: collapse;
    margin: 12px 0 18px 0;
    font-size: 9.5pt;
  }}

  th {{
    background: #0f172a;
    color: #f8fafc;
    font-weight: 600;
    text-align: left;
    padding: 8px 10px;
    border: 1px solid #334155;
  }}

  td {{
    padding: 7px 10px;
    border: 1px solid #cbd5e1;
    vertical-align: top;
  }}

  tr:nth-child(even) td {{
    background: #f8fafc;
  }}

  /* ================= CARDS & BOXES ================= */
  .callout {{
    background: #f0f9ff;
    border-left: 4px solid #0284c7;
    padding: 10px 14px;
    margin: 12px 0;
    border-radius: 0 6px 6px 0;
    font-size: 9.5pt;
  }}
  .callout-title {{
    font-weight: 700;
    color: #0369a1;
    margin-bottom: 4px;
    display: flex;
    align-items: center;
    gap: 6px;
  }}

  .alert-warning {{
    background: #fffbeb;
    border-left: 4px solid #f59e0b;
    padding: 10px 14px;
    margin: 12px 0;
    border-radius: 0 6px 6px 0;
    font-size: 9.5pt;
  }}
  .alert-warning-title {{
    font-weight: 700;
    color: #b45309;
    margin-bottom: 4px;
  }}

  .feature-grid {{
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 10px;
    margin: 12px 0;
  }}

  .feature-card {{
    background: #f8fafc;
    border: 1px solid #e2e8f0;
    border-radius: 6px;
    padding: 10px 12px;
  }}
  .feature-card-title {{
    font-weight: 700;
    color: #0f172a;
    font-size: 10pt;
    margin-bottom: 4px;
    display: flex;
    align-items: center;
    gap: 6px;
  }}
  .feature-card-desc {{
    font-size: 9pt;
    color: #475569;
    margin: 0;
  }}

  /* ================= KEYBOARD ASCII MOCKUP ================= */
  .kbd-box {{
    background: #1e293b;
    color: #f1f5f9;
    border-radius: 6px;
    padding: 12px;
    font-family: "Consolas", "Courier New", monospace;
    font-size: 9pt;
    margin: 10px 0;
    white-space: pre;
    line-height: 1.4;
  }}

  /* ================= IMAGES ================= */
  .manual-img {{
    width: 100%;
    border-radius: 6px;
    border: 1px solid #cbd5e1;
    box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.1);
    margin: 8px 0 4px 0;
  }}

  .img-caption {{
    font-size: 8.5pt;
    color: #64748b;
    text-align: center;
    margin-bottom: 12px;
    font-style: italic;
  }}

  /* Web UI Mockup */
  .web-preview {{
    background: #090d16;
    color: #38bdf8;
    border-radius: 6px;
    padding: 12px;
    font-family: "Consolas", monospace;
    font-size: 8.5pt;
    margin: 10px 0;
    border: 1px solid #1e293b;
  }}

  ul, ol {{
    margin-top: 4px;
    margin-bottom: 10px;
    padding-left: 20px;
  }}

  li {{
    margin-bottom: 4px;
  }}

  code {{
    background: #f1f5f9;
    color: #0369a1;
    padding: 2px 5px;
    border-radius: 3px;
    font-family: Consolas, monospace;
    font-size: 9pt;
  }}
</style>
</head>
<body>

<!-- ================= COVER PAGE ================= -->
<div class="cover-container page-break">
  <div class="cover-header">
    <div class="cover-brand">LilyGo Aviation Avionics System</div>
    <div class="cover-title">LilyGo T-LoRa Pager</div>
    <div class="cover-subtitle">航空主要飞行显示器 (PFD) 与飞行数据记录仪 (FDR)</div>
    <div class="badge-row">
      <span class="badge">Garmin 玻璃座舱风格</span>
      <span class="badge">Bosch BHI260AP 硬件姿态融合</span>
      <span class="badge">u-blox MIA-M10Q 多星定位</span>
      <span class="badge">10Hz 航电黑匣子记录</span>
      <span class="badge">Google Earth 3D 轨迹</span>
      <span class="badge">Wi-Fi 离线无线管理</span>
    </div>
  </div>

  <div class="cover-hero">
    <img src="{b64_cockpit}" alt="LilyGo PFD Cockpit View">
  </div>

  <div class="cover-footer">
    <div class="cover-meta-item">
      <span class="cover-meta-label">文档编号 / 型号</span>
      <span class="cover-meta-val">MAN-TLORA-PFD-2026</span>
    </div>
    <div class="cover-meta-item">
      <span class="cover-meta-label">固件版本</span>
      <span class="cover-meta-val">v1.2.0 (Release)</span>
    </div>
    <div class="cover-meta-item">
      <span class="cover-meta-label">系统硬件</span>
      <span class="cover-meta-val">ESP32-S3 / BQ27220 / BHI260AP</span>
    </div>
    <div class="cover-meta-item">
      <span class="cover-meta-label">发布日期</span>
      <span class="cover-meta-val">2026 年 10 月</span>
    </div>
  </div>
</div>

<!-- ================= SECTION 1: PRODUCT OVERVIEW ================= -->
<h1>1. 产品概述 (Product Overview)</h1>
<p>
  <strong>LilyGo T-LoRa Pager 航空主要飞行显示器 (PFD) 与黑匣子数据记录仪</strong> 是一款专为通用航空（General Aviation）、轻型运动飞机、超轻型动力伞、无动力滑翔机、无人机地面测控站及专业飞行模拟器设计的便携手持式多功能航空电子仪表系统。
</p>
<p>
  系统依托高性能 <strong>ESP32-S3 双核 240MHz</strong> 处理器，原生融合 <strong>Bosch BHI260AP 智能六轴 IMU</strong>（内置 32 位独立 FPU 运行姿态融合算法）与 <strong>u-blox MIA-M10Q</strong> 工业级多星高精度 GNSS 定位接收机。配备 2.33 英寸 480×222 高清全彩 IPS 宽屏，实现 30FPS 超平滑的民航与通用航空玻璃座舱仪表显示；支持将 19 项全息飞行参数高速写入 MicroSD 卡，降落关车时自动生成支持 Google Earth 的 3D 立体巡航光带轨迹，并支持一键开启 Wi-Fi 网页端管理。
</p>

<div class="feature-grid no-break">
  <div class="feature-card">
    <div class="feature-card-title">🛩️ Garmin 玻璃座舱风格 PFD</div>
    <div class="feature-card-desc">30 FPS 高帧率平滑地平仪、俯仰阶梯线、坡度弧度、空速带（节 Knots）、高度带（英尺 MSL）、垂直升降速度（VSI）、360° 航向罗盘带与侧滑协调球。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">🧭 硬件级姿态解算 (BHI260AP)</div>
    <div class="feature-card-desc">芯片内置融合算法，100Hz 无延迟四元数姿态输出，抗剧烈震动颠簸干扰，支持一键水平基准校零（Attitude Trim）。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">🛰️ 多星高精度定位 (MIA-M10Q)</div>
    <div class="feature-card-desc">GPS、北斗 BDS、Galileo、QZSS 四星并发定位，Core 0 独立线程与 4KB 缓冲接收，零丢包，精确同步 UTC 原子钟。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">⏺️ 按键 Q 黑匣子 + 3D KML</div>
    <div class="feature-card-desc">开机 <code>[SD RDY]</code> 待命防碎片；按 Q 开启 10Hz 航电记录；停止时自动生成带起落标绘与 3D 幕墙的 Google Earth KML 文件。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">📶 按键 Z Wi-Fi 离线管理器</div>
    <div class="feature-card-desc">免拔卡无线传输，手机/电脑连接机载热点即开即查，支持航迹多选下载、批量删除与单键后台生成 KML。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">🔋 硬件级高精度电量计</div>
    <div class="feature-card-desc">TI BQ27220 独立库仑计 + BQ25896 PMIC，精准显示真实电压 (V) 与剩余百分比，充电高亮绿色指示，支持 26µA 深度关机。</div>
  </div>
</div>

<!-- ================= SECTION 2: HARDWARE SPECS ================= -->
<div class="page-break"></div>
<h1>2. 硬件规格与机身按键 (Hardware Specs & Controls)</h1>

<h2>2.1 硬件参数规格表</h2>
<table class="no-break">
  <tr>
    <th style="width: 25%;">硬件模块</th>
    <th style="width: 35%;">硬件型号 / 规格参数</th>
    <th style="width: 40%;">功能与技术亮点</th>
  </tr>
  <tr>
    <td><strong>核心主控</strong></td>
    <td>ESP32-S3 双核 Xtensa LX7 @ 240MHz</td>
    <td>16MB Flash, 8MB PSRAM (支持 DMA 显存加速，双核分离并发调度)</td>
  </tr>
  <tr>
    <td><strong>显示屏幕</strong></td>
    <td>2.33 英寸 IPS 彩色显示屏 (ST7796)</td>
    <td>分辨率 480 × 222 像素，60Hz 驱动，16级背光无级调节</td>
  </tr>
  <tr>
    <td><strong>姿态传感器 (IMU)</strong></td>
    <td>Bosch BHI260AP 智能传感器系统</td>
    <td>6 轴低功耗惯导单元，集成 32 位 FPU 硬件解算四元数与空间姿态</td>
  </tr>
  <tr>
    <td><strong>定位模块 (GNSS)</strong></td>
    <td>u-blox MIA-M10Q 工业级芯片</td>
    <td>支持 GPS / BDS / Galileo / QZSS，38400 高波特率低延迟数据流</td>
  </tr>
  <tr>
    <td><strong>存储接口</strong></td>
    <td>MicroSD (TF) 自弹式卡槽</td>
    <td>FAT32 文件系统，实测兼容 16GB ~ 128GB Class 10 / U1 / U3 高速存储卡</td>
  </tr>
  <tr>
    <td><strong>电源管理与电量计</strong></td>
    <td>TI BQ25896 (PMIC) + TI BQ27220 (Gauge)</td>
    <td>高精度锂电池库仑计，动态真实端电压/SOC测量，快速充电管理</td>
  </tr>
  <tr>
    <td><strong>人机交互按键</strong></td>
    <td>40 键全功能 QWERTY 键盘 + 旋转编码器</td>
    <td>TCA8418 I2C 矩阵扩展扫描芯片，滚轮带中键点击，独立 BOOT 实体键</td>
  </tr>
  <tr>
    <td><strong>无线网络</strong></td>
    <td>2.4GHz Wi-Fi (802.11 b/g/n)</td>
    <td>SoftAP 独立机载热点，免路由器直连，内置轻量化 Web 服务器</td>
  </tr>
</table>

<div class="page-break"></div>
<h2>2.2 实体按键功能定义与布局</h2>
<div class="no-break" style="text-align: center; margin: 12px 0 16px 0;">
  <img src="{b64_hardware}" class="manual-img" style="max-height: 112mm; width: auto; max-width: 95%; border: 1px solid #cbd5e1; border-radius: 12px; box-shadow: 0 8px 24px -4px rgba(0, 0, 0, 0.15);" alt="LilyGo T-LoRa Pager Hardware Overview">
  <div class="img-caption">图 2-1: LilyGo T-LoRa Pager 整机物理形态（双高增益天线、QWERTY 全键盘与旋转滚轮编码器）</div>
</div>

<ul class="no-break" style="line-height: 1.7; font-size: 10pt;">
  <li><strong>键盘按键 <code>Q</code></strong>：<strong>飞行数据记录 开/关 (Record Toggle)</strong>
    <ul>
      <li>按下触发：开始以 10Hz 写入 MicroSD 卡，屏幕右上角进入 <code>[* REC]</code> 红白交替闪烁状态。</li>
      <li>再次按下：停止记录并安全关闭 CSV 文件，<strong>系统立即在后台自动转换生成 Google Earth 3D 轨迹 <code>.kml</code> 文件</strong>，屏幕恢复为 <code>[SD RDY]</code> 待命。</li>
    </ul>
  </li>
  <li><strong>键盘按键 <code>Z</code></strong>：<strong>Wi-Fi 热点 开/关 (Wi-Fi AP Toggle)</strong>
    <ul>
      <li>按下触发：启动机载 SoftAP 热点（<code>TLora-Flight-Data</code>），底栏左侧高亮显示绿色 <code>WIFI: 192.168.4.1</code>。</li>
      <li>再次按下：完全关闭 Wi-Fi 射频电路，节约机载电量，底栏提示消失。</li>
    </ul>
  </li>
  <li><strong>滚轮中键 (ROTARY_C)</strong>：按下滚轮中键等同于键盘按键 <code>Q</code>，单手盲操快捷启闭记录。</li>
  <li><strong>侧边实体 BOOT 键 (GPIO 0)</strong>：
    <ul>
      <li><strong>短按 (&lt; 2 秒)</strong>：<strong>姿态基准校零 (Attitude Trim)</strong>。将当前手持或固定支架的倾角校准为水平姿态基准（Pitch=0°, Roll=0°）。</li>
      <li><strong>长按 (&ge; 2 秒)</strong>：<strong>深度关机 (Ship Mode)</strong>。触发 TI BQ25896 电源芯片切断主回路供电，待机电流仅 26µA。</li>
    </ul>
  </li>
</ul>

<!-- ================= SECTION 3: PFD DISPLAY INTERFACE ================= -->
<div class="page-break"></div>
<h1>3. PFD 显示界面详解 (PFD Display Breakdown)</h1>

<p>
  系统屏幕采用标准 480 × 222 像素分辨率，布局严格遵循民用航空玻璃座舱规范。系统运行状态实拍图与 1:1 高精度矢量还原图如下：
</p>

<h2>3.1 真实硬件实测照片 (Actual Device Photograph)</h2>
<div class="no-break" style="text-align: center; margin: 8px 0;">
  <img src="{b64_real}" class="manual-img" style="max-height: 64mm; width: auto; max-width: 100%;" alt="Real PFD Photo">
  <div class="img-caption">图 3-1: LilyGo T-LoRa Pager 真实机载屏幕实测拍摄图（加粗橙红空速窗与青色单位徽章）</div>
</div>

<h2>3.2 PFD 高精度矢量界面 1:1 仿真还原图 (Vector Simulation)</h2>
<div class="no-break" style="text-align: center; margin: 8px 0;">
  <img src="{b64_vector_ui}" class="manual-img" style="max-height: 64mm; width: auto; max-width: 100%; border: 1px solid #334155; box-shadow: 0 4px 14px rgba(0,0,0,0.2);" alt="PFD Vector Graphic 1:1 Rendering">
  <div class="img-caption">图 3-2: PFD 高精度矢量界面 1:1 完整仿真还原图（超清无损矢量渲染，完美还原实机布局）</div>
</div>

<div class="page-break"></div>
<h2>3.3 实测界面详细标注图 (Annotated Interface Breakdown)</h2>
<div class="no-break" style="text-align: center;">
  <img src="{b64_annotated}" class="manual-img" style="width: 100%; max-height: 115mm;" alt="PFD Annotated Interface">
  <div class="img-caption">图 3-3: PFD 主飞行仪表界面核心参数分区详细标注图</div>
</div>

<h2>3.4 界面功能分区深入说明</h2>

<h3>① 顶部状态栏 (Top Status Bar)</h3>
<ul>
  <li><strong>GNSS 卫星与定位状态（标注 ①）</strong>：
    <ul>
      <li><strong>实测显示</strong>：黄色 <code>GPS RX* (19S) NO_FIX</code>。表示接收机正以 38400 波特率正常接收星历（<code>*</code> 闪烁），当前天线已捕获 19 颗卫星，正等待星历空间解算。</li>
      <li><strong>定位锁定</strong>：完成 3D 解算后自动转为鲜绿色 <code>GPS 3D (19S) HDOP:1.1</code>，同时显示几何精度因子。</li>
      <li><strong>无天线或故障</strong>：红色显示 <code>GPS: NO SIGNAL</code>。</li>
    </ul>
  </li>
  <li><strong>国际标准协调时间（标注 ④）</strong>：实测显示 <code>22:34:35 UTC</code>，由 GPS 卫星原子钟高精度同步，永不漂移；首次定位前显示开机运行时长 <code>+HH:MM:SS RUN</code>。</li>
  <li><strong>MicroSD 黑匣子状态（标注 ⑤）</strong>：
    <ul>
      <li><code>[SD RDY]</code>（绿色）：存储卡就绪待命，不记录空转数据，保护卡寿命。</li>
      <li><code>[* REC]</code>（红白闪烁）：处于 10Hz 高速记录中。</li>
      <li><code>[NO SD]</code>（黄色）：未插卡或挂载失败。</li>
    </ul>
  </li>
  <li><strong>高精度电池计测（标注 ⑥）</strong>：实测显示 <code>4.15V 100%</code>。由板载 TI BQ27220 独立库仑计测得真实端电压与荷电状态；<strong>接入 USB 充电时自动切换为鲜绿色高亮显示</strong>；电量低于 20% 时变黄报警。</li>
</ul>

<h3>② 姿态仪中心区域 (Attitude Sphere)</h3>
<ul>
  <li><strong>微型飞机姿态基准符号（标注 ⑨）</strong>：中央鲜黄色固定双翼（两端下垂折角）与中心正方十字准星，代表机头机身对称轴线。</li>
  <li><strong>俯仰阶梯标尺 Pitch Ladder（标注 ③）</strong>：地平线上下每隔 5° 设水平横线，标注 <code>10</code>、<code>20</code> 仰角/俯角度数，由 BHI260AP 芯片无延迟硬件解算。</li>
  <li><strong>滚转坡度圆弧标尺（标注 ⑧）</strong>：上方圆弧设有 0°、10°、20°、30°、45°、60° 航空标准坡度刻度，顶部白色倒三角零位游标指示当前坡度横滚倾角。</li>
</ul>

<h3>③ 左右滚动带与垂直升降表 (Speed, Altitude & VSI)</h3>
<ul>
  <li><strong>动态空速滚动带（标注 ②）</strong>：左侧垂直滚动带，刻度步长 10 Knots 与 5 Knots。中央配备高反差纯黑底色与三层加粗立体橙红色（Vivid Orange-Red <code>#FF5500</code>）外框 <code>[ 0 ]</code>（字体与显示框加大 50%，采用 size 3 大字号加粗绘制），右侧带延伸至姿态仪交界的 Garmin G1000 风格橙红色指引箭头与白色基准刻标，支持读数动态智能居中；底部配备加大 100%（size 2 大字号）的高对比度航空青色徽章窗标示海里节单位 <code>KTS</code>。</li>
  <li><strong>动态高度滚动带（标注 ⑦）</strong>：右侧垂直滚动带，刻度步长 100 英尺，中央鲜绿色外框显示当前海拔绝对高度 <code>[ 0 ]</code>，底部配备加大 100%（size 2 大字号）的高对比度航空青色徽章窗标示英尺单位 <code>FT</code>。</li>
  <li><strong>垂直升降速度表 VSI（标注 ⑬）</strong>：高度带内侧竖条柱状表，飞机爬升时绿色向上伸展，下降时琥珀色向下延伸（量程 ±2000 ft/min）。</li>
</ul>

<h3>④ 底部航向罗盘滚条与状态栏 (Heading Tape & Bottom Bar)</h3>
<ul>
  <li><strong>航向罗盘滚动条（标注 ⑩）</strong>：底部横贯全屏的 360° 航向刻度带，实测显示 <code>34</code>、<code>35</code>、<code>N</code>（正北 000°）、<code>01</code>、<code>04</code>、<code>05</code>、<code>06</code>、<code>07</code> 等刻度。中央黄色方框指示当前实际航向 <code>[ 023* ]</code>（宽度 96 像素，采用 2 倍加重字体，加大 100%），带正上方黄色三角形航向指引标（Lubber line）。采用航向极性反转与 +90° 横屏座舱安装角补偿算法（右转顺时针航向递增向东 090°，左转逆时针向西 270°），保证惯导与 GPS 地面航迹严格统一。</li>
  <li><strong>实时 G 值过载表（标注 ⑪）</strong>：右下角实测显示 <code>G: 1.00</code>，平飞为 1.00G，发生机动或剧烈气流颠簸超过 2.0G 时数值自动呈现黄色报警。</li>
  <li><strong>底栏状态提示区（标注 ⑫）</strong>：按下按键 <code>Z</code> 开启 Wi-Fi 后，左下角显示绿色 <code>WIFI: 192.168.4.1</code>；关闭 Wi-Fi 记录时显示已存储帧数 <code>LOGS: 1250</code>。</li>
</ul>

<!-- ================= SECTION 4: DATA LOGGING & KML ================= -->
<div class="page-break"></div>
<h1>4. 飞行数据记录与 Google Earth KML 导出指南</h1>

<div class="no-break">
  <img src="{b64_kml}" class="manual-img" alt="Google Earth 3D Flight Track">
  <div class="img-caption">图 4-1: 自动生成的 3D Extrusion 立体巡航光带与起降标绘在 Google Earth 中的真实呈现</div>
</div>

<h2>4.1 按键 “Q” 的工作机制与逻辑</h2>
<ol>
  <li><strong>开机就绪待命</strong>：系统开机默认处于 <code>[SD RDY]</code> 状态，不自动开始记录，彻底避免生成停机坪上的无效碎片文件。</li>
  <li><strong>启动记录</strong>：滑行起飞前，轻按键盘 <strong><code>Q</code></strong> 键（或按下滚轮中键）。屏幕右上角立即切换为红色闪烁的 <code>[* REC]</code>，系统在 MicroSD 卡 <code>/flight_logs</code> 目录下自动创建文件，如 <code>FLIGHT_20261022_143000.csv</code>。</li>
  <li><strong>停止记录并自动转存 KML</strong>：降落滑出跑道后，再次轻按 <strong><code>Q</code></strong> 键。系统立即关闭 CSV 句柄并刷写物理扇区，屏幕恢复 <code>[SD RDY]</code>；<strong>核心亮点：ESP32 立即无缝启动流式转换器，瞬间生成同名 <code>.kml</code> 3D 轨迹文件</strong>（如 <code>FLIGHT_20261022_143000.kml</code>）。</li>
</ol>

<h2>4.2 Google Earth 3D 轨迹规范亮点</h2>
<ul>
  <li><strong>3D 悬浮立体幕墙 (Extrusion)</strong>：完全采用 OpenGIS KML 2.2 规范中的 <code>&lt;extrude&gt;1&lt;/extrude&gt;</code> 与 <code>&lt;altitudeMode&gt;absolute&lt;/altitudeMode&gt;</code>，空中呈现金色发光轨迹带，地面投射半透明垂直投影幕帘，立体航高直观清晰。</li>
  <li><strong>起飞与着陆航路点标绘</strong>：
    <ul>
      <li><strong>起飞标绘</strong>：插入绿色水滴标绘 <code>Takeoff / Start</code>，记录起飞时刻与海拔高度。</li>
      <li><strong>着陆标绘</strong>：插入红色水滴标绘 <code>Touchdown / End</code>，包含飞行总时长、最高巡航高度、最大地速与有效采样点统计。</li>
    </ul>
  </li>
</ul>

<!-- ================= SECTION 5: WI-FI FILE MANAGER ================= -->
<div class="page-break"></div>
<h1>5. Wi-Fi 无线文件管理器操作指南</h1>

<p>
  无需携带读卡器或拔插 MicroSD 卡，飞行结束后使用手机、iPad 或笔记本电脑即可无线查看、下载与管理飞行数据。
</p>

<h2>5.1 连接与访问步骤</h2>
<ol>
  <li><strong>开启无线</strong>：在设备键盘上按下按键 <strong><code>Z</code></strong>，屏幕左下角亮起绿色提示：<code>WIFI: 192.168.4.1</code>。</li>
  <li><strong>连接热点</strong>：手机/电脑搜索并连接机载无线 Wi-Fi：
    <ul>
      <li><strong>网络名称 (SSID)</strong>：<code>TLora-Flight-Data</code></li>
      <li><strong>连接密码</strong>：<code>12345678</code></li>
    </ul>
  </li>
  <li><strong>打开网页</strong>：在 Safari、Chrome 或 Edge 浏览器中输入 <code>http://192.168.4.1</code>（或 <code>http://tlora-pfd.local</code>），即可进入机载暗黑座舱风格管理控制台。</li>
</ol>

<h2>5.2 网页管理功能与实测界面</h2>
<div class="no-break" style="text-align: center; margin: 12px 0;">
  <img src="{b64_web}" class="manual-img" style="max-height: 84mm; width: auto; max-width: 100%; border: 1px solid #334155; border-radius: 8px; box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.3);" alt="LilyGo Wi-Fi Web Flight Data Manager">
  <div class="img-caption">图 5-1: 浏览器端内置无线飞行数据管理器实测界面（支持遥测仪表、文件多选批量下载与一键 KML 转换）</div>
</div>

<ul class="no-break">
  <li><strong>顶部实时遥测仪表盘</strong>：实时显示机载端电池电压与 SOC 电量（如 <code>3.89V 83%</code>）、GNSS 卫星定位状态（如 <code>3D Fix 12 Sats</code>）、黑匣子当前运行工况以及 MicroSD 卡剩余可用容量（如 <code>59626 MB Free</code>）。</li>
  <li><strong>多选与批量高速下载</strong>：点击复选框勾选一个或多个航段日志，点击 <code>📥 Download Selected</code>，浏览器将自动依次下载本地保存。</li>
  <li><strong>单键生成 Google Earth KML</strong>：若之前遗留的历史 CSV 尚未生成 KML，列表右侧将显示 <code>🗺️ To KML</code> 转换按钮，点击即可让 ESP32 在后台就地解析生成 <code>.kml</code> 文件。</li>
  <li><strong>安全物理删除</strong>：支持单文件删除或多选批量物理擦除，弹出红色二次防误触确认对话框，释放卡内存储空间。</li>
  <li><strong>下载完毕关机/关闭网络</strong>：文件传输完成后，再次按下设备键盘上的 <strong><code>Z</code></strong> 键即可彻底关闭 Wi-Fi 射频电路，恢复省电运行。</li>
</ul>

<!-- ================= SECTION 6: CSV SPEC ================= -->
<div class="page-break"></div>
<h1>6. 黑匣子 CSV 数据格式技术规范</h1>

<p>
  每条 CSV 记录频率为 10Hz（每秒采样 10 次），包含 19 项全息飞行航电参数：
</p>
<div class="kbd-box no-break">
Millis,Date,Time,Fix,Sats,HDOP,Lat,Lon,Alt_m,Speed_kmh,Course_deg,Roll_deg,Pitch_deg,Heading_deg,AccX_g,AccY_g,AccZ_g,GLoad,Bat_V
</div>

<h2>全参数技术规范定义表</h2>
<table class="no-break">
  <tr>
    <th style="width: 6%;">序号</th>
    <th style="width: 15%;">字段名称</th>
    <th style="width: 16%;">单位 / 格式</th>
    <th>详细定义与技术说明</th>
  </tr>
  <tr><td>1</td><td><code>Millis</code></td><td>毫秒 (ms)</td><td>系统开机单调递增硬件时间戳</td></tr>
  <tr><td>2</td><td><code>Date</code></td><td>YYYY-MM-DD</td><td>GPS UTC 国际标准公历日期（如 <code>2026-10-22</code>）</td></tr>
  <tr><td>3</td><td><code>Time</code></td><td>HH:MM:SS.mmm</td><td>GPS UTC 原子钟时间戳（如 <code>14:30:15.200</code>）</td></tr>
  <tr><td>4</td><td><code>Fix</code></td><td>整数 (0/1/2/3)</td><td>0=无定位, 1=时间有效, 2=2D平面定位, 3=3D三维空间定位</td></tr>
  <tr><td>5</td><td><code>Sats</code></td><td>颗</td><td>当前参与空间三维定位解算的有效卫星数（实测如 19 颗）</td></tr>
  <tr><td>6</td><td><code>HDOP</code></td><td>浮点数</td><td>水平精度几何稀释因子（数值越小精度越高，&lt; 1.5 极佳）</td></tr>
  <tr><td>7</td><td><code>Lat</code></td><td>浮点度数 (±90.0)</td><td>GPS 纬度（WGS-84 坐标系，北纬为正，南纬为负）</td></tr>
  <tr><td>8</td><td><code>Lon</code></td><td>浮点度数 (±180.0)</td><td>GPS 经度（WGS-84 坐标系，东经为正，西经为负）</td></tr>
  <tr><td>9</td><td><code>Alt_m</code></td><td>米 (m)</td><td>GPS 绝对海拔高度（MSL 椭球基准面高）</td></tr>
  <tr><td>10</td><td><code>Speed_kmh</code></td><td>公里/小时 (km/h)</td><td>GPS 实时高精度计算的地面速度</td></tr>
  <tr><td>11</td><td><code>Course_deg</code></td><td>度 (0.0~359.9)</td><td>GPS 地面航迹角（Ground Track 运动方向）</td></tr>
  <tr><td>12</td><td><code>Roll_deg</code></td><td>度 (±180.0)</td><td>惯性导航横滚坡度角（右坡度为正，左坡度为负）</td></tr>
  <tr><td>13</td><td><code>Pitch_deg</code></td><td>度 (±90.0)</td><td>惯性导航俯仰角（机头抬头为正，机头俯冲为负）</td></tr>
  <tr><td>14</td><td><code>Heading_deg</code></td><td>度 (0.0~359.9)</td><td>惯性导向方位角（机体轴线指向）</td></tr>
  <tr><td>15</td><td><code>AccX_g</code></td><td>g (重力加速度)</td><td>机身纵向（前后方向）加速度载荷</td></tr>
  <tr><td>16</td><td><code>AccY_g</code></td><td>g (重力加速度)</td><td>机身横向（左右侧滑）加速度载荷</td></tr>
  <tr><td>17</td><td><code>AccZ_g</code></td><td>g (重力加速度)</td><td>机身垂直向过载（水平平飞时标准读数约为 +1.0g）</td></tr>
  <tr><td>18</td><td><code>GLoad</code></td><td>g</td><td>合成总过载加速度（PFD 右下角 G 表读数）</td></tr>
  <tr><td>19</td><td><code>Bat_V</code></td><td>伏特 (V)</td><td>硬件测量的真实电池端电压（如 <code>4.15</code>）</td></tr>
</table>

<!-- ================= SECTION 7: BATTERY & CARE ================= -->
<div class="page-break"></div>
<h1>7. 电池电源管理与设备保养 (Battery & Care)</h1>

<div class="callout no-break">
  <div class="callout-title">🔋 硬件级高精度库仑计特性</div>
  本设备配备德州仪器 <strong>TI BQ27220</strong> 独立锂电池库仑计与 <strong>TI BQ25896</strong> 开关型充放电管理芯片，而非传统单片机粗糙的电阻分压 ADC 采集。无论处于放电还是充电，均能动态追踪真实开路电压（OCV）与电芯化学特性。
</div>

<ul class="no-break">
  <li><strong>USB 充电指示</strong>：
    <ul>
      <li>使用标配 USB Type-C 接口连接任何 5V/2A 手机充电器或机载航电 USB 口即可充电。</li>
      <li>插入充电后，屏幕右上角电压读数自动由白色切换为<strong>高亮鲜绿色</strong>（如实测 <code>4.15V 100%</code>）。</li>
    </ul>
  </li>
  <li><strong>低电量安全保护</strong>：
    <ul>
      <li>当电池电压降至 3.50V（剩余电量约 15%）时，屏幕右上角读数自动转为黄色告警。</li>
      <li>低于 3.40V（剩余 5%）时呈红色闪烁，此时请及时存盘降落并连接充电器，系统具备硬件级 3.0V 过放切断保护。</li>
    </ul>
  </li>
  <li><strong>长期闲置与 Ship Mode 运输断电</strong>：
    <ul>
      <li>若设备存放数周或数月不使用，请在停机时<strong>长按侧边实体 BOOT 键 2 秒以上</strong>。</li>
      <li>此操作将向 TI BQ25896 芯片发送 Ship Mode 指令，物理切断锂电池至主板电路的全部供电，<strong>整机漏电流降低至 26µA 极限低功耗</strong>，彻底防止电芯因自放电过放损坏。</li>
      <li>重新启用时，仅需连接 USB 充电线或按下电源开机键即可瞬间无缝唤醒。</li>
    </ul>
  </li>
</ul>

<!-- ================= SECTION 8: CHEATSHEET ================= -->
<h2>8. 快速操作备忘速查单 (Quick Cheatsheet)</h2>
<table class="no-break">
  <tr>
    <th style="width: 25%;">操作目标</th>
    <th style="width: 35%;">实体按键 / 操作方法</th>
    <th style="width: 40%;">屏幕反馈 / 状态</th>
  </tr>
  <tr>
    <td><strong>开启/停止飞行记录</strong></td>
    <td>单击键盘 <strong><code>Q</code></strong> 键 或 单击滚轮中键</td>
    <td>右上角在 <code>[* REC]</code>（红白闪烁）与 <code>[SD RDY]</code>（就绪）之间切换，停止自动生成 <code>.kml</code></td>
  </tr>
  <tr>
    <td><strong>开启/关闭机载 Wi-Fi</strong></td>
    <td>单击键盘 <strong><code>Z</code></strong> 键</td>
    <td>底栏左侧显示/隐藏绿色 <code>WIFI: 192.168.4.1</code></td>
  </tr>
  <tr>
    <td><strong>手机/电脑管理航迹</strong></td>
    <td>连接热点 <code>TLora-Flight-Data</code>，打开 <code>192.168.4.1</code></td>
    <td>进入暗黑座舱后台，多选批量下载 CSV/KML 或删除文件</td>
  </tr>
  <tr>
    <td><strong>姿态仪水平校零</strong></td>
    <td>将仪表放平，短按侧面 <strong>BOOT</strong> 实体键一次</td>
    <td>姿态俯仰角与坡度角立即校正为水平基准零点</td>
  </tr>
  <tr>
    <td><strong>深度关机断电</strong></td>
    <td>持续长按侧面 <strong>BOOT</strong> 实体键 2 秒以上</td>
    <td>屏幕熄灭，进入 26µA 深度断电 Ship Mode 保护</td>
  </tr>
</table>

</body>
</html>
"""

html_path = os.path.join(manual_dir, "User_Manual.html")
with open(html_path, "w", encoding="utf-8") as f:
    f.write(html_content)

print(f"HTML manual generated successfully: {html_path}")
