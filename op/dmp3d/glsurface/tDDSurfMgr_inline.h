//	tDDSurfMgr_inline.h: tDDSurfMgr's destructor and mDone, which the original expands in place.
// MATCH-ONLY: in a header, so that unsorted/fn_006B4000.cpp, which emits the vtable for the
// creator, has the same deleting destructor as
// dmp3d/glsurface/tDDSurfMgr.cpp, which claims both.

#ifndef tDDSurfMgr_inline_h
#define tDDSurfMgr_inline_h 1

#include "dmp3d/glsurface/tDDSurfMgr.h"
#include "unsorted/tGLSurfMgr.h"

inline tDDSurfMgr::~tDDSurfMgr()
{
    mDone();
    fMaster = NULL;
}

// The body of mDone (0x006b37b0), claimed in dmp3d/glsurface/tDDSurfMgr.cpp.
// HYPOTHESIS: the call of tGLSurfMgr's is the base call; tDDSurfMgr.h does not declare the base yet,
// hence the cast.
// MATCH-ONLY: a macro, so that the claim stands on a definition in that unit and
// unsorted/fn_006B4000.cpp expands the same body in the destructor.
#define TDDSURFMGR_DONE_BODY \
    fFlag4 = 0; \
    ((tGLSurfMgr*)this)->tGLSurfMgr::mDone(); \
 \
    if (m620) \
    { \
        m620->mRelease(); \
        m620 = NULL; \
    } \
    if (m6a4) \
    { \
        m6a4->mRelease(); \
        m6a4 = NULL; \
    } \
    if (m758) \
    { \
        m758->Release(); \
        m758 = NULL; \
    } \
    if (m72c) \
    { \
        m72c->Release(); \
        m72c = NULL; \
    } \
    if (fDDFront) \
    { \
        fDDFront->Release(); \
        fDDFront = NULL; \
    } \
    if (m738) \
        mRestoreDisplayMode(); \
    if (fDD2) \
    { \
        fDD2->Release(); \
        fDD2 = NULL; \
    } \
    if (fDD) \
    { \
        fDD->Release(); \
        fDD = NULL; \
    } \
 \
    if (fHWnd && fOldWndProc && IsWindow(fHWnd)) \
        SetWindowLong(fHWnd, GWL_WNDPROC, (LONG)fOldWndProc); \
    fOldWndProc = NULL; \
 \
    mResetDataMembers();

#endif // tDDSurfMgr_inline_h
