#define tvectormath_spark_members
#include "unsorted/tETrait_ElectricSpark.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"

class fn_0040ca18_viewer;

extern tEntityMgr g_008e1060;

float frand();
// HYPOTHESIS: a free function that draws a strip of points with two widths and two colours.
void fn_005090c7(fn_0040ca18_viewer *param_1, tMatrix *param_2, tPoint3 *param_3, int param_4, float param_5, float param_6, float param_7, float param_8, tPoint3 *param_9, tPoint3 *param_10);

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

// FUNCTION: STARFLEETOP 0x00536b45
void tETrait_ElectricSpark::vfunction3(void *a)
{
	// HYPOTHESIS: the argument is the device the entities draw with
	tObject_00413ac3_arg *device = (tObject_00413ac3_arg *)a;
	tMatrix *matrix;

	if (!field_18)
		return;

	if (field_50)
	{
		matrix = field_50(field_54);
	}
	else
	{
		tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24((tEntity *)vfunction8());
		if (!entity)
			return;
		matrix = entity->vfunction28(false);
	}
	if (!matrix)
		return;

	tMatrix world(tMatrix::kUninitialized);
	device->vfunction55()->mMult(world, *matrix);

	static tPoint3 origin(0.0f, 0.0f, 0.0f);
	tPoint3 position;
	world.mInverseTransform(position, origin);
	bool distant = position * position > 2500.0f;

	device->vfunction49(0);
	if (distant)
	{
		bool old46 = device->vfunction46(true);
		int old20 = device->vfunction20(3);
		device->vfunction57(matrix);
		device->vfunction76(0.595f, 0.595f, 0.85f);
		device->vfunction77(0);
		if (device->vfunction67(2))
		{
			for (int i = 0; i < field_1c; i++)
				device->vfunction70(&field_18[i]);
			device->vfunction68();
		}
		device->vfunction20(old20);
		device->vfunction46(old46);
	}
	else
	{
		float width = field_10 * 0.25f;
		tPoint3 color(0.7f, 0.7f, 1.0f);
		fn_005090c7((fn_0040ca18_viewer *)device, matrix, field_18, field_1c, width, width, 0.85f, 0.85f, &color, &color);
	}
	device->vfunction49(1);
}
