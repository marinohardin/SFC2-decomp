#include "unsorted/t3DVisual.h"

// FUNCTION: STARFLEETOP 0x0042f2de
int t3DVisual::vfunction2()
{
	vfunction4();
	return 0;
}

// FUNCTION: STARFLEETOP 0x0042f2e6
int t3DVisual::vfunction3()
{
	return ++m04;
}

// FUNCTION: STARFLEETOP 0x0042f2ed
const char *t3DVisual::vfunction5()
{
	return "";
}

// FUNCTION: STARFLEETOP 0x0042f2f3
void t3DVisual::vfunction8(void *param_1, float param_2, float param_3, int param_4)
{
}

// FUNCTION: STARFLEETOP 0x0042f2f6
bool t3DVisual::vfunction11(tPoint3 *out, const char *name)
{
	return false;
}

// FUNCTION: STARFLEETOP 0x0042f2fb
bool t3DVisual::vfunction13(tPoint3 *out, const char *name, unsigned int index)
{
	return false;
}

// FUNCTION: STARFLEETOP 0x0042f300
unsigned int t3DVisual::vfunction14(const char *name)
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x0042f305
float t3DVisual::vfunction16()
{
	return 1.0f;
}

// FUNCTION: STARFLEETOP 0x0042f30c
bool t3DVisual::fn_0042f30c(int param_1, int param_2, int param_3, int param_4, int param_5)
{
	return false;
}

// MATCH-ONLY: stands for a use not written; with inlining off the call makes the compiler emit
// the destructor, its vtable and its deleting destructor.
#pragma inline_depth(0)
void fn_0042f311_use( t3DVisual* object )
{
	object->t3DVisual::~t3DVisual();
}
#pragma inline_depth()
