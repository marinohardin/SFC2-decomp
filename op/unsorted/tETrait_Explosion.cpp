#include "unsorted/tETrait_Explosion.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tFx_Base.h"

extern tEntityMgr g_008e1060;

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

// HYPOTHESIS: a global matrix at 0x00c32168. It has a destructor that does nothing (the one
// registered at exit is folded to 0x004bd431), so its class is a stand-in derived from tMatrix.
class g_00c32168_Matrix : public tMatrix
{
public:
	~g_00c32168_Matrix() {}
};

// FUNCTION: STARFLEETOP 0x00536ef2
// FUNCTION: STARFLEETOP 0x00536f03
g_00c32168_Matrix g_00c32168;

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

// FUNCTION: STARFLEETOP 0x00536fcf
void tETrait_Explosion::vfunction4()
{
	// HYPOTHESIS: slot 7 hands back the owning entity, passed on as it is
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24((tEntity *)vfunction8());
	field_18 = (g_00c7c148 - field_10) * 1e-06;
	if (field_18 >= 1.0f) {
		// HYPOTHESIS: the entity unlinks the trait through its slot 19
		if (entity)
			entity->vfunction20((tObject_00410391_link *)this);
		delete this;
	} else if (field_2c && entity) {
		tPoint3 p = entity->vfunction29(field_20, false);
		// HYPOTHESIS: the object at +0x2c is an effect (tFx_Base)
		((tFx_Base *)field_2c)->vfunction12(p, p, field_18);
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
