// Unit:      unsorted/tPhysicalEntity_00412F67.cpp
// Evidence:  marker (original file unknown)

#include "Source/entity/entity_physical.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00412f44
void fn_00412f44()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008e0b10; its name is not known.
// FUNCTION: STARFLEETOP 0x00412f55
tMatrix g_008e0b10;

// FUNCTION: STARFLEETOP 0x00412f67
tPhysicalEntity::tPhysicalEntity()
{
	fClassification |= 1;
	field_0x88 = 0;
	field_0x8c = 0;
	field_0x90 = 0;
	field_0x92 = 0;
	field_0x94 = 0;
	field_0xdc = -1;
	field_0xe0 = 0;
	field_0xe2 = 0;
	field_0xe4 = 0;
	field_0xe6.mSet(0.0f, 0.0f, 0.0f);
	field_0xf2.mSet(0.0f, 0.0f, 0.0f);
	field_0x100 = 0;
	field_0x104 = -1;
	field_0x108 = -1;
	field_0x10c = 0;
	field_0x110 = false;
	field_0x114 = 0;
	field_0x118 = 0;
	*(char *)&field_0x11c = 0;
	field_0x13c[0] = 0;
	field_0x15c[0] = 0;
	field_0x17c = 0.0f;
	field_0x180 = 0;
	field_0x184 = 0;
	field_0x188 = 0;
	field_0x18c = -1;
	field_0x190 = false;
	field_0x194 = -1;
	field_0x198.mSet(0.0f, 0.0f, 0.0f);
	field_0x1b4 = 0;
	field_0x1b8 = 0;
}
