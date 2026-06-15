#ifndef GUARD_FONTS_H
#define GUARD_FONTS_H

extern const u16 gFontNormalLatinGlyphs[];
extern const u8 gFontNormalLatinGlyphWidths[];
extern const u16 gFontNormalJapaneseGlyphs[];
extern const u16 gFontSmallLatinGlyphs[];
extern const u8 gFontSmallLatinGlyphWidths[];
extern const u16 gFontSmallJapaneseGlyphs[];
extern const u16 gFontShortLatinGlyphs[];
extern const u8 gFontShortLatinGlyphWidths[];
extern const u16 gFontShortJapaneseGlyphs[];
extern const u8 gFontShortJapaneseGlyphWidths[];
extern const u16 gFontNarrowLatinGlyphs[];
extern const u8 gFontNarrowLatinGlyphWidths[];
extern const u16 gFontSmallNarrowLatinGlyphs[];
extern const u8 gFontSmallNarrowLatinGlyphWidths[];

#if CHINESE
// 中文字库来自 cn/，和上游 PNG 字体管线分离，方便后续同步 upstream。
extern const u8 gFontChinesePunctuationNormalGlyphs[];
extern const u8 gFontChineseNormalGlyphs[];
extern const u8 gFontChinesePunctuationSmallGlyphs[];
extern const u8 gFontChineseSmallGlyphs[];
#endif

#endif // GUARD_FONTS_H
