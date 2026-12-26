#include <string.h>
#include <vector>
#include "unsorted/fn_00571a58_owner.h"

// MATCH-ONLY: the original zeroes f1c with an inline memset (two stosd).
#pragma intrinsic(memset)

// The class is in unsorted/tX.h; empty lines keep the line numbers.
#include "unsorted/tX.h"













// FUNCTION: STARFLEETOP 0x00520ecf
tX::tX(int a, int b, int c, int d)
	: f0(c), f4(a), f8(b), f24(d)
{
	memset(f1c, 0, sizeof(f1c));
}

// FUNCTION: STARFLEETOP 0x00520f16
void tX::fn_00520f16(char v)
{
	((fn_00571a58_owner*)&f28)->fn_00571a69((int)&v);
}
