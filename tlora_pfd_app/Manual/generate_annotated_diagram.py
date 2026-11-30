# -*- coding: utf-8 -*-
from PIL import Image, ImageDraw, ImageFont
import os

ui_img_path = r'e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual\images\pfd_display_ui.png'
out_img_path = r'e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual\images\pfd_display_annotated.jpg'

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

# Fonts
font_title = ImageFont.truetype(r'C:\Windows\Fonts\msyh.ttc', 24)
font_subtitle = ImageFont.truetype(r'C:\Windows\Fonts\msyh.ttc', 14)
font_text = ImageFont.truetype(r'C:\Windows\Fonts\msyh.ttc', 14)
font_bold = ImageFont.truetype(r'C:\Windows\Fonts\msyhbd.ttc', 14)
font_badge = ImageFont.truetype(r'C:\Windows\Fonts\arialbd.ttf', 13)

# Header Title Banner
draw.text((cw // 2, 32), "LilyGo T-LoRa Pager — PFD 主飞行显示器实测界面详解", 
          fill=(248, 250, 252, 255), font=font_title, anchor="mm")
draw.text((cw // 2, 60), "真实硬件实测照片 (480x222 IPS 高清屏 30FPS 实时渲染)", 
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
draw_left_callout(150, 55, 40, 1, "GNSS 卫星与定位状态", 
                  ["实测显示: GPS 3D (12S) HDOP:1.1", "已成功 3D 定位，精度因子 < 1.5 极佳"], 
                  color=(74, 222, 128, 255), badge_bg=(22, 163, 74, 255))

# 8: Roll Scale Arc (sx=430, sy=150) -> ey=135
draw_left_callout(430, 150, 135, 8, "坡度弧刻度与顶部零位标", 
                  ["白三角指示 0°~60° 标准横滚倾角", "内含侧滑协调水平滑块"], 
                  color=(148, 163, 184, 255), badge_bg=(71, 85, 105, 255))

# 3: Pitch Ladder (sx=160, sy=200) -> ey=230
draw_left_callout(160, 200, 230, 3, "俯仰阶梯标尺 (Pitch Ladder)", 
                  ["10° / 20° 俯仰仰角水平梯线", "BHI260AP 硬件姿态无延迟解算"], 
                  color=(56, 189, 248, 255), badge_bg=(2, 132, 199, 255))

# 2: Speed Tape (sx=105, y=260) -> ey=330
draw_left_callout(105, 260, 330, 2, "动态空速滚动带 (Airspeed Tape)", 
                  ["加粗橙红色立体方框: [ 0 ] (加大50%)", "底部青色双层徽章窗: KTS (加大100%)"], 
                  color=(251, 85, 0, 255), badge_bg=(234, 88, 12, 255))

# --- RIGHT SIDE CALLOUTS ---
# 6: Battery Voltage & SOC (sx=885, sy=55) -> ey=40
draw_right_callout(885, 55, 40, 6, "高精度电池计测 (TI BQ27220)", 
                   ["实测电压与SOC: 4.06V 99%", "内置独立硬件库仑计实时高精度计测"], 
                   color=(74, 222, 128, 255), badge_bg=(22, 163, 74, 255))

# 5: SD Logger Status (sx=735, sy=55) -> ey=135
draw_right_callout(735, 55, 135, 5, "MicroSD 黑匣子状态", 
                   ["开机就绪: [SD RDY] 待命", "按 Q 开启: [* REC] 闪烁并存 KML"], 
                   color=(56, 189, 248, 255), badge_bg=(2, 132, 199, 255))

# 7: Altitude Tape (sx=900, sy=260) -> ey=230
draw_right_callout(900, 260, 230, 7, "动态高度滚动带 (Altitude Tape)", 
                   ["绿色立体方框实时海拔: [ 104 ]", "底部青色双层徽章窗: FT (加大100%)"], 
                   color=(74, 222, 128, 255), badge_bg=(22, 163, 74, 255))

# 13: VSI Indicator (sx=820, sy=230) -> ey=330
draw_right_callout(820, 230, 330, 13, "垂直升降速度指示 (VSI)", 
                   ["垂直柱状显示爬升/下降率 (ft/min)", "根据 GNSS 垂直速度实时推算"], 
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
draw.text((bx + 18, by + 1), "国际标准原子钟时间: 06:30:04 UTC (卫星高精度授时同步)", fill=(226, 232, 240, 255), font=font_text)

# --- CENTER AIRCRAFT SYMBOL ---
asx = pad_left + 508
asy = pad_top + 262
draw.ellipse([asx - 4, asy - 4, asx + 4, asy + 4], fill=(250, 204, 21, 255))
draw.line([(asx, asy), (asx, pad_top + 345)], fill=(250, 204, 21, 255), width=2)
banner_w = 260
banner_h = 28
banner_x = asx - banner_w // 2
banner_y = pad_top + 345
draw.rectangle([banner_x, banner_y, banner_x + banner_w, banner_y + banner_h], fill=(15, 23, 42, 235), outline=(250, 204, 21, 255), width=1)
draw.text((asx, banner_y + banner_h // 2), "⑨ 微型飞机姿态基准标 (黄色翼展与中心点)", fill=(250, 204, 21, 255), font=font_text, anchor="mm")

# --- BOTTOM BAR CALLOUTS ---
# 12: WiFi Status on bottom left
wsx = pad_left + 90
wsy = pad_top + 475
wey = pad_top + bh + 35
draw.ellipse([wsx - 4, wsy - 4, wsx + 4, wsy + 4], fill=(74, 222, 128, 255))
draw.line([(wsx, wsy), (wsx, wey)], fill=(74, 222, 128, 255), width=2)
draw.ellipse([wsx - 11, wey + 5, wsx + 11, wey + 27], fill=(22, 163, 74, 255), outline=(255, 255, 255, 220), width=1)
draw.text((wsx, wey + 16), "12", fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
draw.text((wsx, wey + 35), "底栏状态提示区", fill=(74, 222, 128, 255), font=font_bold, anchor="ma")
draw.text((wsx, wey + 53), "按 Z 键开启 SoftAP Wi-Fi\n实时显示 WIFI: 192.168.4.1", fill=(203, 213, 225, 255), font=font_text, anchor="ma")

# 10: Heading Compass Tape in bottom center
csx = pad_left + 512
csy = pad_top + 472
cey = pad_top + bh + 35
draw.ellipse([csx - 4, csy - 4, csx + 4, csy + 4], fill=(250, 204, 21, 255))
draw.line([(csx, csy), (csx, cey)], fill=(250, 204, 21, 255), width=2)
draw.ellipse([csx - 11, cey + 5, csx + 11, cey + 27], fill=(202, 138, 4, 255), outline=(255, 255, 255, 220), width=1)
draw.text((csx, cey + 16), "10", fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
draw.text((csx, cey + 35), "航向罗盘滚动条 (Heading Compass Tape)", fill=(250, 204, 21, 255), font=font_bold, anchor="ma")
draw.text((csx, cey + 53), "黄色双层方框指示当前航向 [036*] (加大100%) | 带实心基准三角标", fill=(203, 213, 225, 255), font=font_text, anchor="ma")

# 11: G-Load meter on bottom right
gsx = pad_left + 920
gsy = pad_top + 475
gey = pad_top + bh + 35
draw.ellipse([gsx - 4, gsy - 4, gsx + 4, gsy + 4], fill=(56, 189, 248, 255))
draw.line([(gsx, gsy), (gsx, gey)], fill=(56, 189, 248, 255), width=2)
draw.ellipse([gsx - 11, gey + 5, gsx + 11, gey + 27], fill=(2, 132, 199, 255), outline=(255, 255, 255, 220), width=1)
draw.text((gsx, gey + 16), "11", fill=(255, 255, 255, 255), font=font_badge, anchor="mm")
draw.text((gsx, gey + 35), "实时 G 值过载表 (G-Load)", fill=(56, 189, 248, 255), font=font_bold, anchor="ma")
draw.text((gsx, gey + 53), "实测显示 G: 1.00\n过载大于 2.0G 时高亮变黄报警", fill=(203, 213, 225, 255), font=font_text, anchor="ma")

final_img = canvas.convert("RGB")
final_img.save(out_img_path, quality=95)
print("Successfully regenerated annotated PFD image without overlaps to:", out_img_path)
