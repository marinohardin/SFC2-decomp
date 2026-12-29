//	tETrait_Creator_DoomsdayMouth.h: tETrait_Creator_DoomsdayMouth, which makes a tETrait_DoomsdayMouth.
// Evidence:  class (RTTI: base tETrait_Creator; original file unknown)

#ifndef tETrait_Creator_DoomsdayMouth_h
#define tETrait_Creator_DoomsdayMouth_h 1

#include "unsorted/tETrait_Creator.h"

class tETrait_DoomsdayMouth;

// HYPOTHESIS: only the constructor and the virtual that makes the trait are declared; the other
// slots are not recovered.
class tETrait_Creator_DoomsdayMouth : public tETrait_Creator
{
public:
	tETrait_Creator_DoomsdayMouth();
	virtual tETrait_DoomsdayMouth *fn_00536938();
	virtual const char *fn_00536932();
};

#endif	// tETrait_Creator_DoomsdayMouth_h
