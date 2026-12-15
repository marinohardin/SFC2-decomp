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
void __cdecl fn_007364c0(char *aDest, const char *aSource);

// FUNCTION: STARFLEETOP 0x0040c338
void tMyApp::vfunction5(char *aDest)
{
	fn_007364c0(aDest, g_0083b878);
}
