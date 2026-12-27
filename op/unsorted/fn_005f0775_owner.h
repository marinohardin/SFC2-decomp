//	fn_005f0775_owner.h: the class of 0x005f0775.
// Evidence:  its own function and its calls (original name and file unknown)

#ifndef fn_005f0775_owner_h
#define fn_005f0775_owner_h 1

#include <vector>

#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"

class tMatchedMission;

// HYPOTHESIS: the owner is unknown; a vector of int behind a single-access wrapper at +0x16c,
// guarded by the optex at +0xb8.
class fn_005f0775_owner
{
public:
	// HYPOTHESIS: the argument's class; it has a tHexPoint at +0x60, as tMatchedMission does.
	void fn_005f06f5( const tMatchedMission& mission );
	tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > > fn_005f0775();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	pad_after_optex[0x16c - 0xb8 - sizeof( tOptex )];
	tSingleAccessWrapper< std::vector< int > >	m_16c;
};

#endif	// fn_005f0775_owner_h
