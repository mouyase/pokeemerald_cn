#include "text_chinese.h"

#include "fonts.h"
#include "text.h"

// 参考字库跳过 0x06 和 0x1B 两个 high-byte 区间，且 low byte 最大到 0xF6。
#define CHINESE_CODE_MAX_LOW  0xF7
#define CHINESE_NORMAL_STRIDE 0x10
#define CHINESE_SMALL_STRIDE  0x0B
#define CHINESE_NORMAL_WIDTH  12
#define CHINESE_SMALL_WIDTH   10

static u32 GetChineseGlyphId(u16 glyph, bool32 *isPunctuation);
static void DrawChineseGlyph1bpp(const u8 *src, u8 glyphSize, u16 *tileRows);
static bool32 GetChineseGlyphBit(const u8 *src, u8 glyphSize, u8 x, u8 y);
static void SetChineseTilePixel(u16 *tileRows, u8 x, u8 y, u8 value);
static u8 GetChineseTilePixel(const u16 *tileRows, u8 x, u8 y);
static u16 *GetChineseTileRow(u16 *tileRows, u8 x, u8 y);
static const u16 *GetChineseTileRowConst(const u16 *tileRows, u8 x, u8 y);

bool32 TryDecodeChineseGlyph(u16 currChar, u16 nextChar, bool32 isJapanese, u16 *glyph)
{
    // 日文控制路径仍交给原版 renderer，避免把假名误判成中文双字节。
    if (isJapanese == TRUE)
        return FALSE;

    if (currChar >= CHINESE_PUNCTUATION_BEGIN && currChar <= CHINESE_PUNCTUATION_END)
    {
        *glyph = currChar;
        return TRUE;
    }

    if (currChar < 0x01 || currChar > 0x1E || currChar == 0x06 || currChar == 0x1B || nextChar >= CHINESE_CODE_MAX_LOW)
        return FALSE;

    *glyph = (currChar << 8) | nextChar;
    return TRUE;
}

void DecompressGlyph_Chinese(u16 glyph, u8 fontId)
{
    const u8 *src;
    bool32 isPunctuation;
    u32 glyphId = GetChineseGlyphId(glyph, &isPunctuation);
    u8 glyphSize;
    u8 glyphStride;
    u8 glyphWidth;
    u16 tileRows[32] = {0};

    if (fontId == FONT_SMALL || fontId == FONT_SMALL_NARROW)
    {
        glyphSize = 9;
        glyphStride = CHINESE_SMALL_STRIDE;
        glyphWidth = CHINESE_SMALL_WIDTH;
        src = isPunctuation ? gFontChinesePunctuationSmallGlyphs : gFontChineseSmallGlyphs;
    }
    else
    {
        glyphSize = 11;
        glyphStride = CHINESE_NORMAL_STRIDE;
        glyphWidth = CHINESE_NORMAL_WIDTH;
        src = isPunctuation ? gFontChinesePunctuationNormalGlyphs : gFontChineseNormalGlyphs;
    }

    // 参考补丁先把 1bpp 中文字模转为四块 8x8 2bpp tile，再复用原版颜色查表解压。
    DrawChineseGlyph1bpp(src + glyphId * glyphStride, glyphSize, tileRows);
    DecompressGlyphTile(&tileRows[0], gCurGlyph.gfxBufferTop);
    DecompressGlyphTile(&tileRows[8], gCurGlyph.gfxBufferTop + 8);
    DecompressGlyphTile(&tileRows[16], gCurGlyph.gfxBufferBottom);
    DecompressGlyphTile(&tileRows[24], gCurGlyph.gfxBufferBottom + 8);

    gCurGlyph.width = glyphWidth;
    gCurGlyph.height = glyphSize + 1;
}

u32 GetGlyphWidth_Chinese(u8 fontId)
{
    if (fontId == FONT_SMALL || fontId == FONT_SMALL_NARROW)
        return CHINESE_SMALL_WIDTH;
    return CHINESE_NORMAL_WIDTH;
}

static u32 GetChineseGlyphId(u16 glyph, bool32 *isPunctuation)
{
    u32 high;
    u32 low;

    if (glyph <= CHINESE_PUNCTUATION_END)
    {
        *isPunctuation = TRUE;
        return glyph - CHINESE_PUNCTUATION_BEGIN;
    }

    *isPunctuation = FALSE;
    high = glyph >> 8;
    low = glyph & 0xFF;
    if (high > 0x1B)
        high--;
    if (high > 0x06)
        high--;
    high--;

    return high * CHINESE_CODE_MAX_LOW + low;
}

static void DrawChineseGlyph1bpp(const u8 *src, u8 glyphSize, u16 *tileRows)
{
    u8 y;

    for (y = 0; y < glyphSize; y++)
    {
        u8 x;

        for (x = 0; x < glyphSize; x++)
        {
            if (GetChineseGlyphBit(src, glyphSize, x, y))
            {
                SetChineseTilePixel(tileRows, x, y + 1, 1);
                if (GetChineseTilePixel(tileRows, x + 1, y + 2) == 0)
                    SetChineseTilePixel(tileRows, x + 1, y + 2, 2);
            }
        }
    }
}

static bool32 GetChineseGlyphBit(const u8 *src, u8 glyphSize, u8 x, u8 y)
{
    u32 bitIndex = y * glyphSize + x;

    return (src[bitIndex / 8] & (0x80 >> (bitIndex % 8))) != 0;
}

static void SetChineseTilePixel(u16 *tileRows, u8 x, u8 y, u8 value)
{
    u16 *row;
    u8 localX;

    if (x >= 16 || y >= 16)
        return;

    row = GetChineseTileRow(tileRows, x, y);
    localX = x & 7;
    *row &= ~(3 << ((7 - localX) * 2));
    *row |= value << ((7 - localX) * 2);
}

static u8 GetChineseTilePixel(const u16 *tileRows, u8 x, u8 y)
{
    const u16 *row;
    u8 localX;

    if (x >= 16 || y >= 16)
        return 0;

    row = GetChineseTileRowConst(tileRows, x, y);
    localX = x & 7;
    return (*row >> ((7 - localX) * 2)) & 3;
}

static u16 *GetChineseTileRow(u16 *tileRows, u8 x, u8 y)
{
    if (y < 8)
    {
        if (x < 8)
            return &tileRows[y];
        return &tileRows[8 + y];
    }

    if (x < 8)
        return &tileRows[16 + y - 8];
    return &tileRows[24 + y - 8];
}

static const u16 *GetChineseTileRowConst(const u16 *tileRows, u8 x, u8 y)
{
    if (y < 8)
    {
        if (x < 8)
            return &tileRows[y];
        return &tileRows[8 + y];
    }

    if (x < 8)
        return &tileRows[16 + y - 8];
    return &tileRows[24 + y - 8];
}
