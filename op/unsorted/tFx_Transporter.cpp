#include "unsorted/tFx_Transporter.h"

// The lower bound is read at 0x007aac94 (1.0f), beside the transporter's vftable.
extern const float g_007aac94;

// FUNCTION: STARFLEETOP 0x00507a26
void tFx_Transporter::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_988 = p;
	field_994 = p2;
	field_9a4 = a;
	tPoint3 delta = field_994 - field_988;
	field_9a0 = delta.mLength();
	field_10 = delta.mLength() * 0.5f;
	field_14 = (field_988 + field_994) * 0.5f;
	if (g_007aac94 > field_10)
		field_10 = g_007aac94;
}

// FUNCTION: STARFLEETOP 0x00507f5d
// HYPOTHESIS: the point passed by value holds the three color components.
tPoint3 fn_00507f5d(tPoint3 color)
{
	if (color.x > 1.0f)
		color.x = 1.0f;
	if (color.y > 1.0f)
		color.y = 1.0f;
	if (color.z > 1.0f)
		color.z = 1.0f;
	return color;
}
