#ifndef TIGER_TUNIFONT_H
#define TIGER_TUNIFONT_H

#include "Tiger/tFontmgr.h"

enum eTypeface {};
enum eFontStyle {};
enum ePointSize {};

class tUniFont {
public:
    tUniFont(eTypeface, eFontStyle, ePointSize);
    // MATCH-ONLY: 0x004b6463 calls the out-of-line copy (0x0066c390), so its unit asks for the
    // declaration alone; every other unit expands the body.
#ifdef TUNIFONT_DTOR_OUT_OF_LINE
    virtual ~tUniFont();
#else
    virtual ~tUniFont() {}
#endif
    void* scalar_deleting_destructor(unsigned char);
    void mSetFontID(unsigned long);
    const tCharInfo* mGetCharInfo(unsigned short) const;
    void mChangePtSize(ePointSize);
    void mSetFont(eTypeface, eFontStyle, ePointSize);
    const unsigned long mGetCharWidth(unsigned short) const;
    const unsigned long mGetTextWidth(const unsigned short*) const;
    const unsigned long mGetFontHeight(unsigned short) const;

    eTypeface mTypeface;   // HYPOTHESIS: name
    eFontStyle mStyle;     // HYPOTHESIS: name
    ePointSize mPointSize; // HYPOTHESIS: name
    unsigned long mFontID; // HYPOTHESIS: name
};

#endif
