//	unsorted/fn_0059c139_owner.h
//
//	The functions of this class are in unsorted/fn_0059C000.cpp.

#if !defined( fn_0059c139_owner_h )
#define fn_0059c139_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x4 guarding fields it returns by reference or by value;
// its name and the fields' types are not recovered.
class fn_0059c139_owner {
public:
	long& fn_0059c139();
	long& fn_0059c156();
	long& fn_0059c173();
	long& fn_0059c190();
	long& fn_0059c1ad();
	long& fn_0059c1ca();
	long& fn_0059c1e7();
	long& fn_0059c207();
	long& fn_0059c227();
	long& fn_0059c247();
	long& fn_0059c267();
	long& fn_0059c287();
	long& fn_0059c2a7();
	long& fn_0059c2c7();
	long& fn_0059c2e7();
	long& fn_0059c307();
	long& fn_0059c327();
	long& fn_0059c347();
	long fn_0059c367();
	long fn_0059c387();
	long fn_0059c3a7();
	long& fn_0059c3c7();
	long& fn_0059c3e7();
	long fn_0059c407();
	long fn_0059c427();
	long fVtable;
	tOptex fAccess;
	char fn_0059c139_pad0[0x28 - 0x4 - sizeof(tOptex)];
	long fValue28;
	char fn_0059c139_pad1[0x38 - 0x28 - 0x4];
	long fValue38;
	char fn_0059c139_pad2[0x48 - 0x38 - 0x4];
	long fValue48;
	char fn_0059c139_pad3[0x58 - 0x48 - 0x4];
	long fValue58;
	char fn_0059c139_pad4[0x68 - 0x58 - 0x4];
	long fValue68;
	char fn_0059c139_pad5[0x78 - 0x68 - 0x4];
	long fValue78;
	char fn_0059c139_pad6[0x88 - 0x78 - 0x4];
	long fValue88;
	char fn_0059c139_pad7[0x98 - 0x88 - 0x4];
	long fValue98;
	char fn_0059c139_pad8[0xa8 - 0x98 - 0x4];
	long fValuea8;
	char fn_0059c139_pad9[0xb8 - 0xa8 - 0x4];
	long fValueb8;
	char fn_0059c139_pad10[0xc8 - 0xb8 - 0x4];
	long fValuec8;
	char fn_0059c139_pad11[0xd8 - 0xc8 - 0x4];
	long fValued8;
	char fn_0059c139_pad12[0xe8 - 0xd8 - 0x4];
	long fValuee8;
	char fn_0059c139_pad13[0xf8 - 0xe8 - 0x4];
	long fValuef8;
	char fn_0059c139_pad14[0x108 - 0xf8 - 0x4];
	long fValue108;
	char fn_0059c139_pad15[0x118 - 0x108 - 0x4];
	long fValue118;
	char fn_0059c139_pad16[0x128 - 0x118 - 0x4];
	long fValue128;
	char fn_0059c139_pad17[0x138 - 0x128 - 0x4];
	long fValue138;
	char fn_0059c139_pad18[0x148 - 0x138 - 0x4];
	long fValue148;
	long fValue14c;
	long fValue150;
	long fValue154;
	char fn_0059c139_pad22[0x164 - 0x154 - 0x4];
	long fValue164;
	char fn_0059c139_pad23[0x174 - 0x164 - 0x4];
	long fValue174;
	long fValue178;
};

#endif
