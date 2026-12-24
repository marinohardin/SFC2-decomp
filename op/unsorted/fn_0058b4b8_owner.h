//	fn_0058b4b8_owner.h

#if !defined( fn_0058b4b8_owner_h )
#define fn_0058b4b8_owner_h

#include "unsorted/tCurrentTime.h"
#include "unsorted/tMetaSpecLoader.h"

class tShip;

// HYPOTHESIS: the owner is unknown; it returns a copy of the clock position at +0x20.
class fn_0058b4b8_owner
{
public:
	tCurrentTime fn_0058b4b8();
	void fn_0058b484( tCurrentTime value );
	// HYPOTHESIS: builds a ship of a specification into the first argument (0x004804c5 passes its
	// own ship and uses no return value); the type of the last argument is not known.
	void fn_0058be95( tShip& ship, int32u param_2, const tMetaSpecLoader::tCreateShipParams& params, int param_4 );

	char			pad00[0x20];
	tCurrentTime	m_20;
};

#endif
