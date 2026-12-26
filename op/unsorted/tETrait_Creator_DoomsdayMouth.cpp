// Unit:      unsorted/tETrait_Creator_DoomsdayMouth.cpp
// Functions: 0x00536920 to 0x00536938, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tETrait_Creator.h"
#include "unsorted/tETrait_DoomsdayMouth.h"

// HYPOTHESIS: only the constructor and the virtual that makes the trait are declared; the other
// slots are not recovered.
class tETrait_Creator_DoomsdayMouth : public tETrait_Creator
{
public:
	tETrait_Creator_DoomsdayMouth();
	virtual tETrait_DoomsdayMouth *fn_00536938();
};

// The original's adds nothing to the base's but the vftable store.
// FUNCTION: STARFLEETOP 0x00536920
tETrait_Creator_DoomsdayMouth::tETrait_Creator_DoomsdayMouth()
{
}

// FUNCTION: STARFLEETOP 0x00536938
tETrait_DoomsdayMouth *tETrait_Creator_DoomsdayMouth::fn_00536938()
{
	return new tETrait_DoomsdayMouth();
}
