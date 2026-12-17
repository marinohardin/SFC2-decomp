// Unit:      unsorted/fn_005E1CFB.cpp
// Functions: 0x005e1cfb to 0x005e1df2, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005e1cfb_owner
{
public:
	fn_005e1cfb_owner * fn_005e1cfb(int a1);
	int fn_005e1d0d(int);
};

// FUNCTION: STARFLEETOP 0x005e1cfb
fn_005e1cfb_owner * fn_005e1cfb_owner::fn_005e1cfb(int a1)
{
	fn_005e1d0d(a1);
	return this;
}
