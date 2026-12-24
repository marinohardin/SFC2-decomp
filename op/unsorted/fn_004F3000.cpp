// Unit:      unsorted/fn_004F3000.cpp
// Functions: 0x004f316a to 0x004f367d, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the 0x2e4-byte object whose constructor is 0x004f2d23; its class is not known.
class fn_004f2d23_object
{
public:
	fn_004f2d23_object();
	char pad00[0x2e4];
};

// HYPOTHESIS: a factory; returned as an int like the effect factory 0x004f3eda.
// FUNCTION: STARFLEETOP 0x004f367d
int fn_004f367d()
{
	return (int)new fn_004f2d23_object;
}
