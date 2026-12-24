#include "unsorted/tFx_Base.h"

void fn_004f094f();
float fn_004dda6f(int aValue);
float fn_004dda7b();
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock

#include "unsorted/tFx_ESG.h"
















// The class was a stand-in with its own slots; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x004f0960
tFx_ESG::tFx_ESG(float a, int b)
{
	fn_004f094f();
	field_34 = 1.0f - fn_004dda7b() / (fn_004dda6f(b) + fn_004dda7b());
	field_0e = 1;
	field_10 = a;
	field_20 = g_0092f61c;
}

// FUNCTION: STARFLEETOP 0x004f09d3
void tFx_ESG::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_24 = p;
	field_14 = field_24;
	field_30 = a;
}
