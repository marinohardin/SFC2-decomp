// Unit:      unsorted/tAICalculation.cpp
// Functions: 0x0051d997 to 0x0051da42, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the class of 0x0051d9ef is not known (no symbol, no vtable slot, no recorded
// caller); only the byte at +0x0d that it sets is declared, taken to be a flag.
struct fn_0051d9ef_Object
{
	char m00[ 0x0d ];
	bool m0d;
	void fn_0051d9ef();
};

// FUNCTION: STARFLEETOP 0x0051d9ef
void fn_0051d9ef_Object::fn_0051d9ef()
{
	m0d = true;
}
