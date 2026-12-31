#include <math.h>
#include <stdlib.h>

#include "unsorted/tFx_IonStorm.h"
#include "unsorted/fn_008cc620_object.h"

float fn_004fc632();
void fn_004bd431();	// the empty exit destructor

extern const float g_007aa638;
extern const float g_0079686c;
extern const float g_007aa640;

extern float g_0092f61c;
extern const float g_007aa63c;
extern const float g_007aa644;

// HYPOTHESIS: the atexit registration of a global whose initializer (not listed) jumps here.
// FUNCTION: STARFLEETOP 0x004fc546
void fn_004fc546()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix; its name is not known.
// FUNCTION: STARFLEETOP 0x004fc557
tMatrix g_009461e0;

// HYPOTHESIS: the name of this global is not known.
// FUNCTION: STARFLEETOP 0x004fc56e
float g_009461dc = g_0079686c * g_007aa638;

// HYPOTHESIS: the type; tFx_IonStorm scales a point's time left with it.
// FUNCTION: STARFLEETOP 0x004fc586
float g_009461d8 = 1.0f / g_007aa640;

// HYPOTHESIS: a member function of an unidentified class that returns its object; written as __fastcall on its eight floats.
// FUNCTION: STARFLEETOP 0x004fc595
float *__fastcall fn_004fc595(float *p)
{
	p[0] = fn_004fc632() * 100.0f - 50.0f;
	p[1] = fn_004fc632() * 100.0f - 50.0f;
	p[2] = fn_004fc632() * 100.0f - 50.0f;
	p[3] = fn_004fc632() * g_007aa63c * 2.0f - 15.0f;
	p[4] = fn_004fc632() * g_007aa63c * 2.0f - 15.0f;
	p[5] = fn_004fc632() * g_007aa63c * 2.0f - 15.0f;
	p[6] = g_0092f61c;
	p[7] = fn_004fc632() * g_007aa644 + p[6];
	return p;
}

// FUNCTION: STARFLEETOP 0x004fc632
float fn_004fc632()
{
	return rand() * (1.0f / RAND_MAX);
}

// FUNCTION: STARFLEETOP 0x004fc649
void fn_004fc649_Object::fn_004fc649()
{
	pos += vel * (g_0092f61c - lastTime);

	if (pos.x < -50.0f) {
		vel.x *= -1.0f;
		pos.x = -50.0f;
	} else if (pos.x > 50.0f) {
		vel.x *= -1.0f;
		pos.x = 50.0f;
	}
	if (pos.y < -50.0f) {
		vel.y *= -1.0f;
		pos.y = -50.0f;
	} else if (pos.y > 50.0f) {
		vel.y *= -1.0f;
		pos.y = 50.0f;
	}
	if (pos.z < -50.0f) {
		vel.z *= -1.0f;
		pos.z = -50.0f;
	} else if (pos.z > 50.0f) {
		vel.z *= -1.0f;
		pos.z = 50.0f;
	}

	lastTime = g_0092f61c;
	if (lastTime > nextTime)
		nextTime = fn_004fc632() * 10.0f + lastTime;
}

extern long g_00857d80;	// the texture's handle, negative until it is loaded
extern int g_00946224;	// the number of storms made so far

// FUNCTION: STARFLEETOP 0x004fc73c
tFx_IonStorm::tFx_IonStorm()
{
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = 0.0f;
	static int radius = (int)sqrt(50.0 * 50.0 + 50.0 * 50.0);
	m_94 = radius;
	field_30 = g_00946224++;
	if (g_00857d80 < 0)
		g_00857d80 = g_008cc620->vfunction2("assets/textures/ion_storm.bmp", 1, 0, 0);
}
