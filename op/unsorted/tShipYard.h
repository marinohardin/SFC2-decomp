//	tShipYard.h: tShipYard, which a tSingleAccessWrapper guards (0x0058f6ba).
// Evidence:  class (RTTI, vftable 0x007b33bc; original file unknown)

#ifndef tShipYard_h
#define tShipYard_h 1

#include "unsorted/tMetaSpecLoader.h"

class tShip;

// HYPOTHESIS: 0x0058f6ba allocates 0x24 bytes for it and assigns through 0x0058fd8f; its base and its
// members are not declared yet.
class tShipYard
{
public:
	tShipYard();							// 0x0058fcdb
	tShipYard( int a1, int a2 );			// 0x0058fd22
	virtual ~tShipYard();					// 0x0058fded
	tShipYard& operator=( const tShipYard& other );	// 0x0058fd8f
	// HYPOTHESIS: a member of this class, by the object 0x0058e19a calls it on; the types are those
	// that function passes on.
	bool fn_0058fe2b( tShip& ship, tMetaSpecLoader::tCreateShipParams params );

	char	pad04[0x24 - 0x04];
};

typedef char tShipYard_size_is_0x24[ sizeof( tShipYard ) == 0x24 ? 1 : -1 ];

#endif	// tShipYard_h
