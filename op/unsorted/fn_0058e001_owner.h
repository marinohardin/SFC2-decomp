#ifndef fn_0058e001_owner_h
#define fn_0058e001_owner_h

#include "Common/Thread/Optex.h"

// The objects the methods build; the classes are declared in unsorted/fn_0058E000.cpp.
namespace nAsyncShipProcedures { class tRepairShips; }
class tMemberCallback_tUpdateStores;
class tMemberCallback_fn_00586842;
class tMemberCallback_tScrapShips;

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_0058e001_owner {
public:
	void fn_0058e001( nAsyncShipProcedures::tRepairShips** out );
	void fn_0058e068( tMemberCallback_tUpdateStores** out );
	void fn_0058e0cf( tMemberCallback_fn_00586842** out );
	void fn_0058e136( tMemberCallback_tScrapShips** out );
	unsigned char fn_0058e001_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
