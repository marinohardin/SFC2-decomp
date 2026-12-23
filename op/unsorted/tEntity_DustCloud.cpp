//	tEntity_DustCloud.cpp: tEntity_DustCloud, a dust cloud entity.

#include <math.h>
#include "unsorted/tEntity.h"

float frand();

// HYPOTHESIS: a global the constructor reads as the cloud's half width; its name is not known.
extern float g_008e09b8;

// HYPOTHESIS: the destructor (0x00412304) goes straight to tEntity's (0x0040ffc9), so the base
// is tEntity, or a class between them with an inline destructor; only the members the
// constructor and destructor need are declared.
class tEntity_DustCloud : public tEntity
{
public:
	tEntity_DustCloud();
	virtual ~tEntity_DustCloud();
	tPoint3 fPoints[128];	// HYPOTHESIS: the name; at +0x88
};

// FUNCTION: STARFLEETOP 0x00412222
tEntity_DustCloud::tEntity_DustCloud()
{
	fProperties |= 1;
	static int radius = (int)sqrt(g_008e09b8 * g_008e09b8 + g_008e09b8 * g_008e09b8);
	fRadius = radius;
	float width = g_008e09b8 * 2.0f;
	for (int i = 0; i < 128; i++)
	{
		fPoints[i].x = frand() * width - g_008e09b8;
		fPoints[i].y = frand() * width - g_008e09b8;
		fPoints[i].z = frand() * 40.0f - 20.0f;
	}
}

// FUNCTION: STARFLEETOP 0x004122e8
// FUNCTION: STARFLEETOP 0x00412304
tEntity_DustCloud::~tEntity_DustCloud()
{
}
