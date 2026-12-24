// Unit:      unsorted/fn_004F3000.cpp
// Functions: 0x004f316a to 0x004f367d, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004f324a_Object.h"

// HYPOTHESIS: the piece keeps a position at +0x04 (inside the declared padding); the other two
// arguments are not used.
// FUNCTION: STARFLEETOP 0x004f3232
void fn_004f324a_Object::fn_004f3232(const tPoint3 &pos, long param_2, float param_3)
{
	tPoint3 *mine = (tPoint3 *)(pad_00 + 4);
	mine->x = pos.x;
	mine->y = pos.y;
	mine->z = pos.z;
}

// HYPOTHESIS: the 0x2e4-byte object whose constructor is 0x004f2d23; its class is not known.
class fn_004f2d23_object
{
public:
	fn_004f2d23_object();
	char pad00[0x2e4];
};

// HYPOTHESIS: a factory; returned as an int like the effect factory 0x004f3eda.
// FUNCTION: STARFLEETOP 0x004f367d
int fn_004f367d()
{
	return (int)new fn_004f2d23_object;
}
