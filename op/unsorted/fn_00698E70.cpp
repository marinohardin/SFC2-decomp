// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_00698E70.cpp
// Functions: 0x00698e70 to 0x00698ee0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a linear feedback shift register: 0x00698e70 and 0x00698e90 step it with a fixed feedback
// mask, 0x00698ee0 with the mask of the width that 0x00698eb0 picks for a range.
extern unsigned int g_00c69cf8;
extern unsigned int g_00c69d04;
extern const unsigned int g_007b8c98[];

// FUNCTION: STARFLEETOP 0x00698e70
unsigned int fn_00698e70()
{
	unsigned int bit = g_00c69cf8 & 1;
	g_00c69cf8 >>= 1;
	if( bit )
		g_00c69cf8 ^= 0xb8;
	return g_00c69cf8;
}

// FUNCTION: STARFLEETOP 0x00698e90
unsigned int fn_00698e90()
{
	unsigned int bit = g_00c69cf8 & 1;
	g_00c69cf8 >>= 1;
	if( bit )
		g_00c69cf8 ^= 0x72000;
	return g_00c69cf8;
}

// FUNCTION: STARFLEETOP 0x00698eb0
void fn_00698eb0( unsigned int range )
{
	g_00c69d04 = 0;
	while( ( 1u << g_00c69d04 ) < range )
		g_00c69d04++;
}

// FUNCTION: STARFLEETOP 0x00698ee0
unsigned int fn_00698ee0()
{
	unsigned int bit = g_00c69cf8 & 1;
	g_00c69cf8 >>= 1;
	if( bit )
		g_00c69cf8 ^= g_007b8c98[g_00c69d04];
	return g_00c69cf8;
}
