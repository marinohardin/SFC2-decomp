#include "unsorted/tETrait_Explosion.h"

extern const char *g_0085adf0;	// HYPOTHESIS: the class name string pointer
extern double g_00c7c148;	// the clock

// HYPOTHESIS: the type of the object at +0x2c; only its slot 9 is used here
class tSlot9
{
public:
	virtual void v0() = 0;
	virtual void v1() = 0;
	virtual void v2() = 0;
	virtual void v3() = 0;
	virtual void v4() = 0;
	virtual void v5() = 0;
	virtual void v6() = 0;
	virtual void v7() = 0;
	virtual void v8() = 0;
	virtual void v9() = 0;
};

// FUNCTION: STARFLEETOP 0x00536f15
tETrait_Explosion::tETrait_Explosion()
{
	field_10 = g_00c7c148;
	field_18 = 0.0f;
	field_1c = 0.0f;
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = fn_004f2cb9();
}

// FUNCTION: STARFLEETOP 0x00536f73
const char *tETrait_Explosion::vfunction6()
{
	return g_0085adf0;
}

// FUNCTION: STARFLEETOP 0x00536f79
// FUNCTION: STARFLEETOP 0x00536f95
tETrait_Explosion::~tETrait_Explosion()
{
	// HYPOTHESIS: the object at +0x2c is released through its slot 9
	if (field_2c) {
		((tSlot9 *)field_2c)->v9();
	}
}

// FUNCTION: STARFLEETOP 0x00537052
int tETrait_Explosion::vfunction5(int aMode, tPoint3 *aPoint, float *aValue)
{
	switch (aMode) {
	case 1:
		field_1c = *aValue;
		field_20 = *aPoint;
		break;
	}
	return 1;
}
