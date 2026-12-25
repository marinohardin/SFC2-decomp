#include <string.h>
#include <vector>
#include "unsorted/fn_00571a58_owner.h"

// MATCH-ONLY: the original zeroes f1c with an inline memset (two stosd).
#pragma intrinsic(memset)

// HYPOTHESIS: the constructor of a class the exe does not name (RTTI's tAIUnitData is the class in
// tAIUnitData.h); the members and the vectors' element types are guessed from the stores.
class tX {
public:
	int f0;
	int f4;
	int f8;
	std::vector<int> fc;
	int f1c[2];
	int f24;
	std::vector<char> f28;
	tX(int a, int b, int c, int d);
	void fn_00520f16(char v);
};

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
