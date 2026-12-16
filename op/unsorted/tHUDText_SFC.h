#ifndef UNSORTED_THUDTEXT_SFC_H
#define UNSORTED_THUDTEXT_SFC_H

#include "unsorted/tHUDText_Base.h"
#include "unsorted/tBitmapFontEx.h"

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
    // HYPOTHESIS: slots 3 to 5 only hold their places; their signatures are not yet known.
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6(long param_1, long param_2, long param_3, long param_4);
    // HYPOTHESIS: a member of this class; the symbol table gives 0x0050b4d9 no class, but
    // 0x0050b3c8 passes it this.
    void fn_0050b4d9();

    long field_4;
    long field_8;
    long field_c;
    long field_10;
    long field_14;
    long field_18;
    char field_1c[0x0c];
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
