#include "Source/entity/tEntity_Tractor.h"

tFx_Tractor* fn_0050786e();
void fn_0040ed22(tSFCStream &s, unsigned char mode);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040e689(tSFCStream &s);
void fn_0040ec85(int aSize, void *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x0041bb65
// The effect is created in the initializer list: the vtable store follows it.
tEntity_Tractor::tEntity_Tractor(tID aEntity, tID aTarget)
	: field_0x90(fn_0050786e())
{
	field_0xb0 = -1.0;
	field_0x9c = aTarget;
	field_0xac = aEntity;
}

// FUNCTION: STARFLEETOP 0x0041bbbf
int tEntity_Tractor::vfunction18()
{
	return 0x10;
}

// FUNCTION: STARFLEETOP 0x0041bbc3
// FUNCTION: STARFLEETOP 0x0041bbdf
tEntity_Tractor::~tEntity_Tractor()
{
	if (field_0x90)
	{
		field_0x90->vfunction10();
		field_0x90 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041bc2c
void tEntity_Tractor::vfunction11(tSFCStream &s, int32u mode)
{
	tEntity::vfunction11(s, mode);
	fn_0040ed22(s, mode);
	fn_0040ecfd("Entity tractor:", s, mode);
	fn_0040e689(s);
	fn_0040ec85(8, &fBirthTime, s, mode, "fBirthTime");
	fn_0040eb35(&fScale, s, mode, "fScale");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x0051a92b
float tEntity_Tractor::vfunction14()
{
	return 0.0f;
}
