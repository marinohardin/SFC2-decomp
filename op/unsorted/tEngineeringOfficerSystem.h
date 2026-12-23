//	tEngineeringOfficerSystem.h: tEngineeringOfficerSystem, the ship's engineering officer.
// Evidence:  RTTI (constructor 0x0043b3b9, destructor 0x0043b4c1; original file unknown)

#ifndef tEngineeringOfficerSystem_h
#define tEngineeringOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"

// HYPOTHESIS: a partial declaration: only the members tEngineeringPanel's slot 3 (0x0048b92a)
// reads are named, the class's own virtuals are not declared and its full size is not known.
class tEngineeringOfficerSystem : public tOfficerSystem
{
public:
	// HYPOTHESIS: a count; the panel enables its control 0x10039 only while it is above 0.
	int field_b0;
	char pad_b4[0x100 - 0xb4];
	// HYPOTHESIS: the systems in the repair queue, null where a place is empty.
	tIndividualShipSystem *field_100[6];
};

#endif	// tEngineeringOfficerSystem_h
