// Unit:      unsorted/tETrait_Creator_DoomsdayMouth.cpp
// Functions: 0x00536920 to 0x00536938, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_DoomsdayMouth.h"

// HYPOTHESIS: only the virtual that makes the trait is declared; the base and the other slots are
// not recovered.
class tETrait_Creator_DoomsdayMouth
{
public:
	virtual tETrait_DoomsdayMouth *fn_00536938();
};

// FUNCTION: STARFLEETOP 0x00536938
tETrait_DoomsdayMouth *tETrait_Creator_DoomsdayMouth::fn_00536938()
{
	return new tETrait_DoomsdayMouth();
}
