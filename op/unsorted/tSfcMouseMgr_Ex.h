//	tSfcMouseMgr_Ex.h: the game's mouse manager (RTTI; original file unknown).

#ifndef tSfcMouseMgr_Ex_h
#define tSfcMouseMgr_Ex_h 1

#include "unsorted/tSfcMouseMgr.h"
#include "unsorted/tMouseMgr_Ex.h"

class fn_0040b688_cursor;

class tSfcMouseMgr_Ex : public tSfcMouseMgr {
public:
    tSfcMouseMgr_Ex();
    virtual ~tSfcMouseMgr_Ex();
    virtual void vfunction2();
    fn_0040b688_cursor *m_cursors; // +4
    fn_0040b688_cursor *m_8;       // +8 HYPOTHESIS: the current cursor
    tMouseMgr_Ex m_c;              // +0xc
};

#endif	// tSfcMouseMgr_Ex_h
