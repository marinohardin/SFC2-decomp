// Unit:      unsorted/fn_0045D230.cpp
// Functions: 0x0045d230 to 0x0045d50a, 12 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern float g_008438ac[];
void fn_004d319b( long arg1, float arg2 );

#include "unsorted/tShip.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a static whose class, name and
// address are not known; a guard test stands in front of it.
// FUNCTION: STARFLEETOP 0x0045d224
void fn_0045d224()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0045d230
tShip& tShip::operator=( const tShip& source )
{
	tDatabaseObject::operator=( source );
	field_0x48 = source.field_0x48;
	field_0x58 = source.field_0x58;
	field_0x5c = source.field_0x5c;
	field_0x60 = source.field_0x60;
	field_0x64 = source.field_0x64;
	field_0x68 = source.field_0x68;
	field_0x6c = source.field_0x6c;
	field_0x7c = source.field_0x7c;
	field_0x80 = source.field_0x80;
	field_0x90.fn_00450e41( source.field_0x90 );
	field_0x100.fn_004457b7( source.field_0x100 );
	field_0x30c = source.field_0x30c;
	field_0x430 = source.field_0x430;
	return *this;
}

#include "unsorted/fn_0045d3ad_Object.h"
// The class is in unsorted/fn_0045d3ad_Object.h; empty lines keep the line numbers.

























// HYPOTHESIS: a constructor, since it returns this; the offsets it sets also fit the members of
// fn_0045d459_Object below, so the two may be one class.
// FUNCTION: STARFLEETOP 0x0045d2eb
fn_0045d3ad_Object::fn_0045d3ad_Object()
{
	m3c = 0;
	m00 = 0.0f;
	m04 = 0.0f;
	m08 = 0.0f;
	m0c = 0.0f;
	m10 = 0.0f;
	m18 = 0.0;
	m20 = 0.0;
	m34 = 1.0f;
	m38 = 1.0f;
	fn_0045d34b(g_008438ac[7]);
	fn_0045d4bb(1.0f);
	fn_0045d476(1.0f);
}

// FUNCTION: STARFLEETOP 0x0045d34b
void fn_0045d3ad_Object::fn_0045d34b(float value)
{
	long old = m30;
	for (m30 = 1; m30 < 11; m30++) {
		if (value >= g_008438ac[m30]) {
			break;
		}
	}
	m00 = g_008438ac[m30];
	m04 = 1.0f / m00 * m34;
	if (m30 != old) {
		fn_004d319b((long)"DesireGameSpeed", (float)m30);
	}
}

// FUNCTION: STARFLEETOP 0x0045d3ad
void fn_0045d3ad_Object::fn_0045d3ad()
{
	if (m3c == 0) {
		m3c = 1;
		m38 = m34;
		m34 = 0.0f;
		fn_0045d34b(g_008438ac[m30]);
	}
}

// FUNCTION: STARFLEETOP 0x0045d3d9
void fn_0045d3ad_Object::fn_0045d3d9()
{
	if (m3c != 0) {
		m3c = 0;
		m34 = m38;
		fn_0045d34b(g_008438ac[m30]);
	}
}

// FUNCTION: STARFLEETOP 0x0045d3fd
void fn_0045d3ad_Object::fn_0045d3fd(float value)
{
	if (value > 0.25f) {
		m34 = value;
	} else {
		m34 = 0.25f;
	}
	fn_0045d34b(g_008438ac[m30]);
}

// FUNCTION: STARFLEETOP 0x0045d432
void fn_0045d3ad_Object::fn_0045d432(long index)
{
	if (index < 0) {
		index = 0;
	} else if (index > 11) {
		index = 11;
	}
	fn_0045d34b(g_008438ac[index]);
}

extern double g_00c7c150;

#include "unsorted/fn_0045d459_Object.h"















// FUNCTION: STARFLEETOP 0x0045d459
void fn_0045d459_Object::fn_0045d459()
{
	double last = m20;
	double now = g_00c7c150;
	m20 = now;
	double delta = (now - last) * m04;
	m08 = delta;
	m18 += delta;
}

// FUNCTION: STARFLEETOP 0x0045d476
void fn_0045d3ad_Object::fn_0045d476(float value)
{
	float old = m10;
	m10 = value;
	if (value <= 0.0f) {
		m10 = 0.1f;
	}
	if (m10 != old) {
		fn_004d319b((long)"DesireTurnRate", m10);
	}
}

// FUNCTION: STARFLEETOP 0x0045d4bb
void fn_0045d3ad_Object::fn_0045d4bb(float value)
{
	float old = m0c;
	m0c = value;
	if (value <= 0.0f) {
		m0c = 0.1f;
	}
	if (m0c != old) {
		fn_004d319b((long)"DesireChargeRate", m0c);
	}
}

// HYPOTHESIS: a member of the same object as 0x0045d459, which uses the same clock global; only
// the neighbouring address and that global tie them together.
// FUNCTION: STARFLEETOP 0x0045d500
void fn_0045d459_Object::fn_0045d500()
{
	m28 = g_00c7c150;
}

// FUNCTION: STARFLEETOP 0x0045d50a
double fn_0045d459_Object::fn_0045d50a()
{
	return g_00c7c150 - m28;
}
