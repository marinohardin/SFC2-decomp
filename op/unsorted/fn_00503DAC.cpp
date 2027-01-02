#include "unsorted/fn_0040ce21_type.h"

// The class is in unsorted/tFx_PPDPulse.h; empty lines keep the line numbers.
#include "unsorted/tFx_PPDPulse.h"
#include "Tiger/tvectormath.h"





// FUNCTION: STARFLEETOP 0x00503dac
tFx_PPDPulse* fn_00503dac()
{
	static fn_0040ce21_type marker("Let's Paul it!");
	return new tFx_PPDPulse;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00503e08 _$E2

// The class is in unsorted/tProbeCell.h; empty lines keep the line numbers.
#include "unsorted/tProbeCell.h"































extern float g_0092f61c;
extern float g_0092f618;
extern float g_0090bedc;
float fn_004baeb1(float x);

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00503e1e
void fn_00503e1e()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name tFx_Probe uses).
// FUNCTION: STARFLEETOP 0x00503e2f
tMatrix gMatrix_00967488;

// FUNCTION: STARFLEETOP 0x00503e41
tProbeCell::tProbeCell(const float* a, const float* b)
{
	// the base clears m08 first
	m08 = g_0092f61c;
	m1c = 0.5f;
	m0c = 1.0f;
	m20 = 0.2f;
	m10 = 1.0f;
	m14 = 1.0f;
	m18 = 1.0f;
	m3c[0] = a[0];
	m3c[1] = a[1];
	m3c[2] = a[2];
	m48[0] = b[0];
	m48[1] = b[1];
	m48[2] = b[2];
	m24 = fn_004baeb1(64.0f);
	m28 = fn_004baeb1(125.0f);
	m2c = fn_004baeb1(127.0f);
	m30 = fn_004baeb1(64.0f);
}

// FUNCTION: STARFLEETOP 0x00503ef3
float fn_00503ef3()
{
	return 0.25f;
}

// FUNCTION: STARFLEETOP 0x00503efa
float tProbeCell::fn_00503efa()
{
	return 2.0f;
}

// FUNCTION: STARFLEETOP 0x00503f01
float* tProbeCell::fn_00503f01()
{
	return &m3c.x;
}

// FUNCTION: STARFLEETOP 0x00503f05
void tProbeCell::vfunction2()
{
	float t = (g_0092f61c - m08) * 1.3333334f;
	if (t > 1.0f)
	{
		m04 = 0;
	}
	else
	{
		float step = g_0090bedc;
		float rate = g_0092f618;
		m3c = m3c + m48 * step * rate;
		m48 = m48 * 0.95f;
		m0c = m10 = m14 = 1.0f - t;
	}
}

// HYPOTHESIS: a free-list allocator for 0x54-byte effect objects; the next link sits at +0x34.
extern char* g_00967484;

// FUNCTION: STARFLEETOP 0x00503fba
void* tProbeCell::operator new(size_t size)
{
	char* p = g_00967484;
	if (p) {
		g_00967484 = *(char**)(p + 0x34);
		return p;
	}
	return ::operator new(0x54);
}

// FUNCTION: STARFLEETOP 0x00503fd6
void tProbeCell::operator delete(void* p)
{
	if (p) {
		*(char**)((char*)p + 0x34) = g_00967484;
		g_00967484 = (char*)p;
	}
}

// The class and its base are in unsorted/tProbeHead.h; empty lines keep the line numbers.
#include "unsorted/tProbeHead.h"



























// FUNCTION: STARFLEETOP 0x00503fed
tProbeHead::tProbeHead(void* a)
{
	m0c = 1.0f;
	m14 = 0.53f;
	m18 = 0.9f;
	m10 = 1.0f;
	m1c = 0.2f;
	m20 = 0.6f;
	m3c = a;
	m24 = fn_004baeb1(64.0f);
	m28 = fn_004baeb1(125.0f);
	m2c = fn_004baeb1(127.0f);
	m30 = fn_004baeb1(64.0f);
}
