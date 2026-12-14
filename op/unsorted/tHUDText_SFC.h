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
