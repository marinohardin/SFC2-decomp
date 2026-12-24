//	tShipYard.h: tShipYard, which a tSingleAccessWrapper guards (0x0058f6ba).
// Evidence:  class (RTTI, vftable 0x007b33bc; original file unknown)

#ifndef tShipYard_h
#define tShipYard_h 1

#include "Common/Thread/Optex.h"
#include "unsorted/tMetaSpecLoader.h"

class tShip;

// HYPOTHESIS: the member names; the optex at +0x04 and the values at +0x18 and +0x1c are laid out
// as fn_0058fef2_owner's, whose readers 0x0058fd8f calls on another tShipYard.
class tShipYard
{
public:
	tShipYard();
	tShipYard( int a1, int a2 );
	virtual ~tShipYard();
	void* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: 0x0058fd8f, which 0x0058f6ba calls to assign one to another.
	tShipYard& operator=( const tShipYard& other );
	// HYPOTHESIS: a member of this class, by the object 0x0058e19a calls it on; the types are those
	// that function passes on.
	bool fn_0058fe2b( tShip& ship, tMetaSpecLoader::tCreateShipParams params );

	tOptex	m_04;
	int		m_18;
	int		m_1c;
	float	m_20;
};

typedef char tShipYard_size_is_0x24[ sizeof( tShipYard ) == 0x24 ? 1 : -1 ];

#endif	// tShipYard_h
