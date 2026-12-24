// Unit:      unsorted/tFx_HeavyPhoton.cpp
// Functions: 0x004f616a to 0x004f63e3, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_mult_member
#include "Source/entity/entity_physical.h"
#include "unsorted/tFx_Base.h"

void fn_00500b46( tMatrix *, tPoint3, float );
extern float g_0092f61c;
extern float g_00934690;
extern float g_00934694;
extern float g_00934698;
extern float g_0093469c;

// HYPOTHESIS: an element laid out as fn_005008f4_element, drawn the same way.
class fn_004f6213_element
{
public:
	void fn_004f6213( tObject_00413ac3_arg *renderer, tPoint3 pos );
	char m00[0x18];
};

// HYPOTHESIS: the element draws itself as a quad; its point is at 0 and the floats at 0xc, 0x10, 0x14.
// FUNCTION: STARFLEETOP 0x004f6213
void fn_004f6213_element::fn_004f6213( tObject_00413ac3_arg *renderer, tPoint3 pos )
{
	tMatrix a;
	fn_00500b46( &a, *(tPoint3 *)&m00[0], g_0092f61c * *(float *)&m00[16] + *(float *)&m00[12] );
	tMatrix b;
	b.mIdentity();
	b.mTranslate( pos.x, pos.y, pos.z );
	b.mMult( a );
	renderer->vfunction57( &b );
	float f2 = *(float *)&m00[20] * 0.1f;
	float f = *(float *)&m00[20] * 0.1f;
	renderer->vfunction76( 1.0f, 1.0f, 1.0f );
	renderer->vfunction67( 7 );
	renderer->vfunction73( g_00934690, g_00934694 );
	renderer->vfunction69( -f, 0.0f, 0.0f );
	renderer->vfunction73( g_00934698, g_00934694 );
	renderer->vfunction69( f, 0.0f, 0.0f );
	renderer->vfunction73( g_00934698, g_0093469c );
	renderer->vfunction69( f2, *(float *)&m00[20], 0.0f );
	renderer->vfunction73( g_00934690, g_0093469c );
	renderer->vfunction69( -f2, *(float *)&m00[20], 0.0f );
	renderer->vfunction68();
}
