# -*- coding: utf-8 -*-
"""
Generate high-precision annotated PFD diagram in Traditional Chinese (Taiwan).
Uses Microsoft JhengHei (微軟正黑體) for crisp typography.
"""
from PIL import Image, ImageDraw, ImageFont
import os

manual_dir = r'e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual'
ui_img_path = os.path.join(manual_dir, 'images', 'pfd_display_ui.png')
out_img_path = os.path.join(manual_dir, 'images', 'pfd_display_annotated_tw.jpg')

src_ui = Image.open(ui_img_path)
base = src_ui.resize((1024, int(1024 * src_ui.height / src_ui.width)), Image.Resampling.LANCZOS).convert("RGBA")
bw, bh = base.size

# Expanded canvas for crisp, clean leader lines without overlapping
pad_top = 130
pad_bottom = 140
pad_left = 280
pad_right = 280

cw = bw + pad_left + pad_right
ch = bh + pad_top + pad_bottom

canvas = Image.new("RGBA", (cw, ch), (10, 15, 30, 255)) # Deep aviation cockpit blue-black
draw = ImageDraw.Draw(canvas)

# Traditional Chinese Fonts (Microsoft JhengHei)
font_title = ImageFont.truetype(r'C:\Windows\Fonts\msjhbd.ttc', 23)
font_subtitle = ImageFont.truetype(r'C:\Windows\Fonts\msjh.ttc', 14)
font_text = ImageFont.truetype(r'C:\Windows\Fonts\msjh.ttc', 13.5)
font_bold = ImageFont.truetype(r'C:\Windows\Fonts\msjhbd.ttc', 14)
font_badge = ImageFont.truetype(r'C:\Windows\Fonts\arialbd.ttf', 13)

