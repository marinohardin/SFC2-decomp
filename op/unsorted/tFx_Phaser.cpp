// Unit:      unsorted/tFx_Phaser.cpp
// Functions: 0x004ffe06 to 0x00500312, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: argument and return types; one dword is passed through, and both functions
// pop it themselves.
void __stdcall fn_004ffe39( void *arg );

// FUNCTION: STARFLEETOP 0x00500306
void __stdcall fn_00500306( void *arg )
{
	fn_004ffe39( arg );
}
