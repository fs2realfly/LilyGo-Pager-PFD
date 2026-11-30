# -*- coding: utf-8 -*-
"""
Master script to compile HTML, run headless Edge to produce raw PDF, 
and stamp crisp vector Chinese headers, footers, and page numbers with PyMuPDF.
"""

import os
import subprocess
import pymupdf

manual_dir = r"e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual"
html_path = os.path.join(manual_dir, "User_Manual.html")
raw_pdf = os.path.join(manual_dir, "raw_manual.pdf")
final_pdf = os.path.join(manual_dir, "LilyGo_TLora_PFD_User_Manual.pdf")

# 1. Regenerate HTML
print("Step 1: Generating HTML...")
import generate_manual_html

# 2. Convert HTML to raw PDF with Headless Edge
print("Step 2: Rendering HTML to PDF via Edge Headless...")
edge_path = r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
if not os.path.exists(edge_path):
    edge_path = r"C:\Program Files\Microsoft\Edge\Application\msedge.exe"

cmd = [
    edge_path,
    "--headless=new",
    "--disable-gpu",
    "--run-all-compositor-stages-before-draw",
    "--no-pdf-header-footer",
    f"--print-to-pdf={raw_pdf}",
    html_path
]

res = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
if res.returncode != 0:
    print("Edge render error:", res.stderr)
    exit(1)
print(f"Raw PDF generated: {raw_pdf} ({os.path.getsize(raw_pdf)} bytes)")

# 3. Stamp Running Headers, Footers, and Page Numbers
print("Step 3: Stamping vector headers, footers & page numbers...")
doc = pymupdf.open(raw_pdf)
total_pages = len(doc)
content_pages = total_pages - 1

font_cjk = pymupdf.Font("china-s")

for i in range(1, total_pages):
    page = doc[i]
    w = page.rect.width
    h = page.rect.height
    current_page = i

    # Embed Chinese font buffer
    page.insert_font(fontname="cjk_zh", fontbuffer=font_cjk.buffer)

    # Top Header Separator Line
    page.draw_line(pymupdf.Point(40, 36), pymupdf.Point(w - 40, 36), color=(203/255, 213/255, 225/255), width=0.75)

    # Top Left Header
    header_left_rect = pymupdf.Rect(40, 20, w - 160, 34)
    page.insert_textbox(header_left_rect, 
                        "LilyGo T-LoRa Pager — 航空主飞行显示器 (PFD) 与飞行数据记录仪 (FDR) 说明书", 
                        fontname="cjk_zh", fontsize=8, color=(71/255, 85/255, 105/255), align=pymupdf.TEXT_ALIGN_LEFT)

    # Top Right Header
    header_right_rect = pymupdf.Rect(w - 150, 20, w - 40, 34)
    page.insert_textbox(header_right_rect, 
                        "MAN-TLORA-PFD v1.2", 
                        fontname="helv", fontsize=8, color=(148/255, 163/255, 184/255), align=pymupdf.TEXT_ALIGN_RIGHT)

    # Bottom Footer Separator Line
    page.draw_line(pymupdf.Point(40, h - 36), pymupdf.Point(w - 40, h - 36), color=(226/255, 232/255, 240/255), width=0.75)

    # Bottom Left Footer
    footer_left_rect = pymupdf.Rect(40, h - 32, w - 180, h - 16)
    page.insert_textbox(footer_left_rect, 
                        "LilyGo Aviation Avionics System | ESP32-S3 + BHI260AP + MIA-M10Q", 
                        fontname="helv", fontsize=8, color=(100/255, 116/255, 139/255), align=pymupdf.TEXT_ALIGN_LEFT)

    # Bottom Right Footer (Page numbering)
    footer_right_rect = pymupdf.Rect(w - 180, h - 32, w - 40, h - 16)
    page_str = f"第 {current_page} 页 / 共 {content_pages} 页"
    page.insert_textbox(footer_right_rect, 
                        page_str, 
                        fontname="cjk_zh", fontsize=8.5, color=(15/255, 23/255, 42/255), align=pymupdf.TEXT_ALIGN_RIGHT)

try:
    doc.save(final_pdf)
    print(f"COMPLETE! Final PDF manual generated at: {final_pdf}")
except Exception as e:
    alt_pdf = os.path.join(manual_dir, "LilyGo_TLora_PFD_User_Manual_latest.pdf")
    doc.save(alt_pdf)
    print(f"Notice: {final_pdf} is currently locked by a viewer ({e}).")
    print(f"Saved latest version to: {alt_pdf}")
    final_pdf = alt_pdf

doc.close()

print(f"Total pages: {total_pages} (1 cover + {content_pages} content pages with page numbers)")
