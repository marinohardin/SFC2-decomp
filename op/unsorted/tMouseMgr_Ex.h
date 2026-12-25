//	tMouseMgr_Ex.h: a mouse manager with its timer response (RTTI; original file unknown).

#ifndef tMouseMgr_Ex_h
#define tMouseMgr_Ex_h 1

#include "Tiger/tTimerResponse.h"
#include "Tiger/tatomic.h"
#include "unsorted/tMouseMgr_Base.h"

class tGLSurface;
class tGLSurfMgr;
struct tGLRectI;
struct tGLRgbQuad;

class tMouseMgr_Ex : public tMouseMgr_Base {
public:
    // tMouseMgr_Ex::tTimer (RTTI): the mouse manager's timer response, which
    // forwards the timer event to the manager that owns it.
    class tTimer : public tTimerResponse {
    public:
        tTimer(tMouseMgr_Ex *owner) : m_owner(owner) {}
        void fn_0040bd8d();
        tMouseMgr_Ex *m_owner; // +8
    };

    tMouseMgr_Ex();
    ~tMouseMgr_Ex();
    // The SDK's symbols: mDone is virtual, mAsync protected (the timer is a friend).
    // The names and signatures of the other virtuals are the SDK library's symbols too. mPreFlip
    // calls slot 10, and tSfcMouseMgr_Ex forwards to slots 1 to 10 of its member with these
    // argument counts.
    // HYPOTHESIS: the order of the three slots without arguments (3, 5 and 6).
    virtual unsigned char mInit(void *a, void *b, tGLSurfMgr *surfMgr, unsigned char useTimer, unsigned char videoMemory);    // slot 1, 0x006a3140
    virtual void mDone();    // slot 2, 0x006a3350
    virtual void mUpdateMouse();    // 0x006a4140
    virtual unsigned char mShowCursor(unsigned char show);    // slot 4, 0x006a3600
    virtual void mEnterCriticalSection();    // 0x006a3730
    virtual void mLeaveCriticalSection();    // 0x006a3750
    // The compiler places overloads in reverse order: the nine-argument one is slot 7.
    virtual void mSetImage(const unsigned char *, unsigned int, unsigned int, long, const tGLRgbQuad *, int, int, unsigned int);    // 0x006a3760
    virtual void mSetImage(const unsigned char *, unsigned int, unsigned int, long, const tGLRgbQuad *, int, int, const unsigned char *, long);    // 0x006a3be0
    virtual unsigned char mPreFlip(tGLSurface *surface);    // slot 9, 0x006a34b0
    virtual void mPostFlip(tGLSurface *surface);    // slot 10, 0x006a35c0
protected:
    friend class tTimer;
    void mAsync();
    void mResetMembers();
    unsigned char mSaveMouseImage(const tGLRectI &rect, tGLSurface *surface);    // 0x006a42c0
    unsigned char mEraseOldSaveNew(const tGLRectI &rect, unsigned char *overlap);    // 0x006a43b0
    unsigned char mCopyImage(const tGLRectI &rect, tGLSurface *dest, tGLSurface *source, unsigned int x, unsigned int y, unsigned char transparent, unsigned int color);    // 0x006a2fe0
public:
    // HYPOTHESIS: the types of the members only mResetMembers (0x006a30e0) places.
    void *m_4;               // mInit's first two arguments, which mPreFlip passes to
    void *m_8;               // tDMPEvt::mGetLocalMousePos
    unsigned char m_c;
    unsigned char m_d;
    tGLSurface *m_10;        // the surface whose bounds are kept at +0x48 (0x006a2fe0)
    tAtomicLock m_lock;      // +0x14
    tTimer m_timer;          // +0x38
    unsigned char m_44;
    int m_48;                // +0x48 to +0x54: a tGLRectI, the bounds of m_10 (0x006a2fe0)
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    tGLSurface *m_7c;        // +0x7c to +0x84: three 32 by 32 surfaces mInit creates
    tGLSurface *m_80;
    tGLSurface *m_84;
    int m_88;
    unsigned int m_8c;       // the front surface's bits per pixel (mInit)
};

#endif	// tMouseMgr_Ex_h
