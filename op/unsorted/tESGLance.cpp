//	tESGLance.cpp: tESGLance's members (original file unknown).
// Evidence:  class (functions of this class outside every evidenced unit)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tESGLance.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0040ce21_type.h"

extern tEntityMgr g_008e1060;

int fn_00453c60(const char* param_1, int param_2, int param_3);

// HYPOTHESIS: the table passed with its entry count, of the same kind as tPhaserBank's tables.
extern const float g_0085640c[];

// HYPOTHESIS: two constant floats, copied into the lance by 0x004ddf45.
extern const float g_007a7048;
extern const float g_007a704c;

// HYPOTHESIS: a third constant float after them (4.0), read by 0x004ddfec.
extern const float g_007a7050;

// HYPOTHESIS: a constant float, returned by 0x004de023.
extern const float g_007961ac;

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx before this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// HYPOTHESIS: a global matrix at 0x0092eca8; its name is not known.
// FUNCTION: STARFLEETOP 0x004dddba
// FUNCTION: STARFLEETOP 0x004dddcb
tMatrix g_0092eca8;

// FUNCTION: STARFLEETOP 0x004ddddd
tESGLance::tESGLance(int param_1, fn_004e1e99_arg* param_2)
	: tBaseWeapon(param_1)
{
	static fn_0040ce21_type marker("Insert something witty here");
	fWeaponType = param_2->field_00;
	field_100 = param_2->field_04;
	field_104 = param_2->field_08;
	field_108 = param_2->field_0c;
	vfunction65(0);
	vfunction124(0);
	field_18 = fn_00453c60("ESGLance", 39067, 0);
	vfunction148();
	field_38 = g_007a7048;
	field_110 = 13;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ddea0 _$E8

// FUNCTION: STARFLEETOP 0x004ddea1
unsigned tESGLance::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
	static fn_0040ce21_type marker("tESGLance::mStreamOutSystemSpecificData");

	return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ddee5 _$E10

// FUNCTION: STARFLEETOP 0x004ddee6
void tESGLance::vfunction148()
{
	// MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	// MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(g_0085640c, 2);
}

// FUNCTION: STARFLEETOP 0x004ddf0b
int tESGLance::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_f4 < 70.0f)
		return 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x004ddf45
void tESGLance::vfunction65(char param_1)
{
	field_fc = param_1;
	field_38 = g_007a7048;
	fMainWeaponPowerRequest = g_007a704c;
	vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004ddf73
void tESGLance::vfunction124(int param_1)
{
	fHolding = param_1;
	float request = (4 - param_1) * fMainWeaponPowerRequest;
	vfunction71(param_1 * g_007a704c);
	field_34 = request;
}

// FUNCTION: STARFLEETOP 0x004ddfb9
float tESGLance::vfunction143(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 < fHolding || param_1 >= vfunction106()))
		return 0.0f;
	return 4.0f;
}

// FUNCTION: STARFLEETOP 0x004ddfec
float tESGLance::vfunction142(char param_1, unsigned char param_2)
{
	if (param_1 != -1 && (param_1 >= fHolding || param_1 >= vfunction106()))
		return 0.0f;
	return g_007a7050;
}

// FUNCTION: STARFLEETOP 0x004de01f
int tESGLance::fn_004de01f()
{
	return 0x10;
}

// FUNCTION: STARFLEETOP 0x004de023
float tESGLance::vfunction118(unsigned char param_1)
{
	return g_007961ac;
}

// FUNCTION: STARFLEETOP 0x004de02c
float tESGLance::vfunction114(unsigned char param_1, int param_2, int param_3)
{
	return g_007961ac;
}

// FUNCTION: STARFLEETOP 0x004df93d
bool tESGLance::vfunction134()
{
	return field_3c >= field_38 && field_10 > 0 && vfunction64();
}

// FUNCTION: STARFLEETOP 0x004eb3bf
char tESGLance::vfunction140()
{
	return field_110;
}
