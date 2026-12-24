// Unit:      unsorted/tETrait_Creator_Explosion_Debris.cpp
// Functions: 0x005372d9 to 0x005372f1, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the size (the allocation) and the constructor 0x00537129 are used here.
class tETrait_Explosion_Debris
{
public:
	tETrait_Explosion_Debris();

	char	pad00[0x30];
};

// FUNCTION: STARFLEETOP 0x005372f1
tETrait_Explosion_Debris* fn_005372f1()
{
	return new tETrait_Explosion_Debris();
}
