//	tEconomyRelayS.h
//
//	tEconomyRelayS, the economy server's relay. Its functions are in unsorted/tEconomyRelayS.cpp.
//
//	Name from the exe's RTTI (.?AVtEconomyRelayS@@, derived from tRelay). Its vtable 0x007b3bbc
//	keeps tRelay's slots and replaces slots 3 (0x005a7d33), 4 (0x005a7d79) and the destructor
//	(slot 10, 0x005a7cad). The constructor is 0x005a7c44, the destructor 0x005a7cc9.

#if !defined( tEconomyRelayS_h )
#define tEconomyRelayS_h

#include "Common/BaseTypes.h"
#include "unsorted/tRelay.h"

class tEconomyRelayS : public tRelay
{
public:
	tEconomyRelayS();
	virtual ~tEconomyRelayS();

	// HYPOTHESIS: the signatures of tSecurityRelayS's slots 3 and 4.
	virtual bool	fn_slot3( void );
	virtual void	fn_slot4( void );

	// HYPOTHESIS: fn_005a7fee and fn_005a8000, which follow the relay's own functions, are members
	// of it; their types follow how tTurnBreak uses them.
	int32 fn_005a7fee( int32 param_1 );
	int32 fn_005a8000();
	// 0x005a8004 returns +0xd0 under the optex at +0xb8. HYPOTHESIS: 0x005a71c4 passes the
	// result on in a tScrapShipsRequest.
	int32 fn_005a8004();
	// HYPOTHESIS: 0x005a710e calls 0x005a2b23 on the relay with the announced turn.
	void fn_005a2b23( int32 param_1 );

protected:
	// +0xd0: returned by fn_005a8004.
	int32	field_d0;
	// HYPOTHESIS: not recovered; the size, 0xdc, is the class recovery's estimate.
	int8u	field_d4[0xdc - 0xd4];
};

typedef char tEconomyRelayS_size_is_0xdc[sizeof(tEconomyRelayS) == 0xdc ? 1 : -1];

#endif
