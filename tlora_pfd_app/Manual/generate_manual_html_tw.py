# -*- coding: utf-8 -*-
"""
Generate a beautiful, print-optimized HTML and PDF User Manual in Traditional Chinese (Taiwan)
for LilyGo T-LoRa Pager PFD & FDR.
"""

import os
import sys
import base64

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
b64_annotated_tw = get_base64_image("pfd_display_annotated_tw.jpg")
b64_real = get_base64_image("real_pfd_display.jpg")
b64_vector_ui = get_base64_image("pfd_display_ui.png")
b64_kml = get_base64_image("google_earth_track.jpg")
b64_web = get_base64_image("web_manager_ui.png")

html_content = f"""<!DOCTYPE html>
<html lang="zh-TW">
<head>
<meta charset="UTF-8">
<title>LilyGo T-LoRa Pager 航空主飛行顯示器與記錄器使用說明書 (正體中文版)</title>
<style>
  @page {{
    size: A4 portrait;
    margin: 18mm 16mm 18mm 16mm;
  }}

  * {{
    box-sizing: border-box;
  }}

  body {{
    font-family: -apple-system, BlinkMacSystemFont, "Microsoft JhengHei", "微軟正黑體", "PingFang TC", "Hiragino Sans TC", "Noto Sans TC", sans-serif;
    color: #1e293b;
    background: #ffffff;
    line-height: 1.5;
    font-size: 10pt;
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
    margin: 10px 0 14px 0;
    font-size: 8.8pt;
  }}

  th {{
    background: #0f172a;
    color: #f8fafc;
    font-weight: 600;
    text-align: left;
    padding: 5px 8px;
    border: 1px solid #334155;
  }}

  td {{
    padding: 4px 8px;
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
    gap: 12px;
    margin: 14px 0 20px 0;
  }}

  .feature-card {{
    background: #f8fafc;
    border: 1px solid #e2e8f0;
    border-radius: 6px;
    padding: 12px;
  }}
  .feature-card-title {{
    font-weight: 700;
    color: #0f172a;
    margin-bottom: 4px;
    font-size: 10pt;
  }}
  .feature-card-desc {{
    font-size: 8.5pt;
    color: #475569;
    line-height: 1.45;
  }}

  /* Keyboard Diagram Box */
  .kbd-box {{
    background: #0f172a;
    color: #38bdf8;
    border-radius: 6px;
    padding: 12px 16px;
    font-family: "Consolas", monospace;
    font-size: 8.5pt;
    line-height: 1.5;
    margin: 12px 0;
    overflow-x: auto;
    border: 1px solid #334155;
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
    <div class="cover-subtitle">航空主飛行顯示器 (PFD) 與飛行資料記錄器 (FDR)</div>
    <div class="badge-row">
      <span class="badge">Garmin 玻璃座艙風格</span>
      <span class="badge">Bosch BHI260AP 硬體姿態融合</span>
      <span class="badge">u-blox MIA-M10Q 多星定位</span>
      <span class="badge">10Hz 航電黑盒子記錄</span>
      <span class="badge">Google Earth 3D 軌跡</span>
      <span class="badge">Wi-Fi 離線無線管理</span>
    </div>
  </div>

  <div class="cover-hero">
    <img src="{b64_cockpit}" alt="LilyGo PFD Cockpit View">
  </div>

  <div class="cover-footer">
    <div class="cover-meta-item">
      <span class="cover-meta-label">文件編號 / 型號</span>
      <span class="cover-meta-val">MAN-TLORA-PFD-2026-TW</span>
    </div>
    <div class="cover-meta-item">
      <span class="cover-meta-label">韌體版本</span>
      <span class="cover-meta-val">v1.2.0 (Release)</span>
    </div>
    <div class="cover-meta-item">
      <span class="cover-meta-label">系統硬體</span>
      <span class="cover-meta-val">ESP32-S3 / BQ27220 / BHI260AP</span>
    </div>
    <div class="cover-meta-item">
      <span class="cover-meta-label">發布日期</span>
      <span class="cover-meta-val">2026 年 10 月 (正體中文版)</span>
    </div>
  </div>
</div>

<!-- ================= SECTION 1: PRODUCT OVERVIEW ================= -->
<h1>1. 產品概述 (Product Overview)</h1>
<p>
  <strong>LilyGo T-LoRa Pager 航空主飛行顯示器 (PFD) 與黑盒子資料記錄器</strong> 是一款專為通用航空（General Aviation）、輕型運動飛機、超輕型動力傘、無動力滑翔機、無人機地面測控站及專業飛行模擬器設計的可攜式多功能航空電子儀表系統。
</p>
<p>
  系統依託高效能 <strong>ESP32-S3 雙核心 240MHz</strong> 處理器，原生融合 <strong>Bosch BHI260AP 智慧型六軸 IMU</strong>（內建 32 位元獨立 FPU 執行姿態融合演算法）與 <strong>u-blox MIA-M10Q</strong> 工業級多星高精度 GNSS 定位接收機。配備 2.33 吋 480×222 高畫質全彩 IPS 寬螢幕，實現 30FPS 超平滑的民航與通用航空玻璃座艙儀表顯示；支援將 19 項全息飛行參數高速寫入 MicroSD 卡，降落關車時自動生成支援 Google Earth 的 3D 立體巡航光帶航跡，並支援一鍵開啟 Wi-Fi 網頁端管理。
</p>

<div class="feature-grid no-break">
  <div class="feature-card">
    <div class="feature-card-title">🛩️ Garmin 玻璃座艙風格 PFD</div>
    <div class="feature-card-desc">30 FPS 高訊框率平滑地平儀、俯仰階梯線、坡度弧度、空速帶（節 Knots）、高度帶（英尺 MSL）、垂直升降速度（VSI）、360° 航向羅盤帶與側滑協調球。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">🧭 硬體級姿態解算 (BHI260AP)</div>
    <div class="feature-card-desc">晶片內建融合演算法，100Hz 無延遲四元數姿態輸出，抗劇烈震動顛簸干擾，支援一鍵水平基準校零（Attitude Trim）。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">🛰️ 多星高精度定位 (MIA-M10Q)</div>
    <div class="feature-card-desc">GPS、北斗 BDS、Galileo、QZSS 四星並發定位，Core 0 獨立執行緒與 4KB 緩衝接收，零封包遺失，精確同步 UTC 原子鐘。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">⏺️ 按鍵 Q 黑盒子 + 3D KML</div>
    <div class="feature-card-desc">開機 <code>[SD RDY]</code> 待命防碎片；按 Q 開啟 10Hz 航電記錄；停止時自動生成帶起落標繪與 3D 幕牆的 Google Earth KML 檔案。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">📶 按鍵 Z Wi-Fi 離線管理員</div>
    <div class="feature-card-desc">免拔卡無線傳輸，智慧型手機/筆記型電腦連線機載熱點即開即查，支援航跡多選下載、批次刪除與單鍵後台生成 KML。</div>
  </div>
  <div class="feature-card">
    <div class="feature-card-title">🔋 硬體級高精度庫侖計</div>
    <div class="feature-card-desc">TI BQ27220 獨立庫侖計 + BQ25896 PMIC，精準顯示真實電壓 (V) 與剩餘百分比，充電高亮綠色指示，支援 26µA 深度關機。</div>
  </div>
</div>

<!-- ================= SECTION 2: HARDWARE SPECS ================= -->
<div class="page-break"></div>
<h1>2. 硬體規格與機身按鍵 (Hardware Specs & Controls)</h1>

<h2>2.1 硬體規格參數表</h2>
<table class="no-break">
  <tr>
    <th style="width: 25%;">硬體模組</th>
    <th style="width: 35%;">硬體型號 / 規格參數</th>
    <th style="width: 40%;">功能與技術亮點</th>
  </tr>
  <tr>
    <td><strong>核心主控</strong></td>
    <td>ESP32-S3 雙核心 Xtensa LX7 @ 240MHz</td>
    <td>16MB Flash, 8MB PSRAM（支援 DMA 視訊記憶體加速，雙核心分離並發調度）</td>
  </tr>
  <tr>
    <td><strong>顯示螢幕</strong></td>
    <td>2.33 吋 IPS 彩色顯示螢幕 (ST7796)</td>
    <td>解析度 480 × 222 像素，60Hz 驅動，16 段背光無段調節</td>
  </tr>
  <tr>
    <td><strong>姿態感測器 (IMU)</strong></td>
    <td>Bosch BHI260AP 智慧感測器系統</td>
    <td>6 軸低功耗慣導單元，整合 32 位元 FPU 硬體解算四元數與空間姿態</td>
  </tr>
  <tr>
    <td><strong>定位模組 (GNSS)</strong></td>
    <td>u-blox MIA-M10Q 工業級晶片</td>
    <td>支援 GPS / BDS / Galileo / QZSS，38400 高傳輸速率低延遲資料流</td>
  </tr>
  <tr>
    <td><strong>儲存介面</strong></td>
    <td>MicroSD (TF) 自彈式插槽</td>
    <td>FAT32 檔案系統，實測相容 16GB ~ 128GB Class 10 / U1 / U3 高速記憶卡</td>
  </tr>
  <tr>
    <td><strong>電源管理與庫侖計</strong></td>
    <td>TI BQ25896 (PMIC) + TI BQ27220 (Gauge)</td>
    <td>高精度鋰電池庫侖計，動態真實端電壓/SOC測量，快速充電管理</td>
  </tr>
  <tr>
    <td><strong>人機互動按鍵</strong></td>
    <td>40 鍵全功能 QWERTY 鍵盤 + 旋轉編碼器</td>
    <td>TCA8418 I2C 矩陣擴展掃描晶片，滾輪支援中鍵點擊，獨立 BOOT 實體鍵</td>
  </tr>
  <tr>
    <td><strong>無線網路</strong></td>
    <td>2.4GHz Wi-Fi (802.11 b/g/n)</td>
    <td>SoftAP 獨立機載熱點，免路由器直連，內建輕量化 Web 伺服器</td>
  </tr>
</table>

<div class="page-break"></div>
<h2>2.2 實體按鍵功能定義與配置</h2>
<div class="no-break" style="text-align: center; margin: 12px 0 16px 0;">
  <img src="{b64_hardware}" class="manual-img" style="max-height: 112mm; width: auto; max-width: 95%; border: 1px solid #cbd5e1; border-radius: 12px; box-shadow: 0 8px 24px -4px rgba(0, 0, 0, 0.15);" alt="LilyGo T-LoRa Pager Hardware Overview">
  <div class="img-caption">圖 2-1: LilyGo T-LoRa Pager 整機物理形態（雙高增益天線、QWERTY 全鍵盤與旋轉滾輪編碼器）</div>
</div>

<ul class="no-break" style="line-height: 1.7; font-size: 10pt;">
  <li><strong>鍵盤按鍵 <code>Q</code></strong>：<strong>飛行資料記錄 開/關 (Record Toggle)</strong>
    <ul>
      <li>按下觸發：開始以 10Hz 寫入 MicroSD 卡，螢幕右上角進入 <code>[* REC]</code> 紅白交替閃爍狀態。</li>
      <li>再次按下：停止記錄並安全關閉 CSV 檔案，<strong>系統立即在後台自動轉換生成 Google Earth 3D 軌跡 <code>.kml</code> 檔案</strong>，螢幕恢復為 <code>[SD RDY]</code> 待命。</li>
    </ul>
  </li>
  <li><strong>鍵盤按鍵 <code>Z</code></strong>：<strong>Wi-Fi 熱點 開/关 (Wi-Fi AP Toggle)</strong>
    <ul>
      <li>按下觸發：啟動機載 SoftAP 熱點（<code>TLora-Flight-Data</code>），底欄左側高亮顯示綠色 <code>WIFI: 192.168.4.1</code>。</li>
      <li>再次按下：完全關閉 Wi-Fi 射頻電路，節省機載電量，底欄提示消失。</li>
    </ul>
  </li>
  <li><strong>滾輪中鍵 (ROTARY_C)</strong>：按下滾輪中鍵等同於鍵盤按鍵 <code>Q</code>，單手盲操快速啟閉記錄。</li>
  <li><strong>側邊實體 BOOT 鍵 (GPIO 0)</strong>：
    <ul>
      <li><strong>短按 (&lt; 2 秒)</strong>：<strong>姿態基準校零 (Attitude Trim)</strong>。將當前手持或固定支架的傾角校準為水平姿態基準（Pitch=0°, Roll=0°）。</li>
      <li><strong>長按 (&ge; 2 秒)</strong>：<strong>深度關機 (Ship Mode)</strong>。觸發 TI BQ25896 電源晶片切斷主迴路供電，待機電流僅 26µA。</li>
    </ul>
  </li>
</ul>

<!-- ================= SECTION 3: PFD DISPLAY INTERFACE ================= -->
<div class="page-break"></div>
<h1>3. PFD 顯示介面詳解 (PFD Display Breakdown)</h1>

<p>
  系統螢幕採用標準 480 × 222 像素解析度，版面配置嚴格遵循民用航空玻璃座艙規範。系統運行狀態實拍圖與 1:1 高精度向量還原圖如下：
</p>

<h2>3.1 真實硬體實測照片 (Actual Device Photograph)</h2>
<div class="no-break" style="text-align: center; margin: 8px 0;">
  <img src="{b64_real}" class="manual-img" style="max-height: 64mm; width: auto; max-width: 100%;" alt="Real PFD Photo">
  <div class="img-caption">圖 3-1: LilyGo T-LoRa Pager 真實機載螢幕實測拍攝圖（加粗橙紅空速窗與青色單位徽章）</div>
</div>

<h2>3.2 PFD 高精度向量介面 1:1 模擬還原圖 (Vector Simulation)</h2>
<div class="no-break" style="text-align: center; margin: 8px 0;">
  <img src="{b64_vector_ui}" class="manual-img" style="max-height: 64mm; width: auto; max-width: 100%; border: 1px solid #334155; box-shadow: 0 4px 14px rgba(0,0,0,0.2);" alt="PFD Vector Graphic 1:1 Rendering">
  <div class="img-caption">圖 3-2: PFD 高精度向量介面 1:1 完整模擬還原圖（超高畫質無損向量渲染，完美還原實機配置）</div>
</div>

<div class="page-break"></div>
<h2>3.3 實測介面詳細標註圖 (Annotated Interface Breakdown)</h2>
<div class="no-break" style="text-align: center;">
  <img src="{b64_annotated_tw}" class="manual-img" style="width: 100%; max-height: 100mm;" alt="PFD Annotated Interface Traditional Chinese">
  <div class="img-caption">圖 3-3: PFD 主飛行儀表介面核心參數分區詳細標註圖（臺灣正體中文版）</div>
</div>

<h2>3.4 介面功能分區深入說明</h2>

<h3>① 頂部狀態列 (Top Status Bar)</h3>
<ul>
  <li><strong>GNSS 衛星與定位狀態（標註 ①）</strong>：
    <ul>
      <li><strong>實測顯示</strong>：黃色 <code>GPS RX* (19S) NO_FIX</code>。表示接收機正以 38400 傳輸速率正常接收星曆（<code>*</code> 閃爍），當前天線已捕獲 19 顆衛星，正等待星曆空間解算。</li>
      <li><strong>定位鎖定</strong>：完成 3D 解算後自動轉為鮮綠色 <code>GPS 3D (19S) HDOP:1.1</code>，同時顯示幾何精度因子。</li>
      <li><strong>無天線或故障</strong>：紅色顯示 <code>GPS: NO SIGNAL</code>。</li>
    </ul>
  </li>
  <li><strong>國際標準協調時間（標註 ④）</strong>：實測顯示 <code>22:34:35 UTC</code>，由 GPS 衛星原子鐘高精度同步，永不漂移；首次定位前顯示開機運行時長 <code>+HH:MM:SS RUN</code>。</li>
  <li><strong>MicroSD 黑盒子狀態（標註 ⑤）</strong>：
    <ul>
      <li><code>[SD RDY]</code>（綠色）：記憶卡就緒待命，不記錄空轉資料，保護記憶卡壽命。</li>
      <li><code>[* REC]</code>（紅白閃爍）：處於 10Hz 高速記錄中。</li>
      <li><code>[NO SD]</code>（黃色）：未插卡或掛載失敗。</li>
    </ul>
  </li>
  <li><strong>高精度電池計測（標註 ⑥）</strong>：實測顯示 <code>4.15V 100%</code>。由板載 TI BQ27220 獨立庫侖計量測真實端電壓與荷電狀態；<strong>接入 USB 充電時自動切換為鮮綠色高亮顯示</strong>；電量低於 20% 時變黃警報。</li>
</ul>

<h3>② 姿態儀中心區域 (Attitude Sphere)</h3>
<ul>
  <li><strong>微型飛機姿態基準符號（標註 ⑨）</strong>：中央鮮黃色固定雙翼（兩端下垂折角）與中心正方十字準心，代表機頭機身對稱軸線。</li>
  <li><strong>俯仰階梯標尺 Pitch Ladder（標註 ③）</strong>：地平線上下每隔 5° 設水平橫線，標註 <code>10</code>、<code>20</code> 仰角/俯角度數，由 BHI260AP 晶片無延遲硬體解算。</li>
  <li><strong>滾轉坡度圓弧標尺（標註 ⑧）</strong>：上方圓弧設有 0°、10°、20°、30°、45°、60° 航空標準坡度刻度，頂部白色倒三角零位游標指示當前坡度橫滾傾角。</li>
</ul>

<h3>③ 左右滾動帶與垂直升降表 (Speed, Altitude & VSI)</h3>
<ul>
  <li><strong>動態空速滾動帶（標註 ②）</strong>：左側垂直滾動帶，刻度步長 10 Knots 與 5 Knots。中央配備高反差純黑底色與三層加粗立體橙紅色（Vivid Orange-Red <code>#FF5500</code>）外框 <code>[ 0 ]</code>（字型與顯示框加大 50%，採用 size 3 大字型加粗繪製），右側帶延伸至姿態儀交界的 Garmin G1000 風格橙紅色指引箭頭與白色基準刻標，支援讀數動態智慧居中；底部配備加大 100%（size 2 大字型）的高對比度航空青色徽章窗標示海浬節單位 <code>KTS</code>。</li>
  <li><strong>動態高度滾動帶（標註 ⑦）</strong>：右側垂直滾動帶，刻度步長 100 英尺，中央鮮綠色外框顯示當前海拔絕對高度 <code>[ 0 ]</code>，底部配備加大 100%（size 2 大字型）的高對比度航空青色徽章窗標示英尺單位 <code>FT</code>。</li>
  <li><strong>垂直升降速度表 VSI（標註 ⑬）</strong>：高度帶內側直條柱狀表，飛機爬升時綠色向上伸展，下降時琥珀色向下延伸（量程 ±2000 ft/min）。</li>
</ul>

<h3>④ 底部航向羅盤滾條與狀態列 (Heading Tape & Bottom Bar)</h3>
<ul>
  <li><strong>航向羅盤滾動條（標註 ⑩）</strong>：底部橫貫全螢幕的 360° 航向刻度帶，實測顯示 <code>34</code>、<code>35</code>、<code>N</code>（正北 000°）、<code>01</code>、<code>04</code>、<code>05</code>、<code>06</code>、<code>07</code> 等刻度。中央黃色方框指示當前實際航向 <code>[ 023* ]</code>（寬度 96 像素，採用 2 倍加重字型，加大 100%），帶正上方黃色三角形航向指引標（Lubber line）。採用航向極性反轉與 +90° 橫螢幕座艙安裝角補償演算法（右轉順時針航向遞增向東 090°，左轉逆時針向西 270°），保證慣導與 GPS 地面航跡嚴格統一。</li>
  <li><strong>即時 G 值過載表（標註 ⑪）</strong>：右下角實測顯示 <code>G: 1.00</code>，平飛為 1.00G，發生機動或劇烈氣流顛簸超過 2.0G 時數值自動呈現黃色警報。</li>
  <li><strong>底欄狀態提示區（標註 ⑫）</strong>：按下按鍵 <code>Z</code> 開啟 Wi-Fi 後，左下角顯示綠色 <code>WIFI: 192.168.4.1</code>；關閉 Wi-Fi 記錄時顯示已儲存訊框數 <code>LOGS: 1250</code>。</li>
</ul>

<!-- ================= SECTION 4: DATA LOGGING & KML ================= -->
<div class="page-break"></div>
<h1>4. 飛行資料記錄與 Google Earth KML 匯出指南</h1>

<div class="no-break">
  <img src="{b64_kml}" class="manual-img" alt="Google Earth 3D Flight Track">
  <div class="img-caption">圖 4-1: 自動生成的 3D Extrusion 立體巡航光帶與起降標繪在 Google Earth 中的真實呈現</div>
</div>

<h2>4.1 按鍵 “Q” 的運作機制與邏輯</h2>
<ol>
  <li><strong>開機就緒待命</strong>：系統開機預設處於 <code>[SD RDY]</code> 狀態，不自動開始記錄，徹底避免生成停機坪上的無效碎片檔案。</li>
  <li><strong>啟動記錄</strong>：滑行起飛前，輕按鍵盤 <strong><code>Q</code></strong> 鍵（或按下滾輪中鍵）。螢幕右上角立即切換為紅色閃爍的 <code>[* REC]</code>，系統在 MicroSD 卡 <code>/flight_logs</code> 目錄下自動建立檔案，如 <code>FLIGHT_20261022_143000.csv</code>。</li>
  <li><strong>停止記錄並自動轉存 KML</strong>：降落滑出跑道後，再次輕按 <strong><code>Q</code></strong> 鍵。系統立即關閉 CSV 控點並刷寫實體磁區，螢幕恢復 <code>[SD RDY]</code>；<strong>核心亮點：ESP32 立即無縫啟動串流轉換器，瞬間生成同名 <code>.kml</code> 3D 軌跡檔案</strong>（如 <code>FLIGHT_20261022_143000.kml</code>）。</li>
</ol>

<h2>4.2 Google Earth 3D 軌跡規範亮點</h2>
<ul>
  <li><strong>3D 懸浮立體幕牆 (Extrusion)</strong>：完全採用 OpenGIS KML 2.2 規範中的 <code>&lt;extrude&gt;1&lt;/extrude&gt;</code> 與 <code>&lt;altitudeMode&gt;absolute&lt;/altitudeMode&gt;</code>，空中呈現金色發光軌跡帶，地面投射半透明垂直投影幕簾，立體航高直觀清晰。</li>
  <li><strong>起飛與著陸航路點標繪</strong>：
    <ul>
      <li><strong>起飛標繪</strong>：插入綠色水滴標繪 <code>Takeoff / Start</code>，記錄起飛時刻與海拔高度。</li>
      <li><strong>著陸標繪</strong>：插入紅色水滴標繪 <code>Touchdown / End</code>，包含飛行總時長、最高巡航高度、最大地速與有效取樣點統計。</li>
    </ul>
  </li>
</ul>

<!-- ================= SECTION 5: WI-FI FILE MANAGER ================= -->
<div class="page-break"></div>
<h1>5. Wi-Fi 無線檔案管理員操作指南</h1>

<p>
  無需攜帶讀卡機或拔插 MicroSD 卡，飛行結束後使用智慧型手機、iPad 或筆記型電腦即可無線檢視、下載與管理飛行資料。
</p>

<h2>5.1 連線與存取步驟</h2>
<ol>
  <li><strong>開啟無線</strong>：在設備鍵盤上按下按鍵 <strong><code>Z</code></strong>，螢幕左下角亮起綠色提示：<code>WIFI: 192.168.4.1</code>。</li>
  <li><strong>連線熱點</strong>：智慧型手機/筆電搜尋並連線機載無線 Wi-Fi：
    <ul>
      <li><strong>網路名稱 (SSID)</strong>：<code>TLora-Flight-Data</code></li>
      <li><strong>連線密碼</strong>：<code>12345678</code></li>
    </ul>
  </li>
  <li><strong>打開網頁</strong>：在 Safari、Chrome 或 Edge 瀏覽器中輸入 <code>http://192.168.4.1</code>（或 <code>http://tlora-pfd.local</code>），即可進入機載暗黑座艙風格管理控制台。</li>
</ol>

<h2>5.2 網頁管理功能與實測介面</h2>
<div class="no-break" style="text-align: center; margin: 10px 0;">
  <img src="{b64_web}" class="manual-img" style="max-height: 65mm; width: auto; max-width: 100%; border: 1px solid #334155; border-radius: 8px; box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.3);" alt="LilyGo Wi-Fi Web Flight Data Manager">
  <div class="img-caption">圖 5-1: 瀏覽器端內建無線飛行資料管理員實測介面（支援遙測儀表、檔案多選批次下載與一鍵 KML 轉換）</div>
</div>

<ul class="no-break">
  <li><strong>頂部即時遙測儀表盤</strong>：即時顯示機載端電池電壓與 SOC 電量（如 <code>3.89V 83%</code>）、GNSS 衛星定位狀態（如 <code>3D Fix 12 Sats</code>）、黑盒子當前運作工況以及 MicroSD 卡剩餘可用容量（如 <code>59626 MB Free</code>）。</li>
  <li><strong>多選與批次高速下載</strong>：點選核取方塊勾選一個或多個航段日誌，點擊 <code>📥 Download Selected</code>，瀏覽器將自動依序下載本地儲存。</li>
  <li><strong>單鍵生成 Google Earth KML</strong>：若之前遺留的歷史 CSV 尚未生成 KML，列表右側將顯示 <code>🗺️ To KML</code> 轉換按鈕，點擊即可讓 ESP32 在後台原地解析生成 <code>.kml</code> 檔案。</li>
  <li><strong>安全實體刪除</strong>：支援單一檔案刪除或多選批次實體清除，彈出紅色二次防誤觸確認對話方塊，釋放卡內儲存空間。</li>
  <li><strong>下載完畢關機/關閉網路</strong>：檔案傳輸完成後，再次按下設備鍵盤上的 <strong><code>Z</code></strong> 鍵即可徹底關閉 Wi-Fi 射頻電路，恢復省電運作。</li>
</ul>

<!-- ================= SECTION 6: CSV SPEC ================= -->
<div class="page-break"></div>
<h1>6. 黑盒子 CSV 資料格式技術規範</h1>

<p>
  每條 CSV 記錄頻率為 10Hz（每秒取樣 10 次），包含 19 項全息飛行航電參數：
</p>
<div class="kbd-box no-break">
Millis,Date,Time,Fix,Sats,HDOP,Lat,Lon,Alt_m,Speed_kmh,Course_deg,Roll_deg,Pitch_deg,Heading_deg,AccX_g,AccY_g,AccZ_g,GLoad,Bat_V
</div>

<h2>全參數技術規範定義表</h2>
<table class="no-break">
  <tr>
    <th style="width: 6%;">序號</th>
    <th style="width: 15%;">欄位名稱</th>
    <th style="width: 16%;">單位 / 格式</th>
    <th>詳細定義與技術說明</th>
  </tr>
  <tr><td>1</td><td><code>Millis</code></td><td>毫秒 (ms)</td><td>系統開機單調遞增硬體時間戳記</td></tr>
  <tr><td>2</td><td><code>Date</code></td><td>YYYY-MM-DD</td><td>GPS UTC 國際標準公曆日期（如 <code>2026-10-22</code>）</td></tr>
  <tr><td>3</td><td><code>Time</code></td><td>HH:MM:SS.mmm</td><td>GPS UTC 原子鐘時間戳記（如 <code>14:30:15.200</code>）</td></tr>
  <tr><td>4</td><td><code>Fix</code></td><td>整數 (0/1/2/3)</td><td>0=無定位, 1=時間有效, 2=2D平面定位, 3=3D三維空間定位</td></tr>
  <tr><td>5</td><td><code>Sats</code></td><td>顆</td><td>當前參與空間三維定位解算的有效衛星數（實測如 19 顆）</td></tr>
  <tr><td>6</td><td><code>HDOP</code></td><td>浮點數</td><td>水平精度幾何稀釋因子（數值越小精度越高，&lt; 1.5 極佳）</td></tr>
  <tr><td>7</td><td><code>Lat</code></td><td>浮點度數 (±90.0)</td><td>GPS 緯度（WGS-84 座標系，北緯為正，南緯為負）</td></tr>
  <tr><td>8</td><td><code>Lon</code></td><td>浮點度数 (±180.0)</td><td>GPS 經度（WGS-84 座標系，東經為正，西經為負）</td></tr>
  <tr><td>9</td><td><code>Alt_m</code></td><td>公尺 (m)</td><td>GPS 絕對海拔高度（MSL 橢球基準面高）</td></tr>
  <tr><td>10</td><td><code>Speed_kmh</code></td><td>公里/小時 (km/h)</td><td>GPS 即時高精度計算的地面速度</td></tr>
  <tr><td>11</td><td><code>Course_deg</code></td><td>度 (0.0~359.9)</td><td>GPS 地面航跡角（Ground Track 運動方向）</td></tr>
  <tr><td>12</td><td><code>Roll_deg</code></td><td>度 (±180.0)</td><td>慣性導航橫滾坡度角（右坡度為正，左坡度為負）</td></tr>
  <tr><td>13</td><td><code>Pitch_deg</code></td><td>度 (±90.0)</td><td>慣性導航俯仰角（機頭抬頭為正，機頭俯衝為負）</td></tr>
  <tr><td>14</td><td><code>Heading_deg</code></td><td>度 (0.0~359.9)</td><td>慣性導向方位角（機體軸線指向）</td></tr>
  <tr><td>15</td><td><code>AccX_g</code></td><td>g (重力加速度)</td><td>機身縱向（前後方向）加速度負載</td></tr>
  <tr><td>16</td><td><code>AccY_g</code></td><td>g (重力加速度)</td><td>機身橫向（左右側滑）加速度負載</td></tr>
  <tr><td>17</td><td><code>AccZ_g</code></td><td>g (重力加速度)</td><td>機身垂直向過載（水平平飛時標準讀數約為 +1.0g）</td></tr>
  <tr><td>18</td><td><code>GLoad</code></td><td>g</td><td>合成總過載加速度（PFD 右下角 G 表讀數）</td></tr>
  <tr><td>19</td><td><code>Bat_V</code></td><td>伏特 (V)</td><td>硬體量測的真實電池端電壓（如 <code>4.15</code>）</td></tr>
</table>

<!-- ================= SECTION 7: BATTERY & CARE ================= -->
<div class="page-break"></div>
<h1>7. 電池電源管理與設備保養 (Battery & Care)</h1>

<div class="callout no-break">
  <div class="callout-title">🔋 硬體級高精度庫侖計特性</div>
  本設備配備德州儀器 <strong>TI BQ27220</strong> 獨立鋰電池庫侖計與 <strong>TI BQ25896</strong> 開關型充放電管理晶片，而非傳統單晶片粗糙的電阻分壓 ADC 取樣。無論處於放電還是充電，均能動態追蹤真實開路電壓（OCV）與電芯化學特性。
</div>

<ul class="no-break">
  <li><strong>USB 充電指示</strong>：
    <ul>
      <li>使用標配 USB Type-C 介面連接任何 5V/2A 手機充電器或機載航電 USB 埠即可充電。</li>
      <li>插入充電後，螢幕右上角電壓讀數自動由白色切換為<strong>高亮鮮綠色</strong>（如實測 <code>4.15V 100%</code>）。</li>
    </ul>
  </li>
  <li><strong>低電量安全保護</strong>：
    <ul>
      <li>當電池電壓降至 3.50V（剩餘電量約 15%）時，螢幕右上角讀數自動轉為黃色警報。</li>
      <li>低於 3.40V（剩餘 5%）時呈紅色閃爍，此時請及時存檔降落並連線充電器，系統具備硬體級 3.0V 過放切斷保護。</li>
    </ul>
  </li>
  <li><strong>長期閒置與 Ship Mode 運輸斷電</strong>：
    <ul>
      <li>若設備存放數週或數月不使用，請在停機時<strong>長按側邊實體 BOOT 鍵 2 秒以上</strong>。</li>
      <li>此操作將向 TI BQ25896 晶片發送 Ship Mode 指令，實體切斷鋰電池至主機板電路的全部供電，<strong>整機漏電流降低至 26µA 極限低功耗</strong>，徹底防止電芯因自放電過放損壞。</li>
      <li>重新啟用時，僅需連線 USB 充電線或按下電源開機鍵即可瞬間無縫喚醒。</li>
    </ul>
  </li>
</ul>

<!-- ================= SECTION 8: CHEATSHEET ================= -->
<h2>8. 快速操作備忘速查表 (Quick Cheatsheet)</h2>
<table class="no-break">
  <tr>
    <th style="width: 25%;">操作目標</th>
    <th style="width: 35%;">實體按鍵 / 操作方法</th>
    <th style="width: 40%;">螢幕回饋 / 狀態</th>
  </tr>
  <tr>
    <td><strong>開啟/停止飛行記錄</strong></td>
    <td>按一下鍵盤 <strong><code>Q</code></strong> 鍵 或 按一下滾輪中鍵</td>
    <td>右上角在 <code>[* REC]</code>（紅白閃爍）與 <code>[SD RDY]</code>（就緒）之間切換，停止時自動生成 <code>.kml</code></td>
  </tr>
  <tr>
    <td><strong>開啟/關閉機載 Wi-Fi</strong></td>
    <td>按一下鍵盤 <strong><code>Z</code></strong> 鍵</td>
    <td>底欄左側顯示/隱藏綠色 <code>WIFI: 192.168.4.1</code></td>
  </tr>
  <tr>
    <td><strong>手機/電腦管理航跡</strong></td>
    <td>連線熱點 <code>TLora-Flight-Data</code>，開啟 <code>192.168.4.1</code></td>
    <td>進入暗黑座艙後台，多選批次下載 CSV/KML 或刪除檔案</td>
  </tr>
  <tr>
    <td><strong>姿態儀水平校零</strong></td>
    <td>將儀表放平，短按側面 <strong>BOOT</strong> 實體鍵一次</td>
    <td>姿態俯仰角與坡度角立即校正為水平基準零點</td>
  </tr>
  <tr>
    <td><strong>深度關機斷電</strong></td>
    <td>持續長按側面 <strong>BOOT</strong> 實體鍵 2 秒以上</td>
    <td>螢幕熄滅，進入 26µA 深度斷電 Ship Mode 保護</td>
  </tr>
</table>

</body>
</html>
"""

html_path = os.path.join(manual_dir, "User_Manual_TW.html")
with open(html_path, "w", encoding="utf-8") as f:
    f.write(html_content)

print(f"Taiwan Traditional Chinese HTML manual generated successfully: {html_path}")
