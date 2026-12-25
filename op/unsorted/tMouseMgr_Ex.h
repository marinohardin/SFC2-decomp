//	tMouseMgr_Ex.h: a mouse manager with its timer response (RTTI; original file unknown).

#ifndef tMouseMgr_Ex_h
#define tMouseMgr_Ex_h 1

#include "Tiger/tTimerResponse.h"
#include "Tiger/tatomic.h"
#include "unsorted/tMouseMgr_Base.h"

class tGLSurface;
struct tGLRectI;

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
    virtual void mDone();
protected:
    friend class tTimer;
    void mAsync();
    void mResetMembers();
    unsigned char mCopyImage(const tGLRectI &rect, tGLSurface *dest, tGLSurface *source, unsigned int x, unsigned int y, unsigned char transparent, unsigned int color);    // 0x006a2fe0
public:
    // HYPOTHESIS: the types of the members only mResetMembers (0x006a30e0) places.
    unsigned char m_4[8];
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
    int m_7c;
    int m_80;
    int m_84;
    int m_88;
    int m_8c;
};

#endif	// tMouseMgr_Ex_h
