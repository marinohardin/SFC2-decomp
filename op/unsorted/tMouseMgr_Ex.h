//	tMouseMgr_Ex.h: a mouse manager with its timer response (RTTI; original file unknown).

#ifndef tMouseMgr_Ex_h
#define tMouseMgr_Ex_h 1

#include "Tiger/tTimerResponse.h"
#include "Tiger/tatomic.h"
#include "unsorted/tMouseMgr_Base.h"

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
public:
    unsigned char m_4[0x10]; // HYPOTHESIS: fields +4..+0x13, not touched here
    tAtomicLock m_lock;      // +0x14
    tTimer m_timer;          // +0x38
};

#endif	// tMouseMgr_Ex_h
