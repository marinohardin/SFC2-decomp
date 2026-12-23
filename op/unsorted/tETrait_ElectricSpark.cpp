#include "unsorted/tETrait_ElectricSpark.h"
#include "Source/entity/entity_physical.h"

float frand();

extern double g_00c7c150;	// HYPOTHESIS: the game clock

// FUNCTION: STARFLEETOP 0x00536a3f
void tETrait_ElectricSpark::vfunction4()
{
	if (field_18 && g_00c7c150 - field_20 <= field_4c)
	{
		for (int i = 0; i < field_1c; i++)
		{
			float scale = field_14[i];
			tPoint3 offset((frand() - 0.5f) * field_10 * scale, (frand() - 0.5f) * field_10 * scale, (frand() - 0.5f) * field_10 * scale);
			field_18[i] = field_28 + field_40 * (float)i + offset;
		}
	}
	else
	{
		// HYPOTHESIS: slot 7 hands back the owning entity, which unlinks the trait through its slot 19
		tPhysicalEntity *entity = (tPhysicalEntity *)vfunction8();
		if (entity)
		{
			entity->vfunction20((tObject_00410391_link *)this);
			vfunction2();
		}
	}
}
