//	tSfcApp3d.h: tSfcApp3d, the game's 3D application.
// Evidence:  RTTI (base tApp3dBase), vftable 0x00795970; original file unknown.

#ifndef tSfcApp3d_h
#define tSfcApp3d_h 1

#include "unsorted/tApp3dBase.h"

// HYPOTHESIS: a member object at +0x24 whose constructor is 0x005298a6; its type is unknown.
class fn_005298a6_Member {
public:
	fn_005298a6_Member();
	// HYPOTHESIS: the member has a destructor; ~tSfcApp3d (0x0040ab43) calls it.
	~fn_005298a6_Member();
	// HYPOTHESIS: shuts the member down; the shutdown at 0x0040ab7e calls it on &m_field24.
	void fn_0040147b();
	// HYPOTHESIS: starts the member up; vfunction21 passes it the result of 0x006997b0.
	void fn_004013f0(int);

	// HYPOTHESIS: the member sits at +0x24, not +0x21, so it holds at least one
	// four-byte field; its contents are unknown.
	int m_field0;
	// HYPOTHESIS: tMyApp::tMyApp allocates 0x2c bytes for tSfcApp3d, four past m_field0; the
	// word is placed in this member.
	int m_field4;
};

// HYPOTHESIS: field names and types are unknown; offsets are from the constructor only.
class tSfcApp3d : public tApp3dBase {
public:
	tSfcApp3d();
	virtual ~tSfcApp3d();
	void vfunction12();
	void fn_0040ab7e();
	void fn_0040acb6();
	virtual bool vfunction21(tApplication *);
	// HYPOTHESIS: the per-frame update; the base slot it overrides is not established.
	bool vfunction13();
	void vfunction9(tView3D *);
	void vfunction8(tView3D *);
	void vfunction1(tView3D *);
	void vfunction3(tView3D *);
	void vfunction2(tView3D *);
	void vfunction4(tView3D *);
	void vfunction5();
	void vfunction6();
	bool vfunction15(unsigned int);
	bool vfunction16(unsigned int);
	bool vfunction17(int, int, int, int);
	bool vfunction22(char *);
	bool fn_0040b539();

	char m_field18;    // +0x18
	char m_field19;    // +0x19
	char m_field1A;    // +0x1a
	int m_field1C;     // +0x1c
	char m_field20;    // +0x20
	fn_005298a6_Member m_field24;    // +0x24
};

#endif	// tSfcApp3d_h
