// Unit:      unsorted/tEntityAsteroid.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: the base is tPhysicalEntity, whose slot 3 the override below calls; only the
// members the matched functions need are declared.
class tEntityAsteroid : public tPhysicalEntity
{
public:
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
};

// FUNCTION: STARFLEETOP 0x00410696
void tEntityAsteroid::vfunction4(tObject_00413ac3_arg *aObject)
{
	tPhysicalEntity::vfunction4(aObject);
}