# Header Title Banner (Taiwan Traditional Chinese)
draw.text((cw // 2, 32), "LilyGo T-LoRa Pager — PFD 主飛行顯示器實測介面詳解", 
          fill=(248, 250, 252, 255), font=font_title, anchor="mm")
draw.text((cw // 2, 60), "真實硬體實測照片（480x222 IPS 高畫質螢幕 30FPS 即時渲染）", 
          fill=(148, 163, 184, 255), font=font_subtitle, anchor="mm")

# Border around screen with soft glow effect
draw.rectangle([pad_left - 3, pad_top - 3, pad_left + bw + 2, pad_top + bh + 2], outline=(30, 58, 138, 255), width=3)
draw.rectangle([pad_left - 1, pad_top - 1, pad_left + bw, pad_top + bh], outline=(56, 189, 248, 255), width=1)

# Paste original real device photo
canvas.paste(base, (pad_left, pad_top))

def draw_left_callout(sx, sy, ey, badge_num, title, lines, color=(56, 189, 248, 255), badge_bg=(2, 132, 199, 255)):
    target_x = pad_left + sx
    target_y = pad_top + sy
    elbow_x = pad_left - 25
    anchor_y = pad_top + ey
    
    # Dot at target
    draw.ellipse([target_x - 4, target_y - 4, target_x + 4, target_y + 4], fill=color)
    # Leader line
    draw.line([(target_x, target_y), (elbow_x, anchor_y), (elbow_x - 15, anchor_y)], fill=color, width=2)
    
    # Badge circle
    bx = 18
    by = anchor_y - 12
    draw.ellipse([bx, by, bx + 22, by + 22], fill=badge_bg, outline=(255, 255, 255, 220), width=1)
    draw.text((bx + 11, by + 11), str(badge_num), fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
    
    # Text block
    draw.text((bx + 30, by - 2), title, fill=color, font=font_bold)
    ty = by + 18
    for line in lines:
        draw.text((bx + 30, ty), line, fill=(203, 213, 225, 255), font=font_text)
        ty += 17

def draw_right_callout(sx, sy, ey, badge_num, title, lines, color=(56, 189, 248, 255), badge_bg=(2, 132, 199, 255)):
    target_x = pad_left + sx
    target_y = pad_top + sy
    elbow_x = pad_left + bw + 25
    anchor_y = pad_top + ey
    
    # Dot at target
    draw.ellipse([target_x - 4, target_y - 4, target_x + 4, target_y + 4], fill=color)
    # Leader line
    draw.line([(target_x, target_y), (elbow_x, anchor_y), (elbow_x + 15, anchor_y)], fill=color, width=2)
    
    # Badge circle
    bx = elbow_x + 20
    by = anchor_y - 12
    draw.ellipse([bx, by, bx + 22, by + 22], fill=badge_bg, outline=(255, 255, 255, 220), width=1)
    draw.text((bx + 11, by + 11), str(badge_num), fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
    
    # Text block
    draw.text((bx + 30, by - 2), title, fill=color, font=font_bold)
    ty = by + 18
    for line in lines:
        draw.text((bx + 30, ty), line, fill=(203, 213, 225, 255), font=font_text)
        ty += 17

# --- LEFT SIDE CALLOUTS ---
# 1: GPS Status (sx=150, sy=55) -> ey=40
draw_left_callout(150, 55, 40, 1, "GNSS 衛星與定位狀態", 
                  ["實測顯示: GPS 3D (12S) HDOP:1.1", "已成功 3D 定位，精度因子 < 1.5 極佳"], 
                  color=(74, 222, 128, 255), badge_bg=(22, 163, 74, 255))

# 8: Roll Scale Arc (sx=430, sy=150) -> ey=135
draw_left_callout(430, 150, 135, 8, "坡度弧刻度與頂部零位標", 
                  ["白三角指示 0°~60° 標準橫滾傾角", "內含側滑協調水平滑塊"], 
                  color=(148, 163, 184, 255), badge_bg=(71, 85, 105, 255))

# 3: Pitch Ladder (sx=160, sy=200) -> ey=230
draw_left_callout(160, 200, 230, 3, "俯仰階梯標尺 (Pitch Ladder)", 
                  ["10° / 20° 俯仰仰角水平梯線", "BHI260AP 硬體姿態無延遲解算"], 
                  color=(56, 189, 248, 255), badge_bg=(2, 132, 199, 255))

# 2: Speed Tape (sx=105, y=260) -> ey=330
draw_left_callout(105, 260, 330, 2, "動態空速滾動帶 (Airspeed Tape)", 
                  ["加粗橙紅色立體方框: [ 0 ] (加大50%)", "底部青色雙層徽章窗: KTS (加大100%)"], 
                  color=(251, 85, 0, 255), badge_bg=(234, 88, 12, 255))

# --- RIGHT SIDE CALLOUTS ---
# 6: Battery Voltage & SOC (sx=885, sy=55) -> ey=40
draw_right_callout(885, 55, 40, 6, "高精度電池計測 (TI BQ27220)", 
                   ["實測電壓與SOC: 4.06V 99%", "內建獨立硬體庫侖計即時高精度計量"], 
                   color=(74, 222, 128, 255), badge_bg=(22, 163, 74, 255))

# 5: SD Logger Status (sx=735, sy=55) -> ey=135
draw_right_callout(735, 55, 135, 5, "MicroSD 黑盒子狀態", 
                   ["開機就緒: [SD RDY] 待命", "按 Q 開啟: [* REC] 閃爍並存 KML"], 
                   color=(56, 189, 248, 255), badge_bg=(2, 132, 199, 255))

# 7: Altitude Tape (sx=900, sy=260) -> ey=230
draw_right_callout(900, 260, 230, 7, "動態高度滾動帶 (Altitude Tape)", 
                   ["綠色立體方框即時海拔: [ 104 ]", "底部青色雙層徽章窗: FT (加大100%)"], 
                   color=(74, 222, 128, 255), badge_bg=(22, 163, 74, 255))

# 13: VSI Indicator (sx=820, sy=230) -> ey=330
draw_right_callout(820, 230, 330, 13, "垂直升降速度指示 (VSI)", 
                   ["垂直柱狀顯示爬升/下降率 (ft/min)", "根據 GNSS 垂直速度即時推算"], 
                   color=(167, 139, 250, 255), badge_bg=(124, 58, 237, 255))

# --- TOP CENTER CALLOUT: UTC TIME ---
sx, sy = pad_left + 512, pad_top + 32
ey = pad_top - 12
draw.ellipse([sx - 4, sy - 4, sx + 4, sy + 4], fill=(56, 189, 248, 255))
draw.line([(sx, sy), (sx, ey)], fill=(56, 189, 248, 255), width=2)
# Text above
bx = sx - 170
by = ey - 20
draw.ellipse([bx - 12, by - 1, bx + 10, by + 21], fill=(2, 132, 199, 255), outline=(255, 255, 255, 220), width=1)
draw.text((bx - 1, by + 10), "4", fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
draw.text((bx + 18, by + 1), "國際標準原子鐘時間: 06:30:04 UTC (衛星高精度授時同步)", fill=(226, 232, 240, 255), font=font_text)

# --- CENTER AIRCRAFT SYMBOL ---
asx = pad_left + 508
asy = pad_top + 262
draw.ellipse([asx - 4, asy - 4, asx + 4, asy + 4], fill=(250, 204, 21, 255))
draw.line([(asx, asy), (asx, pad_top + 345)], fill=(250, 204, 21, 255), width=2)
banner_w = 270
banner_h = 28
banner_x = asx - banner_w // 2
banner_y = pad_top + 345
draw.rectangle([banner_x, banner_y, banner_x + banner_w, banner_y + banner_h], fill=(15, 23, 42, 235), outline=(250, 204, 21, 255), width=1)
draw.text((asx, banner_y + banner_h // 2), "⑨ 微型飛機姿態基準標（黃色翼展與中心點）", fill=(250, 204, 21, 255), font=font_text, anchor="mm")

# --- BOTTOM BAR CALLOUTS ---
# 12: WiFi Status on bottom left
wsx = pad_left + 90
wsy = pad_top + 475
wey = pad_top + bh + 35
draw.ellipse([wsx - 4, wsy - 4, wsx + 4, wsy + 4], fill=(74, 222, 128, 255))
draw.line([(wsx, wsy), (wsx, wey)], fill=(74, 222, 128, 255), width=2)
draw.ellipse([wsx - 11, wey + 5, wsx + 11, wey + 27], fill=(22, 163, 74, 255), outline=(255, 255, 255, 220), width=1)
draw.text((wsx, wey + 16), "12", fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
draw.text((wsx, wey + 35), "底欄狀態提示區", fill=(74, 222, 128, 255), font=font_bold, anchor="ma")
draw.text((wsx, wey + 53), "按 Z 鍵開啟 SoftAP Wi-Fi\n即時顯示 WIFI: 192.168.4.1", fill=(203, 213, 225, 255), font=font_text, anchor="ma")

# 10: Heading Compass Tape in bottom center
csx = pad_left + 512
csy = pad_top + 472
cey = pad_top + bh + 35
draw.ellipse([csx - 4, csy - 4, csx + 4, csy + 4], fill=(250, 204, 21, 255))
draw.line([(csx, csy), (csx, cey)], fill=(250, 204, 21, 255), width=2)
draw.ellipse([csx - 11, cey + 5, csx + 11, cey + 27], fill=(202, 138, 4, 255), outline=(255, 255, 255, 220), width=1)
draw.text((csx, cey + 16), "10", fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
draw.text((csx, cey + 35), "航向羅盤滾動條 (Heading Compass Tape)", fill=(250, 204, 21, 255), font=font_bold, anchor="ma")
draw.text((csx, cey + 53), "黃色雙層方框指示當前航向 [036*] (加大100%) | 帶實心基準三角標", fill=(203, 213, 225, 255), font=font_text, anchor="ma")

# 11: G-Load meter on bottom right
gsx = pad_left + 920
gsy = pad_top + 475
gey = pad_top + bh + 35
draw.ellipse([gsx - 4, gsy - 4, gsx + 4, gsy + 4], fill=(56, 189, 248, 255))
draw.line([(gsx, gsy), (gsx, gey)], fill=(56, 189, 248, 255), width=2)
draw.ellipse([gsx - 11, gey + 5, gsx + 11, gey + 27], fill=(2, 132, 199, 255), outline=(255, 255, 255, 220), width=1)
draw.text((gsx, gey + 16), "11", fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
draw.text((gsx, gey + 35), "即時 G 值過載表 (G-Load)", fill=(56, 189, 248, 255), font=font_bold, anchor="ma")
draw.text((gsx, gey + 53), "實測顯示 G: 1.00\n過載大於 2.0G 時高亮變黃警報", fill=(203, 213, 225, 255), font=font_text, anchor="ma")

final_img = canvas.convert("RGB")
final_img.save(out_img_path, quality=95)
print("Successfully generated Taiwan Traditional Chinese annotated PFD image to:", out_img_path)
