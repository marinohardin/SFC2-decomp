#include "unsorted/tFx_Base.h"

// RTTI: base tFx_Base. Member names are offsets; the layout is what this function reads and writes.
class tFx_ESGImpact : public tFx_Base
{
public:
	virtual void vfunction12(const tPoint3 &p, const tPoint3 &p2, float a);

	tPoint3	field_20;
	tPoint3	field_2c;
	float	field_38;
	float	field_3c;
	tPoint3	field_40;
};

// FUNCTION: STARFLEETOP 0x004f1da2
void tFx_ESGImpact::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	if (!field_0d)
		field_2c = p2;
	vfunction5();
	field_20 = p;
	field_40 = field_2c - field_20;
	float length = field_40.mLength();
	field_40.mNormalize();
	tPoint3 offset = field_40 * field_3c;
	field_40 = field_40 * length;
	field_40 = field_40 + field_20 - offset;
	field_38 = a;
}
