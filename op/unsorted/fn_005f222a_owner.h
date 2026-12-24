#if !defined( fn_005f222a_owner_h )
#define fn_005f222a_owner_h

#include "Common/Thread/Optex.h"

class tMemberCallback_tGetShipsResponse;
class tMemberCallback_tBidResponse;
class tMemberCallback_tCharacterChanged;

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_005f222a_owner {
public:
	void fn_005f222a( tMemberCallback_tGetShipsResponse** out );
	void fn_005f228e( tMemberCallback_tBidResponse** out );
	void fn_005f22f2( tMemberCallback_tCharacterChanged** out );
	unsigned char fn_005f222a_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
