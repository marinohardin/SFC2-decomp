// Unit:      unsorted/fn_004FCBC6.cpp
// Functions: 0x004fcbc6 to 0x004fcbc6, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: fn_004fc73c_class has no header yet; this reduced declaration only gives the factory below
// the size 0x98 and the constructor at 0x004fc73c.
class fn_004fc73c_class
{
public:
	fn_004fc73c_class();

	char	pad00[0x98];
};

// FUNCTION: STARFLEETOP 0x004fcbc6
fn_004fc73c_class* fn_004fcbc6()
{
	return new fn_004fc73c_class;
}
