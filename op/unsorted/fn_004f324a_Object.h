#ifndef FN_004F324A_OBJECT_H
#define FN_004F324A_OBJECT_H

#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"

// HYPOTHESIS: one piece of debris, 0x44 bytes; the exe gives its class no name.
class fn_004f324a_Object
{
public:
	fn_004f324a_Object();	// HYPOTHESIS: 0x004f316a, which 0x004f2d23 runs on each of its ten pieces
	void fn_004f3232(const tPoint3 &pos, long param_2, float param_3);
	void fn_004f324a();
	void fn_004f32a0(tView3D *view);

	char pad_00[0x40];
	short field_40;		// HYPOTHESIS: a 16-bit value every piece is given
	char pad_42[0x2];
};

#endif
