#include <stdlib.h>

#include "Tiger/tvectormath.h"

float fn_004fc632();

extern float g_0092f61c;
extern const float g_007aa63c;
extern const float g_007aa644;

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

// HYPOTHESIS: the object fn_004fc595 sets up; neither its name nor its members' names are known.
struct fn_004fc649_Object
{
	tPoint3 pos;
	tPoint3 vel;
	float lastTime;
	float nextTime;

	void fn_004fc649();
};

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
