//	tINIMgr.h: tINIMgr, the manager of the current INI file. Its functions are in unsorted/tINIMgr.cpp.
// Evidence:  class (RTTI: vftable 0x00795c0c; original file unknown)

#ifndef tINIMgr_h
#define tINIMgr_h 1

#include "Tiger/tinifile.h"

class tINIMgr {
public:
	tINIMgr() : m_field4(0) {}
	virtual ~tINIMgr() { fn_0040cf2e(); }
	virtual void fn_0040cf12(const char* param_1);
	// HYPOTHESIS: 0x0040cf2e is the virtual at vftable slot +8; 0x0040cf12 calls it
	// through the vftable before replacing the member at +4.
	virtual void fn_0040cf2e();
	virtual void fn_0040cf4b();
	virtual int fn_0040cf58(int param_1, int param_2, int param_3);
	virtual unsigned char fn_0040cf8b(int param_1, int param_2, int param_3);
	virtual int fn_0040cfbe(int param_1, int param_2, int param_3);
	virtual unsigned char fn_0040cff2(int param_1, int param_2, int param_3);
	virtual int fn_0040d025(int param_1, int param_2, int param_3, int param_4, int param_5);
	virtual unsigned char fn_0040d05e(int param_1, int param_2, int param_3);
	tINIMgr* fn_0040cec0(unsigned int flags);
private:
	tINIFile* m_field4;
};

#endif	// tINIMgr_h
