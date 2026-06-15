#ifndef GUARD_CN_TEXT_CHINESE_H
#define GUARD_CN_TEXT_CHINESE_H

#include "global.h"

// 中文码表沿用参考补丁：0x36-0x3E 为单字节标点，汉字使用 high/low 双字节。
#define CHINESE_PUNCTUATION_BEGIN 0x36
#define CHINESE_PUNCTUATION_END   0x3E

bool32 TryDecodeChineseGlyph(u16 currChar, u16 nextChar, bool32 isJapanese, u16 *glyph);
void DecompressGlyph_Chinese(u16 glyph, u8 fontId);
u32 GetGlyphWidth_Chinese(u8 fontId);

#endif
