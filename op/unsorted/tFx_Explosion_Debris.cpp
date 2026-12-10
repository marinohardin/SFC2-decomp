// Unit:      unsorted/tFx_Explosion_Debris.cpp
// Functions: 0x004f2d97 to 0x004f30f3, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: one piece of debris, 0x44 bytes; the exe gives its class no name.
class fn_004f324a_Object
{
public:
	void fn_004f324a();

	char pad_00[0x44];
};

class tFx_Explosion_Debris
{
public:
	void fn_004f30f3();

	char pad_00[0x34];
	long mCount;		// HYPOTHESIS: number of debris pieces
	long field_38;
	fn_004f324a_Object mDebris[1];	// HYPOTHESIS: the pieces; the array's length is not known
};

// FUNCTION: STARFLEETOP 0x004f30f3
void tFx_Explosion_Debris::fn_004f30f3()
{
	for (long i = 0; i < mCount; i++)
		mDebris[i].fn_004f324a();
}
