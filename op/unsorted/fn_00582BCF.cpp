// Unit:      unsorted/fn_00582BCF.cpp
// Functions: 0x00582bcf to 0x00582dfd, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: the owner is unknown; the optex at +0x08 guards the access below.
class fn_00582bcf_owner
{
public:
	void fn_00582bcf();

	char	pad00[0x8];
	tOptex	m_8;
};

// FUNCTION: STARFLEETOP 0x00582bcf
void fn_00582bcf_owner::fn_00582bcf()
{
	tOptex::tGuard guard( &m_8 );
}
