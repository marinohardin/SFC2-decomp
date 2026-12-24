#ifndef fn_004f2d23_object_h
#define fn_004f2d23_object_h 1

#include "unsorted/tFx_Base.h"
#include "unsorted/fn_004f324a_Object.h"

// HYPOTHESIS: the 0x2e4-byte object whose constructor is 0x004f2d23, an effect with ten pieces;
// its class is not known. Member names are offsets.
class fn_004f2d23_object : public tFx_Base
{
public:
	fn_004f2d23_object();

	tPoint3 field_20;
	float field_2c;
	long field_30;
	long field_34;
	long field_38;
	fn_004f324a_Object field_3c[10];
};

typedef char fn_004f2d23_object_size_is_0x2e4[sizeof(fn_004f2d23_object) == 0x2e4 ? 1 : -1];

#endif
