#include "unsorted/tFx_Base.h"

void fn_004f094f();
float fn_004dda6f(int aValue);
float fn_004dda7b();
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock

// RTTI: base tFx_Base, vftable 0x007aa128 (slot 2 0x004f0f3d and slot 12 0x004f09d3 are this
// class's). Size 0x38 (RTTI's estimate). Member names are offsets; only the members this unit's
// function uses are declared. HYPOTHESIS: the third argument of slot 12 is the float the base
// declares; this override stores it whole.
class tFx_ESG : public tFx_Base
{
public:
	tFx_ESG(float a, int b);
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	float	field_20;
	tPoint3	field_24;
	float	field_30;
	float	field_34;
};

typedef char tFx_ESG_size_is_0x38[sizeof(tFx_ESG) == 0x38 ? 1 : -1];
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
