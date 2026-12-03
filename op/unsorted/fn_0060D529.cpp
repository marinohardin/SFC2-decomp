// Unit:      unsorted/fn_0060D529.cpp
// Functions: 0x0060d529 to 0x0060dfab, 21 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a 32-bit flag; only the test against zero is seen.
extern int g_00c3ac3c;

// HYPOTHESIS: a free function. The symbol table calls 0x0060d7d9 tSession::~tSession, but the
// jump to it here loads no object.
void fn_0060d7d9();
void fn_0060e135();

// FUNCTION: STARFLEETOP 0x0060d7c6
void fn_0060d7c6()
{
	if (g_00c3ac3c)
		fn_0060e135();
	else
		fn_0060d7d9();
}

// HYPOTHESIS: a 16-bit CRC step with polynomial 0x1021; parameter types from the loads.
// FUNCTION: STARFLEETOP 0x0060de50
unsigned int fn_0060de50(char c, unsigned int crc)
{
	for (int i = 0; i < 8; i++)
	{
		if (crc & 0x8000)
			crc = (crc << 1) ^ 0x1021;
		else
			crc <<= 1;
	}
	return crc ^ c;
}

// HYPOTHESIS: a table of 18 records of 0x28 bytes; only the stride and the bound are seen.
extern char g_00c3a8f0[][0x28];

void fn_0060de93(char* record);

// FUNCTION: STARFLEETOP 0x0060de73
void fn_0060de73(int index)
{
	if (index != -1 && index < 0x12)
		fn_0060de93(g_00c3a8f0[index]);
}
