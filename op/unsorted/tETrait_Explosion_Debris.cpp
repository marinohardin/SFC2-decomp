// Unit:      unsorted/tETrait_Explosion_Debris.cpp
// Functions: 0x00537129 to 0x00537266, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tFx_Base.h"

extern tEntityMgr g_008e1060;
extern double g_00c7c148;	// the clock

// HYPOTHESIS: laid out as tETrait_Explosion; only the members slot 3 uses are named.
class tETrait_Explosion_Debris : public tETrait
{
public:
	virtual void vfunction4();

	double  field_10;	// the start time
	float   field_18;
	float   field_1c;
	tPoint3 field_20;
	void    *field_2c;	// HYPOTHESIS: an effect (tFx_Base)
};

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
