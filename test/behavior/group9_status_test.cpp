#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "STATUS/STATUS.h"
#include "ui_controls.h"

SD1_TEST(group9_status_layout_uses_removed_glyph_width)
{
    FakeVapi api;
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    font->m_api = &api;
    font->m_scale = 1.0f;
    font->m_tail.m_fontCount = 1;
    strcpy(font->m_fonts[0].faceName, "x");
    font->m_fonts[0].height = 10;
    font->m_fonts[0].glyphs[(unsigned char)'a'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)'b'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)'c'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)'d'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)' '].cx = 2;
    font->m_fonts[0].glyphs[(unsigned char)','].cx = 2;
    CEdit *edit = (CEdit *)calloc(1, sizeof(CEdit));
    edit->m_font = font;
    strcpy(edit->m_fontName, "x");
    edit->m_fontSize = 10;
    edit->m_rect.left = 0;
    edit->m_rect.right = 20;
    edit->m_rect.top = 0;
    edit->m_rect.bottom = 100;
    int lineCount = edit->Layout(21, "ab ,cd", 20);
    SD1_CHECK_INT(lineCount, 2);
    SD1_CHECK_INT(edit->m_lines[0].count, 3);
    SD1_CHECK_INT((int)edit->m_lines[0].width, 18);
    SD1_CHECK_INT(edit->m_lines[1].count, 3);
    SD1_CHECK_INT((int)edit->m_lines[1].width, 18);
    free(edit);
    free(font);
}
