#ifndef UNSORTED_THUDTEXT_SFC_H
#define UNSORTED_THUDTEXT_SFC_H

namespace tState_Namespace_HUDText
{

// HYPOTHESIS: member names and types come from the constructor's stores only; the base class,
// if any (tHUDText_Base has no header yet), is not declared here.
class tHUDText_SFC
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
    long field_2c;
};

}

#endif
