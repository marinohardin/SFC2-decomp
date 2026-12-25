#include "unsorted/tEntity_Weapons.h"
#include "unsorted/tEntity_Seeker.h"
// tEntity_DirectFire and tEntity_PPDFire are in unsorted/tEntity_Weapons.h,
// tEntity_DriftingSeeker in unsorted/tEntity_Seeker.h; empty lines keep the line numbers.






// tEntity_HellboreSeeker declares no destructor; fn_00421814 emits its vftable.
// FUNCTION: STARFLEETOP 0x0042058c ??_GtEntity_HellboreSeeker@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004205a8 ??1tEntity_HellboreSeeker@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00421740
tEntity_DirectFire* fn_00421740()
{
	return new tEntity_DirectFire;
}

// See the top of the file for tEntity_PPDFire.









// FUNCTION: STARFLEETOP 0x00421775
tEntity_PPDFire* fn_00421775()
{
	return new tEntity_PPDFire;
}

#include "unsorted/tEntity_Weapons.h"


// FUNCTION: STARFLEETOP 0x004217aa
tEntity_ESG* fn_004217aa()
{
	return new tEntity_ESG;
}

// FUNCTION: STARFLEETOP 0x004217df
tEntity_Seeker* fn_004217df()
{
	return new tEntity_Seeker;
}

// FUNCTION: STARFLEETOP 0x00421814
tEntity_HellboreSeeker* fn_00421814()
{
	return new tEntity_HellboreSeeker;
}

// See the top of the file for tEntity_DriftingSeeker.









// FUNCTION: STARFLEETOP 0x00421855
tEntity_DriftingSeeker* fn_00421855()
{
	return new tEntity_DriftingSeeker;
}
