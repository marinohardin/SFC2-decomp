#ifndef UNSORTED_THUDTEXT_SFC_H
#define UNSORTED_THUDTEXT_SFC_H

#include "unsorted/tHUDText_Base.h"
#include "unsorted/tBitmapFontEx.h"

class tGLSurface;

namespace tState_Namespace_HUDText
{

// HYPOTHESIS: member names and types come from the constructor's stores only.
// The base: the destructor (0x0050a360, its body at 0x0050a36a) ends by storing tHUDText_Base's
// vtable 0x007aae10, and the vtable 0x007aadf4 fills that base's five pure slots.
class tHUDText_SFC : public tHUDText_Base
{
public:
    tHUDText_SFC();
    virtual ~tHUDText_SFC();
    virtual void vfunction2();
    // HYPOTHESIS: slot 2 (vfunction3) only holds its place; its signature is not yet known.
    virtual void vfunction3();
    virtual void vfunction4(short* param_1, long param_2);
    virtual void vfunction5(tGLSurface* surface);
    virtual void vfunction6(long param_1, long param_2, long param_3, long param_4);
    // HYPOTHESIS: members of this class; the symbol table gives 0x0050a3cd, 0x0050a4d2 and
    // 0x0050b4d9 no class, but 0x0050a419 and 0x0050b3c8 pass them this. 0x0050a4d2 draws
    // one line: slot 5 hands it the surface, +0xc, the line's top and the line.
    bool fn_0050a3cd();
    void fn_0050a4d2(tGLSurface* surface, long x, long y, long* line);
    void fn_0050b4d9();
    // HYPOTHESIS: a member; slot 3 passes it this, the length, a new copy of its text and its
    // second argument.
    void fn_0050a552(long length, short* text, long param_3);

    long field_4;
    long field_8;
    long field_c;
    long field_10;
    long field_14;
    long field_18;
    // Slot 5 stores the locked surface's pixel format +0x38, pitch and bits here.
    unsigned long field_1c;
    long field_20;
    void* field_24;
    char field_28;
    // HYPOTHESIS: the font, as tScrollText_SFC::field_40: the destructor gives it up through
    // its slot 10 (+0x28) when it is set.
    tBitmapFontEx* field_2c;
};
// HYPOTHESIS: 0x30, from the last field the constructor stores (+0x2c); no allocation of the
// class has been read.
typedef char tHUDText_SFC_size_is_0x30[ sizeof( tHUDText_SFC ) == 0x30 ? 1 : -1 ];

}

#endif
