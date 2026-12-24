#if !defined( fn_005f222a_owner_h )
#define fn_005f222a_owner_h

#include "Common/Thread/Optex.h"

namespace nAsyncClientShipProcedures { class tGetShipsResponse; }
namespace nAsyncClientShipProcedures { class tBidResponse; }
namespace nAsyncClientShipProcedures { class tCharacterChanged; }

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_005f222a_owner {
public:
	void fn_005f222a( nAsyncClientShipProcedures::tGetShipsResponse** out );
	void fn_005f228e( nAsyncClientShipProcedures::tBidResponse** out );
	void fn_005f22f2( nAsyncClientShipProcedures::tCharacterChanged** out );
	unsigned char fn_005f222a_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
