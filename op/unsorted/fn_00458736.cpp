#include "Tiger/tcrandsequence.h"

// HYPOTHESIS: six pairs of a key and a value.
extern int g_00842c40[6][2];

// HYPOTHESIS: a constructor (it returns `this`) of a class the exe gives no name; the types of
// its members are guesses, and the ones not written here are padding.
class fn_004587a5_Object
{
public:
	fn_004587a5_Object();
	~fn_004587a5_Object();
	char m00;
	char m01;
	long m04;
	char m08;
	long m0c;
	char m10[2];
	char m12;
};
// FUNCTION: STARFLEETOP 0x00458740
// FUNCTION: STARFLEETOP 0x00458736
fn_004587a5_Object g_0090bf18;

// FUNCTION: STARFLEETOP 0x00458780
int* fn_00458780(int key)
{
	for (int i = 0; i < 6; i++) {
		if (g_00842c40[i][0] == key)
			return &g_00842c40[i][1];
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x004587a5
fn_004587a5_Object::fn_004587a5_Object()
{
	m01 = 0;
	m04 = 1;
	m08 = 0;
	m0c = 0;
	m12 = 0;
}

// MATCH-ONLY: the manifest reads a global's definition only without parentheses, so the bit size
// that selects the constructor is a typed constant instead of a cast argument.
const int8u kBitSize_0090bea0 = 31;
// FUNCTION: STARFLEETOP 0x004587dd
// FUNCTION: STARFLEETOP 0x004587cc
tCRandomSequence g_0090bea0 = kBitSize_0090bea0;
// FUNCTION: STARFLEETOP 0x0045880c
// FUNCTION: STARFLEETOP 0x004587fd
tCRandomSequence g_0090be68;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00458842 is not defined in a unit yet.
void fn_00458842();

// FUNCTION: STARFLEETOP 0x00458836
void fn_00458836()
{
	atexit(fn_00458842);
}
