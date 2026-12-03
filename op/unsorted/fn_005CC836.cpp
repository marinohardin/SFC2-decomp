// Unit:      unsorted/fn_005CC836.cpp
// Functions: 0x005cc836 to 0x005cc8a2, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: argument and return types; only the byte result is visible here.
// Neither call site cleans the stack, so both functions are __stdcall.
char __stdcall fn_005476c9(long param_1);

// FUNCTION: STARFLEETOP 0x005cc8a2
bool __stdcall fn_005cc8a2(long param_1)
{
	return fn_005476c9(param_1) ? true : false;
}
