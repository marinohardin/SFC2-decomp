// Unit:      unsorted/tFx_Probe.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Base.h"

// RTTI: tFx_Disruptor. Declared here because op/UNITS.tsv puts 0x005040b3, its slot 9, in this
// unit's range. Only the members that function needs are declared.
class tFx_Disruptor : public tFx_Base
{
public:
	virtual bool vfunction9();

	char		pad_20[0x1c];
	bool		field_3c;	// HYPOTHESIS: the type (slot 9 returns it as the base slot's bool)
};

// FUNCTION: STARFLEETOP 0x005040b3
bool tFx_Disruptor::vfunction9()
{
	return field_3c;
}
