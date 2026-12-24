//	unsorted/fn_0058d7fa_owner.h
//
//	The ship server's relay. Its constructor is in unsorted/fn_0058D7FA.cpp, 0x0058e19a in
//	Meta/Servers/Ship/ShipRelayS.cpp.

#if !defined( fn_0058d7fa_owner_h )
#define fn_0058d7fa_owner_h

#include "unsorted/tRelay.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0058b434_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tMapRelayS.h"
#include "unsorted/tMetaSpecLoader.h"
#include "unsorted/tShipSettings.h"

class tShip;

// The names are those of the check in 0x0058e19a; the values are the ones it compares with.
enum
{
	kFirstRace = 0,
	kNumberOfRaces = 25
};

// HYPOTHESIS: this is tShipRelayS: the constructor stores its vftable (0x007b3344). That class is
// declared in unsorted/tShipRelayS.cpp without its base tRelay, so this one keeps the name its
// claimed caller 0x0058fc85 uses; 0x18c bytes by the allocation there. The members' names are not
// recovered.
class fn_0058d7fa_owner : public tRelay
{
public:
	fn_0058d7fa_owner();
	virtual ~fn_0058d7fa_owner();

	bool fn_0058e19a( long race, tShip& ship, tMetaSpecLoader::tCreateShipParams params );
	// HYPOTHESIS: no argument and no result; only the constructor's call confirms it.
	void fn_0058ead3();

	fn_0058b434_owner *	m_d0;
	// HYPOTHESIS: the ship yards by race, a map from an int to a tSingleAccessWrapper< tShipYard >.
	// MATCH-ONLY: declared as the tree whose initialisation is claimed for 0x0042b346.
	fn_0042b004_map		m_d4;
	tCurrentTime		m_e8;
	int					m_118;
	// HYPOTHESIS: four vectors; 0x0058edf6 and 0x0058ee60 read pointers from the last two.
	fn_005717f7_vector	m_11c;
	fn_005717f7_vector	m_12c;
	fn_005717f7_vector	m_13c;
	fn_005717f7_vector	m_14c;
	// HYPOTHESIS: the same member as tMapRelayS's: 0x005cf073 is called on it.
	fn_005c19a3_Object	m_15c;
	tShipSettings		m_160;
};

typedef char fn_0058d7fa_owner_size_is_0x18c[ sizeof( fn_0058d7fa_owner ) == 0x18c ? 1 : -1 ];

#endif
