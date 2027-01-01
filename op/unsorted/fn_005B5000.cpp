// Unit:      unsorted/fn_005B5000.cpp
// Functions: 0x005b5096 to 0x005b5190, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/tDataFactory.h"

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b5080
void fn_005b5080()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c38839; its name is not known.
// FUNCTION: STARFLEETOP 0x005b50ac
// FUNCTION: STARFLEETOP 0x005b50a0
// FUNCTION: STARFLEETOP 0x005b5096
fn_0074d41f_Object g_00c38839;

// HYPOTHESIS: a global of an unnamed class at 0x00c38838; its name is not known.
// FUNCTION: STARFLEETOP 0x005b50d6
// FUNCTION: STARFLEETOP 0x005b50ca
// FUNCTION: STARFLEETOP 0x005b50c0
fn_0074d8ad_Object g_00c38838;

char fn_0040503b(const std::string& param_1, char* param_2);

// HYPOTHESIS: two tables of names, of two and of four entries; 0x005b56d5 passes the first entry
// of the first as a const char*.
extern const char* g_0086fe9c[2];
extern const char* g_0086fea4[4];

// HYPOTHESIS: the index of the name in the table, 0 when it is not there.
// FUNCTION: STARFLEETOP 0x005b50e0
int tDataFactory::fn_005b50e0(std::string name)
{
	for (int i = 0; i < 2; i++) {
		if (fn_0040503b(name, (char*)g_0086fe9c[i]))
			return i;
	}
	return 0;
}

// HYPOTHESIS: the index of the name in the table, -1 when it is not there.
// FUNCTION: STARFLEETOP 0x005b5136
int tDataFactory::fn_005b5136(std::string name)
{
	for (int i = 0; i < 4; i++) {
		if (fn_0040503b(name, (char*)g_0086fea4[i]))
			return i;
	}
	return -1;
}
