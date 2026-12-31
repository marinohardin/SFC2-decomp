// Unit:      unsorted/tETrait_Explosion_Debris.cpp
// Functions: 0x00537129 to 0x00537266, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Explosion_Debris.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tFx_Base.h"
#include "unsorted/tFx_Explosion_Debris.h"

extern tEntityMgr g_008e1060;
extern double g_00c7c148;	// the clock
void *fn_004f367d();	// HYPOTHESIS: the return type, as fn_004f2cb9

extern const char *g_0085ae44;	// HYPOTHESIS: the class name string pointer

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose destructor is the shared empty body;
// the global and its initializer are not known.
// FUNCTION: STARFLEETOP 0x00537106
void fn_00537106() { atexit(fn_004bd431); }

// HYPOTHESIS: a matrix at 0x00c321b8, built with its constructor's default mode (identity).
// FUNCTION: STARFLEETOP 0x00537117
tMatrix g_00c321b8;

// FUNCTION: STARFLEETOP 0x00537129
tETrait_Explosion_Debris::tETrait_Explosion_Debris()
{
	field_10 = g_00c7c148;
	field_18 = 0.0f;
	field_1c = 0.0f;
	field_20.mSet(0.0f, 0.0f, 0.0f);
	field_2c = fn_004f367d();
}

// FUNCTION: STARFLEETOP 0x00537187
const char *tETrait_Explosion_Debris::vfunction6()
{
	return g_0085ae44;
}

// FUNCTION: STARFLEETOP 0x0053718d
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tETrait_Explosion_Debris* tETrait_Explosion_Debris::scalar_deleting_destructor( unsigned char flags )
{
	this->tETrait_Explosion_Debris::~tETrait_Explosion_Debris();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005371a9
tETrait_Explosion_Debris::~tETrait_Explosion_Debris()
{
	// HYPOTHESIS: the effect is released through its slot 9, as tETrait_Explosion's
	if (field_2c) {
		((tFx_Base *)field_2c)->vfunction10();
	}
}

// FUNCTION: STARFLEETOP 0x005371e3
void tETrait_Explosion_Debris::vfunction4()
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
		((tFx_Base *)field_2c)->vfunction12(p, p, field_18);
	}
}

// FUNCTION: STARFLEETOP 0x00537266
int tETrait_Explosion_Debris::vfunction5( int aMode, tPoint3 *aPoint, float *aValue )
{
	switch (aMode) {
	case 0x1000:
		// HYPOTHESIS: this mode passes two numbers in the two pointers, for the effect
		if (field_2c)
			((tFx_Explosion_Debris *)field_2c)->fn_004f2e07((long)aPoint, (short)(long)aValue, 0);
		break;

	case 1:
		field_1c = *aValue;
		field_20 = *aPoint;
		break;
	}
	return 1;
}
