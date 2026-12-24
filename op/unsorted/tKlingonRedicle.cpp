// Unit:      unsorted/tKlingonRedicle.cpp
// Functions: 0x0049b5c9 to 0x0049b72b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTargetRedicle.h"

// HYPOTHESIS: a free function at 0x0069b0e0 returning a float on the FPU stack (a random value).
float frand();

extern float gObject_0092f61c;
extern float g_0085366c;
extern float g_007a0b38;
extern float g_007a0b3c;
extern float g_007a0b40;

// HYPOTHESIS: the pulse of fn_0049674e_object (unsorted/fn_00496000.cpp) with its level at
// +0x14; the class is not identified and the members between are not recovered.
class fn_0049b67d_object
{
public:
	fn_0049b67d_object();
	void fn_0049b67d();

	unsigned char m00;
	float m04;
	float m08;
	// HYPOTHESIS: two values the reticle's constructor sets (0x0049b5c9).
	float m0c;
	float m10;
	float m14;
};

// The class name and its base come from RTTI (vtable 0x007a0b84).
class tKlingonRedicle : public tTargetRedicle
{
public:
	tKlingonRedicle();
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );

	fn_0049b67d_object field_18[3];
};

// FUNCTION: STARFLEETOP 0x0049b5c9
tKlingonRedicle::tKlingonRedicle()
{
	field_18[0].m0c = 0.0f;
	field_18[0].m10 = 0.18f;
	field_18[1].m0c = 0.3f;
	field_18[1].m10 = 0.45f;
	field_18[2].m0c = 0.58f;
	field_18[2].m10 = 0.9f;
}

// HYPOTHESIS: the constructor, at 0x0049b626: fn_0049674e's, with the second draw at +0x14.
// FUNCTION: STARFLEETOP 0x0049b626
fn_0049b67d_object::fn_0049b67d_object()
{
	m00 = 0;
	m04 = 0.0f;
	float range = g_007a0b38 - g_007a0b3c;
	m14 = frand();
	float r = frand() * range;
	m08 = r + r - range;
	if( m08 > 0.0f )
		m08 += g_007a0b3c;
	else
		m08 -= g_007a0b3c;
}

// FUNCTION: STARFLEETOP 0x0049b67d
void fn_0049b67d_object::fn_0049b67d()
{
	if( gObject_0092f61c - m04 > g_007a0b40 )
	{
		m04 = gObject_0092f61c - frand() * g_007a0b40;
		m00 = !m00;
	}
	if( !m00 )
	{
		float range = g_007a0b38 - g_007a0b3c;
		m14 += ( gObject_0092f61c - g_0085366c ) * m08;
		if( m14 < 0.0f )
		{
			m14 = 0.0f;
			m08 = frand() * range;
			m08 += g_007a0b3c;
		}
		else if( m14 > 1.0f )
		{
			m14 = 1.0f;
			m08 = -( frand() * range );
			m08 -= g_007a0b3c;
		}
	}
}
