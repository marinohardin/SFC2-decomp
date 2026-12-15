// Unit:      unsorted/tFx_Probe.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Base.h"

// RTTI: tFx_Disruptor. 0x005040b3, its slot 9, lies in this unit's range (op/UNITS.tsv).
#include "unsorted/tFx_Disruptor.h"
#include "unsorted/tFx_Probe.h"








// FUNCTION: STARFLEETOP 0x0050408d
tFx_Probe::tFx_Probe()
	: field_40(this)
{
	field_80 = 0;
	field_3c = 1;
}

// FUNCTION: STARFLEETOP 0x005040b3
bool tFx_Disruptor::vfunction9()
{
	return field_3c;
}

void fn_00503fd6(char* p) throw();	// MATCH-ONLY: without throw() the destructor gets an EH frame the original lacks

// FUNCTION: STARFLEETOP 0x005040f4
// FUNCTION: STARFLEETOP 0x00504110
tFx_Probe::~tFx_Probe()
{
	char* cell = (char*)field_80;
	while (cell) {
		char* next = *(char**)(cell + 0x34);
		fn_00503fd6(cell);
		cell = next;
	}
}
