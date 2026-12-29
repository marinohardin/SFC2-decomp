#define tApplication_INLINE_DESTRUCTOR	// MATCH-ONLY: ~tMyApp expands ~tApplication
#include "unsorted/tMyApp.h"

// FUNCTION: STARFLEETOP 0x0040c32c
int tMyApp::vfunction7()
{
	return 800;
}

// FUNCTION: STARFLEETOP 0x0040c332
int tMyApp::vfunction8()
{
	return 600;
}

// HYPOTHESIS: a character buffer; only its address is known.
extern char g_0083b878[];
// HYPOTHESIS: a character buffer; only its address is known.
extern char g_0083b87c[];
void __cdecl fn_007364c0(char *aDest, const char *aSource);

// FUNCTION: STARFLEETOP 0x0040c338
void tMyApp::vfunction5(char *aDest)
{
	fn_007364c0(aDest, g_0083b878);
}

// FUNCTION: STARFLEETOP 0x0040c34b
void tMyApp::vfunction6(char *aDest)
{
	fn_007364c0(aDest, g_0083b87c);
}

// FUNCTION: STARFLEETOP 0x0040c35e
// FUNCTION: STARFLEETOP 0x0040c37a
tMyApp::~tMyApp()
{
	if (m_4)
		m_4->vfunction10(1);
	m_4 = 0;
}
