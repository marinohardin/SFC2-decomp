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

extern const char *g_0085ad90;	// HYPOTHESIS: the class name string pointer

// HYPOTHESIS: a global matrix at 0x00c32118. It has a destructor that does nothing (the one
// registered at exit is folded to 0x004bd431), so its class is a stand-in derived from tMatrix.
class g_00c32118_Matrix : public tMatrix
{
public:
	~g_00c32118_Matrix() {}
};

// FUNCTION: STARFLEETOP 0x0053699b
// FUNCTION: STARFLEETOP 0x005369ac
g_00c32118_Matrix g_00c32118;

// FUNCTION: STARFLEETOP 0x005369be
tETrait_ElectricSpark::tETrait_ElectricSpark() throw()
{
	field_10 = 1.0f;
	field_14 = 0;
	field_18 = 0;
	field_1c = 0;
	field_20 = 0.0;
	field_4c = 1.0f;
	field_50 = 0;
	field_54 = 0;
}

// FUNCTION: STARFLEETOP 0x005369f0
const char *tETrait_ElectricSpark::vfunction6()
{
	return g_0085ad90;
}

// FUNCTION: STARFLEETOP 0x005369f6
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tETrait_ElectricSpark* tETrait_ElectricSpark::scalar_deleting_destructor( unsigned char flags )
{
	this->tETrait_ElectricSpark::~tETrait_ElectricSpark();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00536a12
tETrait_ElectricSpark::~tETrait_ElectricSpark()
{
	if (field_14)
		delete field_14;
	if (field_18)
		delete field_18;
}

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

// The exit destructor of `origin`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00536d3c _$E8

// HYPOTHESIS: a float constant (points per unit of length) at a fixed exe address.
extern float g_00795bf4;

// FUNCTION: STARFLEETOP 0x00536d3d
int tETrait_ElectricSpark::vfunction5(int aMode, tPoint3 *aPoint, float *aValue)
{
	switch (aMode)
	{
	case 1:
	{
		field_20= g_00c7c150;
		field_28 = aPoint[0];
		field_34 = aPoint[1];
		field_40 = field_34 - field_28;
		field_4c = *aValue;
		field_1c = field_40.mLength() * g_00795bf4;
		if (field_1c < 2)
		{
			field_1c = 0;
			return 0;
		}
		field_18 = new tPoint3[field_1c];
		if (!field_18)
		{
			field_1c = 0;
			return 0;
		}
		field_40 /= field_1c - 1;
		field_10 = field_40.mLength();
		field_14 = new float[field_1c];
		if (!field_14)
		{
			delete field_18;
			field_1c = 0;
			return 0;
		}
		// Half a sine wave: the two ends of the spark stay in place.
		for (int i = 0; i < field_1c; i++)
			field_14[i] = Sine(i * kAngle180 / (field_1c - 1));
		break;
	}

	case 0x1000:
		// HYPOTHESIS: this mode passes the matrix callback and its argument in the two pointers
		field_50 = (fn_00536b45_Callback)aPoint;
		field_54 = aValue;
		break;
	}
	return 1;
}
