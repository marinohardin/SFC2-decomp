// Unit: unsorted/fn_004572B0.cpp (marker unit; original file unknown)

#include <windows.h>
#include <stdio.h>

#include "Tiger/tstring.h"
#include "unsorted/tEntityShip.h"

// HYPOTHESIS: the class of 0x004572d6 is not known (no vtable); it returns this, so it is
// written as a constructor. Member types follow the widths of its stores.
class fn_004572d6_Object
{
public:
	fn_004572d6_Object();

	long field_0;
	bool field_4;
	bool field_5;
	long field_8[5];
	long field_1c;
	bool field_20;
	bool field_21;
	bool field_22;
	bool field_23;
	bool field_24;
	bool field_25;
	long field_28;
	long field_2c;
	long field_30;
	char field_34[11];
	char field_3f[11];
	long field_4c;
	long field_50;
	long field_54;
};

// FUNCTION: STARFLEETOP 0x004572d6
fn_004572d6_Object::fn_004572d6_Object()
{
	field_0 = 0;
	field_4 = false;
	field_5 = true;
	field_8[0] = 5;
	field_8[1] = 5;
	field_8[2] = 5;
	field_8[3] = 5;
	field_8[4] = 5;
	field_1c = 0;
	field_20 = false;
	field_21 = false;
	field_22 = false;
	field_23 = false;
	field_24 = false;
	field_25 = false;
	field_28 = 0;
	field_2c = 0;
	field_30 = 0;
	for (int i = 0; i < 10; i++)
		field_34[i] = 0;
	for (int j = 0; j < 10; j++)
		field_3f[j] = 0;
	field_4c = 100;
	field_50 = 100;
	field_54 = 3;
}

// HYPOTHESIS: the name of the global string and the parameter names; it is the file name handed
// to WritePrivateProfileString. __stdcall follows from the callee popping its three arguments.
extern tString g_0090b600;

// FUNCTION: STARFLEETOP 0x00457841
void __stdcall fn_00457841(const char *section, const char *key, int value)
{
	tString fileName(g_0090b600);
	char text[256];
	sprintf(text, "%i", value);
	WritePrivateProfileString(section, key, text, fileName.mCharStr());
}

// HYPOTHESIS: the object slot 93 (offset 0x174) of the object at 0xad4 returns; only slot 107
// (offset 0x1ac) is called here, without arguments, for a truth value.
class fn_00457d02_System
{
public:
	virtual void vfunction0(); virtual void vfunction1(); virtual void vfunction2();
	virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
	virtual void vfunction6(); virtual void vfunction7(); virtual void vfunction8();
	virtual void vfunction9(); virtual void vfunction10(); virtual void vfunction11();
	virtual void vfunction12(); virtual void vfunction13(); virtual void vfunction14();
	virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17();
	virtual void vfunction18(); virtual void vfunction19(); virtual void vfunction20();
	virtual void vfunction21(); virtual void vfunction22(); virtual void vfunction23();
	virtual void vfunction24(); virtual void vfunction25(); virtual void vfunction26();
	virtual void vfunction27(); virtual void vfunction28(); virtual void vfunction29();
	virtual void vfunction30(); virtual void vfunction31(); virtual void vfunction32();
	virtual void vfunction33(); virtual void vfunction34(); virtual void vfunction35();
	virtual void vfunction36(); virtual void vfunction37(); virtual void vfunction38();
	virtual void vfunction39(); virtual void vfunction40(); virtual void vfunction41();
	virtual void vfunction42(); virtual void vfunction43(); virtual void vfunction44();
	virtual void vfunction45(); virtual void vfunction46(); virtual void vfunction47();
	virtual void vfunction48(); virtual void vfunction49(); virtual void vfunction50();
	virtual void vfunction51(); virtual void vfunction52(); virtual void vfunction53();
	virtual void vfunction54(); virtual void vfunction55(); virtual void vfunction56();
	virtual void vfunction57(); virtual void vfunction58(); virtual void vfunction59();
	virtual void vfunction60(); virtual void vfunction61(); virtual void vfunction62();
	virtual void vfunction63(); virtual void vfunction64(); virtual void vfunction65();
	virtual void vfunction66(); virtual void vfunction67(); virtual void vfunction68();
	virtual void vfunction69(); virtual void vfunction70(); virtual void vfunction71();
	virtual void vfunction72(); virtual void vfunction73(); virtual void vfunction74();
	virtual void vfunction75(); virtual void vfunction76(); virtual void vfunction77();
	virtual void vfunction78(); virtual void vfunction79(); virtual void vfunction80();
	virtual void vfunction81(); virtual void vfunction82(); virtual void vfunction83();
	virtual void vfunction84(); virtual void vfunction85(); virtual void vfunction86();
	virtual void vfunction87(); virtual void vfunction88(); virtual void vfunction89();
	virtual void vfunction90(); virtual void vfunction91(); virtual void vfunction92();
	virtual void vfunction93(); virtual void vfunction94(); virtual void vfunction95();
	virtual void vfunction96(); virtual void vfunction97(); virtual void vfunction98();
	virtual void vfunction99(); virtual void vfunction100(); virtual void vfunction101();
	virtual void vfunction102(); virtual void vfunction103(); virtual void vfunction104();
	virtual void vfunction105(); virtual void vfunction106();
	virtual bool vfunction107();
};

// HYPOTHESIS: the class of 0x00457d02 is not known; only the ship pointer at offset 0 is read.
class fn_00457d02_Object
{
public:
	bool fn_00457d02();

	tEntityShip *field_0;
};

// HYPOTHESIS: asks the object slot 93 of the ship's object at 0xad4 returns, or answers no
// when there is none.
// FUNCTION: STARFLEETOP 0x00457d02
bool fn_00457d02_Object::fn_00457d02()
{
	fn_00457d02_System *system = (fn_00457d02_System *)field_0->field_ad4->vfunction93();
	if (!system)
		return false;
	return system->vfunction107();
}
