#include <stdlib.h>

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
