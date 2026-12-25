// The class with vtable 0x007b0208 is tAIUnitData (RTTI), declared in unsorted/tAIUnitData.h.

#include "unsorted/tAIUnitData.h"
// The class is in unsorted/tAIUnitData.h; empty lines keep the line numbers.
#include "unsorted/tAIDesignateTargetsCalc.h"

























// FUNCTION: STARFLEETOP 0x00520b5e
tAIUnitData::tAIUnitData() : tCalculationInitData(2), field_146c(0x32)
{
}

// FUNCTION: STARFLEETOP 0x00520bc9 ??_GtAIUnitData@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00520bea
tAIUnitData::tAIUnitData(const tAIUnitData& source) : tCalculationInitData(source)
{
	field_146c = source.field_146c;
	field_8 = source.field_8;
	for (int i = 0; i < 2; i++) {
		field_c8c[i] = source.field_c8c[i];
		field_e24[i] = source.field_e24[i];
	}
}

// FUNCTION: STARFLEETOP 0x00520e90
tAIDesignateTargetsCalc* tAIUnitData::fn_00520e90(char param_1)
{
	return new tAIDesignateTargetsCalc(*this, param_1);
}
