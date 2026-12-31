// Unit:      unsorted/fn_0040CCFF.cpp
// Functions: 0x0040ccff to 0x0040cdb8, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>
#include <stdlib.h>

extern "C" int CPU_Identify(char* vendor, int* a, int* b, int* c, char* name);

void fn_0040ccff();
void fn_0040cd8d(float value, float *result);
void fn_0040cda1(float value, float *result);
extern "C" void M3DK6_LpSqrt(float value, float *result);

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040ccf3
void fn_0040ccf3()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a pointer to one of two routines, chosen by a feature bit.
extern void (*g_008ac574)(float, float *);
// HYPOTHESIS: a square root table over the top 14 mantissa bits, one half for each parity of the
// exponent.
extern int g_008ac578[0x8000];

// HYPOTHESIS: the float's bits are reached through a volatile pointer (the zero stores stay) and
// the low-bit mask is a local (the two masks stay apart).
// FUNCTION: STARFLEETOP 0x0040ccff
void fn_0040ccff()
{
	int i;
	float f;
	volatile int* bits = (volatile int*)&f;
	int mask = 0xfffffe00;

	for (i = 0; i < 0x4000; i++)
	{
		*bits = 0;
		*bits = (i << 9) | (0x7f << 23);
		f = (float)sqrt(f);
		g_008ac578[i] = *bits & 0x7fffff & mask;

		*bits = 0;
		*bits = (i << 9) | (0x80 << 23);
		f = (float)sqrt(f);
		g_008ac578[i + 0x4000] = *bits & 0x7fffff & mask;
	}
}

// FUNCTION: STARFLEETOP 0x0040cd8d
void fn_0040cd8d(float value, float *result)
{
	M3DK6_LpSqrt(value, result);
}

// FUNCTION: STARFLEETOP 0x0040cda1
void fn_0040cda1(float value, float *result)
{
	*result = (float)sqrt(value);
}

// HYPOTHESIS: the parameter types of CPU_Identify and what its outputs hold.
// FUNCTION: STARFLEETOP 0x0040cdb8
void fn_0040cdb8()
{
	int a;
	int b;
	int c;
	char vendor[16];
	char name[128];
	int features = CPU_Identify(vendor, &a, &b, &c, name);

	g_008ac574 = fn_0040cd8d;
	if (!(features & 0x200))
		g_008ac574 = fn_0040cda1;
	fn_0040ccff();
}
