//	tEconomyRelayS.h
//
//	tEconomyRelayS, the economy server's relay. Its functions are in unsorted/tEconomyRelayS.cpp.
//
//	Name from the exe's RTTI (.?AVtEconomyRelayS@@, derived from tRelay). Its vtable 0x007b3bbc
//	keeps tRelay's slots and replaces slots 3 (0x005a7d33), 4 (0x005a7d79) and the destructor
//	(slot 10, 0x005a7cad). The constructor is 0x005a7c44, the destructor 0x005a7cc9.

#if !defined( tEconomyRelayS_h )
#define tEconomyRelayS_h

#include <vector>

#include "Common/BaseTypes.h"
#include "unsorted/tRelay.h"
#include "unsorted/tMapRelayS.h"
#include "unsorted/tEconomySettings.h"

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
	// HYPOTHESIS: 0x005a804a and 0x005a816f take the optex at +0xb8 and read the Economy settings,
	// so they are the relay's too.
	float fn_005a804a();
	std::vector< float > fn_005a816f();
	// HYPOTHESIS: 0x005a710e calls 0x005a2b23 on the relay with the announced turn.
	void fn_005a2b23( int32 param_1 );

protected:
	// The members and their order are the constructor's (0x005a7c4e) and the destructor's
	// (0x005a7cc9, last destroyed first); the size, 0x148, is what 0x005a8df5 allocates.
	// +0xd0: returned by fn_005a8004; the constructor sets it to 0.
	int32	field_d0;
	// +0xd4: 0x005a8027 returns it under the optex at +0xb8; the constructor sets it to 1.
	int32	field_d4;
	// +0xd8: a tEconomySettings (RTTI), 0x6c bytes, built with 0x005a8291 and ended with
	// 0x005a8331.
	tEconomySettings	field_d8;
	// +0x144: built with 0x005cf073 and ended with the empty body at 0x005d80e0.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_144;
};

typedef char tEconomyRelayS_size_is_0x148[sizeof(tEconomyRelayS) == 0x148 ? 1 : -1];

#endif
