//	fn_006B7000.h: the run-length sprite functions of unsorted/fn_006B7000.cpp.
// Evidence:  names and signatures from the SDK's symbols (original file unknown)

#ifndef fn_006B7000_h
#define fn_006B7000_h 1

// Four ints: left, top, right, bottom. The class is in Tiger/tfontDraw.cpp; a unit that defines
// or calls one of these functions needs the whole class.
struct tGLRectI;

// tGLSprite::mDrawOntoSurface (0x006a69a0) picks one by the surface's bit depth. The rectangle
// clips the destination; `bits` and `pitch` are the destination surface, `rows` the sprite's
// table of row pointers. HYPOTHESIS: the names of the six ints, from the clip arithmetic.
void Draw8BitRunLenSpriteTo8BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows);    // 0x006b70d0
void Draw16BitRunLenSpriteTo16BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows);    // 0x006b72c0
void Draw24BitRunLenSpriteTo24BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows);    // 0x006b74e0
void Draw32BitRunLenSpriteTo32BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows);    // 0x006b7700

#endif
