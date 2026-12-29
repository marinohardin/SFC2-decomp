// Unit:      unsorted/fn_00698E70.cpp
// Functions: 0x00698e70 to 0x00698ee0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a linear feedback shift register: 0x00698e70 and 0x00698e90 step it with a fixed feedback
// mask, 0x00698ee0 with the mask of the width that 0x00698eb0 picks for a range.
extern unsigned int dc_g_shiftRegister;	// 0x00c69cf8
extern unsigned int dc_g_shiftRegisterWidth;	// 0x00c69d04
extern const unsigned int dc_g_shiftRegisterMasks[];	// 0x007b8c98

// FUNCTION: STARFLEETOP 0x00698e70
unsigned int dc_StepShiftRegister8()	// the mask has 8 bits
{
	unsigned int bit = dc_g_shiftRegister & 1;
	dc_g_shiftRegister >>= 1;
	if( bit )
		dc_g_shiftRegister ^= 0xb8;
	return dc_g_shiftRegister;
}

// FUNCTION: STARFLEETOP 0x00698e90
unsigned int dc_StepShiftRegister19()	// the mask has 19 bits
{
	unsigned int bit = dc_g_shiftRegister & 1;
	dc_g_shiftRegister >>= 1;
	if( bit )
		dc_g_shiftRegister ^= 0x72000;
	return dc_g_shiftRegister;
}

// FUNCTION: STARFLEETOP 0x00698eb0
void dc_SetShiftRegisterRange( unsigned int range )
{
	dc_g_shiftRegisterWidth = 0;
	while( ( 1u << dc_g_shiftRegisterWidth ) < range )
		dc_g_shiftRegisterWidth++;
}

// FUNCTION: STARFLEETOP 0x00698ee0
unsigned int dc_StepShiftRegister()
{
	unsigned int bit = dc_g_shiftRegister & 1;
	dc_g_shiftRegister >>= 1;
	if( bit )
		dc_g_shiftRegister ^= dc_g_shiftRegisterMasks[dc_g_shiftRegisterWidth];
	return dc_g_shiftRegister;
}
