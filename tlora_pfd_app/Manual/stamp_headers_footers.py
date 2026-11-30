# -*- coding: utf-8 -*-
import os
import pymupdf

pdf_in = r"e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual\raw_manual.pdf"
pdf_out = r"e:\GitHub Project\LilyGo Pager\tlora_pfd_app\Manual\LilyGo_TLora_PFD_User_Manual.pdf"

doc = pymupdf.open(pdf_in)
total_pages = len(doc)
content_pages = total_pages - 1

print(f"Total pages: {total_pages}, Content pages: {content_pages}")

# Load CJK font (Droid Sans Fallback)
font_cjk = pymupdf.Font("china-s")

for i in range(1, total_pages):
    page = doc[i]
    rect = page.rect
    w = rect.width
    h = rect.height
    
    current_page_num = i
    
    # Embed CJK font on this page
    page.insert_font(fontname="cjk_zh", fontbuffer=font_cjk.buffer)
    
    # 1. Header Line
    # Color: #cbd5e1 (RGB: 203/255, 213/255, 225/255)
    page.draw_line(pymupdf.Point(40, 36), pymupdf.Point(w - 40, 36), color=(203/255, 213/255, 225/255), width=0.75)
    
    # Header Left Text
    header_left_rect = pymupdf.Rect(40, 20, w - 160, 34)
    page.insert_textbox(header_left_rect, 
                        "LilyGo T-LoRa Pager — 航空主要飞行显示器 (PFD) 与飞行数据记录仪 (FDR) 说明书", 
                        fontname="cjk_zh", fontsize=8, color=(71/255, 85/255, 105/255), align=pymupdf.TEXT_ALIGN_LEFT)
    
    # Header Right Text
    header_right_rect = pymupdf.Rect(w - 150, 20, w - 40, 34)
    page.insert_textbox(header_right_rect, 
                        "MAN-TLORA-PFD v1.2", 
                        fontname="helv", fontsize=8, color=(148/255, 163/255, 184/255), align=pymupdf.TEXT_ALIGN_RIGHT)
    
    # 2. Footer Line
    # Color: #e2e8f0 (RGB: 226/255, 232/255, 240/255)
    page.draw_line(pymupdf.Point(40, h - 36), pymupdf.Point(w - 40, h - 36), color=(226/255, 232/255, 240/255), width=0.75)
    
    # Footer Left Text
    footer_left_rect = pymupdf.Rect(40, h - 32, w - 180, h - 16)
    page.insert_textbox(footer_left_rect, 
                        "LilyGo Aviation Avionics System | ESP32-S3 + BHI260AP + MIA-M10Q", 
                        fontname="helv", fontsize=8, color=(100/255, 116/255, 139/255), align=pymupdf.TEXT_ALIGN_LEFT)
    
    # Footer Right Text (Page numbering)
    footer_right_rect = pymupdf.Rect(w - 180, h - 32, w - 40, h - 16)
    page_str = f"第 {current_page_num} 页 / 共 {content_pages} 页"
    page.insert_textbox(footer_right_rect, 
                        page_str, 
                        fontname="cjk_zh", fontsize=8.5, color=(15/255, 23/255, 42/255), align=pymupdf.TEXT_ALIGN_RIGHT)

doc.save(pdf_out)
doc.close()

print(f"Successfully stamped headers and footers with page numbers to: {pdf_out}")
