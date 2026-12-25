// Unit:      unsorted/fn_004F3000.cpp
// Functions: 0x004f316a to 0x004f367d, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004f324a_Object.h"
#include "unsorted/fn_008cc620_object.h"

float frand();
extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern const float g_00795d30;
extern const float g_007aa264;	// HYPOTHESIS: the largest speed of a piece on each axis
extern const float g_007aa268;	// HYPOTHESIS: the largest turning speed
extern long g_00934128;	// HYPOTHESIS: the debris texture handle
extern bool g_00934188;

// HYPOTHESIS: the start time, two random angles at +0x10 and random velocities at +0x2c and +0x38.
// FUNCTION: STARFLEETOP 0x004f316a
fn_004f324a_Object::fn_004f324a_Object()
{
	float *f = (float *)pad_00;
	field_40 = 0;
	f[0] = g_0092f61c;
	f[4] = frand() * g_00795d30;
	f[5] = frand() * g_00795d30;
	f[14] = frand() * g_007aa268 * 2.0f - g_007aa268;
	f[15] = frand() * g_007aa268 * 2.0f - g_007aa268;
	f[11] = frand() * g_007aa264 * 2.0f - g_007aa264;
	f[12] = frand() * g_007aa264 * 2.0f - g_007aa264;
	f[13] = frand() * g_007aa264 * 2.0f - g_007aa264;
	if (!g_00934188)
	{
		g_00934128 = g_008cc620->vfunction2("assets/textures/debris1.bmp", 1, 0, 0);
		g_00934188 = true;
	}
}

// HYPOTHESIS: the piece keeps a position at +0x04 (inside the declared padding); the other two
// arguments are not used.
// FUNCTION: STARFLEETOP 0x004f3232
void fn_004f324a_Object::fn_004f3232(const tPoint3 &pos, long param_2, float param_3)
{
	tPoint3 *mine = (tPoint3 *)(pad_00 + 4);
	mine->x = pos.x;
	mine->y = pos.y;
	mine->z = pos.z;
}

#include "unsorted/fn_004f2d23_object.h"

// HYPOTHESIS: +0x00 is the start time, two points start at +0x04 and +0x10 and move with the
// velocities at +0x2c and +0x38; the results are at +0x18 and +0x24.
// FUNCTION: STARFLEETOP 0x004f324a
void fn_004f324a_Object::fn_004f324a()
{
	float *f = (float *)pad_00;
	f[9] = (g_0092f61c - f[0]) * f[14] + f[4];
	f[10] = (g_0092f61c - f[0]) * f[15] + f[5];
	f[6] = (g_0092f61c - f[0]) * f[11] + f[1];
	f[7] = (g_0092f61c - f[0]) * f[12] + f[2];
	f[8] = (g_0092f61c - f[0]) * f[13] + f[3];
}

// HYPOTHESIS: a factory; returned as an int like the effect factory 0x004f3eda.
// FUNCTION: STARFLEETOP 0x004f367d
int fn_004f367d()
{
	return (int)new fn_004f2d23_object;
}
