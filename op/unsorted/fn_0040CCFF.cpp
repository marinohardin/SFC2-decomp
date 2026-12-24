// Unit:      unsorted/fn_0040CCFF.cpp
// Functions: 0x0040ccff to 0x0040cdb8, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int CPU_Identify(char* vendor, int* a, int* b, int* c, char* name);

void fn_0040ccff();
void fn_0040cd8d();
void fn_0040cda1();

// HYPOTHESIS: a pointer to one of two routines, chosen by a feature bit.
extern void (*g_008ac574)();

// HYPOTHESIS: the parameter types of CPU_Identify and what its outputs hold.
// FUNCTION: STARFLEETOP 0x0040cdb8
void fn_0040cdb8()
{
	int a;
	int b;
	int c;
	char vendor[16];
	char name[128];
	int features = CPU_Identify(vendor, &a, &b, &c, name);

	g_008ac574 = fn_0040cd8d;
	if (!(features & 0x200))
		g_008ac574 = fn_0040cda1;
	fn_0040ccff();
}
