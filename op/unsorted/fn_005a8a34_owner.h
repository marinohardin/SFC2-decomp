//	unsorted/fn_005a8a34_owner.h
//
//	The functions of this class are in unsorted/fn_005A8373.cpp.

#if !defined( fn_005a8a34_owner_h )
#define fn_005a8a34_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x4 guarding the integer fields at +0x20..+0x30 and the
// float fields at +0x34..+0x68; its name and the fields' meaning are not recovered.
class fn_005a8a34_owner {
public:
	long fn_005a8a34();
	long fn_005a8a51();
	long fn_005a8a6e();
	long fn_005a8a8b();
	long fn_005a8aa8();
	float fn_005a8ac5();
	float fn_005a8aeb();
	float fn_005a8b11();
	float fn_005a8b37();
	float fn_005a8b5d();
	float fn_005a8b83();
	float fn_005a8ba9();
	float fn_005a8bcf();
	float fn_005a8bf5();
	float fn_005a8c1b();
	float fn_005a8c41();
	float fn_005a8c67();
	float fn_005a8c8d();
	float fn_005a8cb3();

	long fVtable;
	tOptex fAccess;
	char fn_005a8a34_pad0[0x20 - 0x4 - sizeof(tOptex)];
	long fValue20;
	long fValue24;
	long fValue28;
	long fValue2c;
	long fValue30;
	float fValue34;
	float fValue38;
	float fValue3c;
	float fValue40;
	float fValue44;
	float fValue48;
	float fValue4c;
	float fValue50;
	float fValue54;
	float fValue58;
	float fValue5c;
	float fValue60;
	float fValue64;
	float fValue68;
};

#endif
