# -*- coding: utf-8 -*-
"""
Generate ultra-high-precision vector (SVG) and high-res rendered (PNG) graphic
of the LilyGo T-LoRa Pager PFD screen, exactly matching the real hardware photo and design specs.
"""

import os
import pymupdf

def create_pfd_vector_svg(output_svg_path):
    svg_content = '''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 480 222" width="1920" height="888" style="background:#000000; font-family:-apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, 'Courier New', monospace; font-weight:bold;">

  <!-- ================= 1. ATTITUDE HORIZON SPHERE (x:72-408, y:22-196) ================= -->
  <!-- Sky (Upper half, cy=109, solid vivid aviation blue) -->
  <rect x="72" y="22" width="336" height="87" fill="#0050eb"/>
  <!-- Ground (Lower half, solid cockpit khaki/brown) -->
  <rect x="72" y="109" width="336" height="87" fill="#524f43"/>
  
  <!-- Horizon Line -->
  <line x1="72" y1="109" x2="408" y2="109" stroke="#ffffff" stroke-width="1.8"/>

    <!-- Roll Scale Arc (Radius = 75, Center: 240, 109) -->
    <path d="M 175.05 71.5 A 75 75 0 0 1 304.95 71.5" fill="none" stroke="#ffffff" stroke-width="1.2" stroke-opacity="0.85"/>
    
    <!-- Roll Scale Ticks (0, +/-10, +/-20, +/-30, +/-45, +/-60) -->
    <!-- 0 deg (top) -->
    <line x1="240" y1="34" x2="240" y2="27" stroke="#ffffff" stroke-width="1.6"/>
    <!-- +10 deg -->
    <line x1="253.0" y1="35.1" x2="254.8" y2="30.2" stroke="#ffffff" stroke-width="1.2"/>
    <!-- -10 deg -->
    <line x1="227.0" y1="35.1" x2="225.2" y2="30.2" stroke="#ffffff" stroke-width="1.2"/>
    <!-- +20 deg -->
    <line x1="265.6" y1="38.5" x2="269.1" y2="33.8" stroke="#ffffff" stroke-width="1.2"/>
    <!-- -20 deg -->
    <line x1="214.4" y1="38.5" x2="210.9" y2="33.8" stroke="#ffffff" stroke-width="1.2"/>
    <!-- +30 deg (major) -->
    <line x1="277.5" y1="44.0" x2="282.5" y2="40.0" stroke="#ffffff" stroke-width="1.6"/>
    <!-- -30 deg (major) -->
    <line x1="202.5" y1="44.0" x2="197.5" y2="40.0" stroke="#ffffff" stroke-width="1.6"/>
    <!-- +45 deg -->
    <line x1="293.0" y1="55.9" x2="299.4" y2="53.4" stroke="#ffffff" stroke-width="1.2"/>
    <!-- -45 deg -->
    <line x1="187.0" y1="55.9" x2="180.6" y2="53.4" stroke="#ffffff" stroke-width="1.2"/>
    <!-- +60 deg (major) -->
    <line x1="304.9" y1="71.5" x2="312.7" y2="72.0" stroke="#ffffff" stroke-width="1.6"/>
    <!-- -60 deg (major) -->
    <line x1="175.1" y1="71.5" x2="167.3" y2="72.0" stroke="#ffffff" stroke-width="1.6"/>

    <!-- Roll Pointer (Yellow triangle at top) -->
    <polygon points="240,36 235,42 245,42" fill="#facc15"/>
    
    <!-- Slip-Skid Indicator slot & ball -->
    <rect x="225" y="44" width="30" height="7" fill="#090d16" stroke="#94a3b8" stroke-width="0.8"/>
    <circle cx="240" cy="47.5" r="2.8" fill="#ffffff"/>

    <!-- Pitch Ladder (Scale: 2.5 px per deg) -->
    <!-- Pitch +10 deg (y = 109 - 25 = 84) -->
    <line x1="222" y1="84" x2="258" y2="84" stroke="#ffffff" stroke-width="1.4"/>
    <line x1="222" y1="84" x2="222" y2="89" stroke="#ffffff" stroke-width="1.4"/>
    <line x1="258" y1="84" x2="258" y2="89" stroke="#ffffff" stroke-width="1.4"/>
    <text x="210" y="87" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">10</text>
    <text x="270" y="87" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">10</text>

    <!-- Pitch +20 deg (y = 109 - 50 = 59) -->
    <line x1="210" y1="59" x2="270" y2="59" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="210" y1="59" x2="210" y2="65" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="270" y1="59" x2="270" y2="65" stroke="#ffffff" stroke-width="1.6"/>
    <text x="198" y="62" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">20</text>
    <text x="282" y="62" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">20</text>

    <!-- Pitch +30 deg (y = 109 - 75 = 34) -->
    <line x1="212" y1="34" x2="268" y2="34" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="212" y1="34" x2="212" y2="40" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="268" y1="34" x2="268" y2="40" stroke="#ffffff" stroke-width="1.6"/>
    <text x="200" y="37" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">30</text>
    <text x="280" y="37" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">30</text>

    <!-- Pitch -10 deg (y = 109 + 25 = 134, dashed) -->
    <line x1="222" y1="134" x2="235" y2="134" stroke="#ffffff" stroke-width="1.4"/>
    <line x1="245" y1="134" x2="258" y2="134" stroke="#ffffff" stroke-width="1.4"/>
    <line x1="222" y1="134" x2="222" y2="129" stroke="#ffffff" stroke-width="1.4"/>
    <line x1="258" y1="134" x2="258" y2="129" stroke="#ffffff" stroke-width="1.4"/>
    <text x="210" y="137" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">10</text>
    <text x="270" y="137" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">10</text>

    <!-- Pitch -20 deg (y = 109 + 50 = 159, dashed) -->
    <line x1="210" y1="159" x2="232" y2="159" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="248" y1="159" x2="270" y2="159" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="210" y1="159" x2="210" y2="153" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="270" y1="159" x2="270" y2="153" stroke="#ffffff" stroke-width="1.6"/>
    <text x="198" y="162" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">20</text>
    <text x="282" y="162" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">20</text>

    <!-- Pitch -30 deg (y = 109 + 75 = 184, dashed) -->
    <line x1="212" y1="184" x2="232" y2="184" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="248" y1="184" x2="268" y2="184" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="212" y1="184" x2="212" y2="178" stroke="#ffffff" stroke-width="1.6"/>
    <line x1="268" y1="184" x2="268" y2="178" stroke="#ffffff" stroke-width="1.6"/>
    <text x="200" y="187" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">30</text>
    <text x="280" y="187" fill="#ffffff" font-size="9" text-anchor="middle" font-weight="bold">30</text>

    <!-- Miniature Aircraft Symbol (Yellow with black contour) -->
    <!-- Center Dot -->
    <rect x="238" y="107" width="5" height="5" fill="#facc15" stroke="#000000" stroke-width="1"/>
    <!-- Left Wing -->
    <path d="M 198 107 L 226 107 L 226 114 L 222 114 L 222 111 L 198 111 Z" fill="#facc15" stroke="#000000" stroke-width="1"/>
    <!-- Right Wing -->
    <path d="M 282 107 L 254 107 L 254 114 L 258 114 L 258 111 L 282 111 Z" fill="#facc15" stroke="#000000" stroke-width="1"/>

  <!-- ================= 2. LEFT AIRSPEED TAPE (x:0-72, y:22-196) ================= -->
  <g>
    <!-- Background -->
    <rect x="0" y="22" width="72" height="174" fill="#0d131d"/>
    <line x1="71" y1="22" x2="71" y2="196" stroke="#475569" stroke-width="1.2"/>

    <!-- Speed Ticks (speed=0 at cy=109) -->
    <!-- 10 kts at y = 109 - 30 = 79 -->
    <line x1="58" y1="79" x2="71" y2="79" stroke="#ffffff" stroke-width="1.4"/>
    <text x="42" y="83" fill="#ffffff" font-size="11" text-anchor="end" font-weight="bold">10</text>
    
    <!-- 20 kts at y = 109 - 60 = 49 -->
    <line x1="58" y1="49" x2="71" y2="49" stroke="#ffffff" stroke-width="1.4"/>
    <text x="42" y="53" fill="#ffffff" font-size="11" text-anchor="end" font-weight="bold">20</text>

    <!-- Minor Ticks (5, 15, 25) -->
    <line x1="64" y1="94" x2="71" y2="94" stroke="#ffffff" stroke-width="1.0"/>
    <line x1="64" y1="64" x2="71" y2="64" stroke="#ffffff" stroke-width="1.0"/>
    <line x1="64" y1="34" x2="71" y2="34" stroke="#ffffff" stroke-width="1.0"/>

    <!-- Current Speed Readout Badge (Garmin Chevron Badge, +50% enlarged, Bold Orange-Red) -->
    <!-- Black Masking Polygon -->
    <path d="M 0 92 L 76 92 L 88 109 L 76 126 L 0 126 Z" fill="#000000"/>
    
    <!-- 3-Layer Bold Vivid Orange-Red Border -->
    <path d="M 0 92 L 76 92 L 88 109 L 76 126 L 0 126" fill="none" stroke="#ff5500" stroke-width="1.6"/>
    <path d="M 0 93.5 L 75 93.5 L 86.5 109 L 75 124.5 L 0 124.5" fill="none" stroke="#ff5500" stroke-width="1.4"/>
    <path d="M 0 95 L 74 95 L 85 109 L 74 123 L 0 123" fill="none" stroke="#ff5500" stroke-width="1.2"/>
    
    <!-- White Index Needle at Arrow Tip -->
    <line x1="84" y1="109" x2="90" y2="109" stroke="#ffffff" stroke-width="1.6"/>

    <!-- Bold Speed Number "0" (+50% size 3 font, heavy bold strokes) -->
    <text x="36" y="117" fill="#ff5500" font-size="24" text-anchor="middle" font-family="'Courier New', monospace" font-weight="900" stroke="#ff5500" stroke-width="0.8">0</text>

    <!-- Speed Unit Badge (KTS) (+100% size 2 font, Electric Cyan Double Border) -->
    <rect x="12" y="174" width="48" height="20" fill="#000000"/>
    <rect x="12" y="174" width="48" height="20" fill="none" stroke="#00e5ff" stroke-width="1.4"/>
    <rect x="13.5" y="175.5" width="45" height="17" fill="none" stroke="#00e5ff" stroke-width="1.0"/>
    <text x="36" y="189" fill="#00e5ff" font-size="13" text-anchor="middle" font-weight="bold" letter-spacing="1">KTS</text>
  </g>

  <!-- ================= 3. RIGHT ALTITUDE TAPE & VSI (x:408-480, y:22-196) ================= -->
  <g>
    <!-- VSI Column (x:392-408) -->
    <rect x="392" y="32" width="16" height="154" fill="#0a101d" opacity="0.9"/>
    <rect x="392" y="32" width="16" height="154" fill="none" stroke="#334155" stroke-width="0.8"/>
    <!-- VSI Zero Center Line -->
    <line x1="392" y1="109" x2="408" y2="109" stroke="#ffffff" stroke-width="1.4"/>

    <!-- Altitude Tape Background (x:408-480) -->
    <rect x="408" y="22" width="72" height="174" fill="#0d131d"/>
    <line x1="408" y1="22" x2="408" y2="196" stroke="#475569" stroke-width="1.2"/>

    <!-- Altitude Ticks (alt=104 ft at cy=109) -->
    <!-- 200 ft at y = 109 - (200-104)*0.35 = 75.4 -->
    <line x1="408" y1="75" x2="422" y2="75" stroke="#ffffff" stroke-width="1.4"/>
    <text x="428" y="79" fill="#ffffff" font-size="11" text-anchor="start" font-weight="bold">200</text>
    
    <!-- 0 ft at y = 109 + (104)*0.35 = 145.4 -->
    <line x1="408" y1="145" x2="422" y2="145" stroke="#ffffff" stroke-width="1.4"/>
    <text x="428" y="149" fill="#ffffff" font-size="11" text-anchor="start" font-weight="bold">0</text>

    <!-- Minor Ticks (50 ft at y=128, 150 ft at y=93, 250 ft at y=58) -->
    <line x1="408" y1="128" x2="415" y2="128" stroke="#ffffff" stroke-width="1.0"/>
    <line x1="408" y1="93" x2="415" y2="93" stroke="#ffffff" stroke-width="1.0"/>
    <line x1="408" y1="58" x2="415" y2="58" stroke="#ffffff" stroke-width="1.0"/>

    <!-- Current Altitude Readout Badge (Green, Chevron pointing left) -->
    <!-- Black Masking Polygon -->
    <path d="M 480 98 L 410 98 L 404 109 L 410 120 L 480 120 Z" fill="#000000"/>
    <!-- Double-layer Bright Green Border -->
    <path d="M 480 98 L 410 98 L 404 109 L 410 120 L 480 120" fill="none" stroke="#22c55e" stroke-width="1.6"/>
    <path d="M 480 99.5 L 411 99.5 L 405.5 109 L 411 118.5 L 480 118.5" fill="none" stroke="#22c55e" stroke-width="1.2"/>
    
    <!-- Altitude Reading "104" (Bright Green size 2 font) -->
    <text x="442" y="116" fill="#22c55e" font-size="17" text-anchor="middle" font-family="'Courier New', monospace" font-weight="bold">104</text>

    <!-- Altitude Unit Badge (FT) (+100% size 2 font, Electric Cyan Double Border) -->
    <rect x="420" y="174" width="48" height="20" fill="#000000"/>
    <rect x="420" y="174" width="48" height="20" fill="none" stroke="#00e5ff" stroke-width="1.4"/>
    <rect x="421.5" y="175.5" width="45" height="17" fill="none" stroke="#00e5ff" stroke-width="1.0"/>
    <text x="444" y="189" fill="#00e5ff" font-size="13" text-anchor="middle" font-weight="bold" letter-spacing="1">FT</text>
  </g>

  <!-- ================= 4. TOP STATUS BAR (x:0-480, y:0-22) ================= -->
  <g>
    <!-- Background Header -->
    <rect x="0" y="0" width="480" height="22" fill="#000000"/>
    <line x1="0" y1="22" x2="480" y2="22" stroke="#334155" stroke-width="1.0"/>

    <!-- Left: GPS 3D Fix Status (Bright Green) -->
    <text x="8" y="15" fill="#22c55e" font-size="11" font-weight="bold" letter-spacing="0.5">GPS 3D (12S) HDOP:1.1</text>

    <!-- Center: UTC Atomic Clock (Electric Cyan) -->
    <text x="240" y="15" fill="#00e5ff" font-size="11" font-weight="bold" text-anchor="middle" letter-spacing="0.5">06:30:04 UTC</text>

    <!-- Right-mid: SD Ready Status (Green) -->
    <text x="358" y="15" fill="#22c55e" font-size="11" font-weight="bold" text-anchor="middle">[SD RDY]</text>

    <!-- Far Right: Battery Voltage & Percentage (Cyan-Green) -->
    <text x="472" y="15" fill="#38bdf8" font-size="11" font-weight="bold" text-anchor="end">4.06V 99%</text>
  </g>

  <!-- ================= 5. BOTTOM COMPASS TAPE & STATUS BAR (x:0-480, y:196-222) ================= -->
  <g>
    <!-- Background Footer -->
    <rect x="0" y="196" width="480" height="26" fill="#000000"/>
    <line x1="0" y1="196" x2="480" y2="196" stroke="#334155" stroke-width="1.0"/>

    <!-- Left Status: WIFI IP (Bright Green) -->
    <text x="8" y="215" fill="#22c55e" font-size="10.5" font-weight="bold">WIFI: 192.168.4.1</text>

    <!-- Right Status: G-Load (Cyan) -->
    <text x="472" y="215" fill="#38bdf8" font-size="10.5" font-weight="bold" text-anchor="end">G:1.00</text>

    <!-- Compass Scale Ticks (Heading = 36 deg, center at x=240, scale=2.4 px/deg) -->
    <!-- 350 deg (35): x = 240 + (350-36-360)*2.4 = 240 - 46*2.4 = 129.6 -->
    <line x1="130" y1="196" x2="130" y2="204" stroke="#ffffff" stroke-width="1.2"/>
    <text x="130" y="214" fill="#ffffff" font-size="9.5" text-anchor="middle" font-weight="bold">35</text>
    
    <!-- 0 deg (N - Yellow): x = 240 - 36*2.4 = 153.6 -->
    <line x1="154" y1="196" x2="154" y2="204" stroke="#ffffff" stroke-width="1.4"/>
    <text x="154" y="214" fill="#facc15" font-size="10.5" text-anchor="middle" font-weight="bold">N</text>

    <!-- 10 deg (01): x = 240 - 26*2.4 = 177.6 -->
    <line x1="178" y1="196" x2="178" y2="204" stroke="#ffffff" stroke-width="1.2"/>
    <text x="178" y="214" fill="#ffffff" font-size="9.5" text-anchor="middle" font-weight="bold">01</text>

    <!-- Minor Ticks around left (5 deg, 15 deg, 25 deg, 30 deg) -->
    <line x1="142" y1="196" x2="142" y2="200" stroke="#ffffff" stroke-width="0.8"/>
    <line x1="166" y1="196" x2="166" y2="200" stroke="#ffffff" stroke-width="0.8"/>
    
    <!-- 60 deg (06): x = 240 + 24*2.4 = 297.6 -->
    <line x1="298" y1="196" x2="298" y2="204" stroke="#ffffff" stroke-width="1.2"/>
    <text x="298" y="214" fill="#ffffff" font-size="9.5" text-anchor="middle" font-weight="bold">06</text>

    <!-- 70 deg (07): x = 240 + 34*2.4 = 321.6 -->
    <line x1="322" y1="196" x2="322" y2="204" stroke="#ffffff" stroke-width="1.2"/>
    <text x="322" y="214" fill="#ffffff" font-size="9.5" text-anchor="middle" font-weight="bold">07</text>

    <!-- 80 deg (08): x = 240 + 44*2.4 = 345.6 -->
    <line x1="346" y1="196" x2="346" y2="204" stroke="#ffffff" stroke-width="1.2"/>
    <text x="346" y="214" fill="#ffffff" font-size="9.5" text-anchor="middle" font-weight="bold">08</text>

    <!-- Minor Ticks around right (45 deg, 55 deg, 65 deg, 75 deg, 85 deg) -->
    <line x1="262" y1="196" x2="262" y2="200" stroke="#ffffff" stroke-width="0.8"/>
    <line x1="286" y1="196" x2="286" y2="200" stroke="#ffffff" stroke-width="0.8"/>
    <line x1="310" y1="196" x2="310" y2="200" stroke="#ffffff" stroke-width="0.8"/>
    <line x1="334" y1="196" x2="334" y2="200" stroke="#ffffff" stroke-width="0.8"/>
    <line x1="358" y1="196" x2="358" y2="200" stroke="#ffffff" stroke-width="0.8"/>

    <!-- Current Heading Readout Box (+100% enlarged, 96x26 px, Bold Double Yellow Border) -->
    <!-- Solid Lubber Line Downward Triangle -->
    <polygon points="240,193 234,186 246,186" fill="#facc15"/>

    <!-- Heading Box -->
    <rect x="192" y="193" width="96" height="26" fill="#000000"/>
    <rect x="192" y="193" width="96" height="26" fill="none" stroke="#facc15" stroke-width="1.6"/>
    <rect x="193.5" y="194.5" width="93" height="23" fill="none" stroke="#facc15" stroke-width="1.2"/>

    <!-- Heading Text "036*" (+100% size 2 font, Vivid Yellow) -->
    <text x="240" y="211" fill="#facc15" font-size="16" text-anchor="middle" font-family="'Courier New', monospace" font-weight="900" letter-spacing="1">036*</text>
  </g>

  <!-- Subtle High-Precision Screen Bezel Stroke -->
  <rect x="0.5" y="0.5" width="479" height="221" fill="none" stroke="#334155" stroke-width="1" opacity="0.6"/>
</svg>'''

    with open(output_svg_path, "w", encoding="utf-8") as f:
        f.write(svg_content)
    print(f"Vector SVG generated: {output_svg_path}")

def render_svg_to_png(svg_path, png_path, dpi=300):
    doc = pymupdf.open(svg_path)
    page = doc[0]
    # Render at 4x scale / 300 DPI for crystal clear clarity
    pix = page.get_pixmap(dpi=dpi)
    pix.save(png_path)
    doc.close()
    print(f"High-res PNG rendered: {png_path} ({pix.width}x{pix.height} px, {os.path.getsize(png_path)} bytes)")

if __name__ == "__main__":
    manual_dir = r"e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual"
    img_dir = os.path.join(manual_dir, "images")
    
    svg_out = os.path.join(img_dir, "pfd_vector_display.svg")
    png_out = os.path.join(img_dir, "pfd_display_ui.png")
    jpg_out = os.path.join(img_dir, "pfd_display_ui.jpg")

    create_pfd_vector_svg(svg_out)
    render_svg_to_png(svg_out, png_out, dpi=300)
    render_svg_to_png(svg_out, jpg_out, dpi=300)
