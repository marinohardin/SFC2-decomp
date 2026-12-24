//	unsorted/fn_005a5d88_owner.h
//
//	The relay built by 0x005a5d88 (unsorted/fn_005A5D88.cpp).

#if !defined( fn_005a5d88_owner_h )
#define fn_005a5d88_owner_h

#include "unsorted/tRelay.h"
#include "unsorted/tNewsCtlrS.h"
#include "unsorted/fn_005cf073_owner.h"

// HYPOTHESIS: the member at +0xd4; only the call of 0x005cf073 on it is evidence.
// MATCH-ONLY: an inline constructor, so the call is made while the members are built.
class fn_005a5d88_other : public fn_005cf073_owner
{
public:
	fn_005a5d88_other() { fn_005cf073(); }
	char m_00[4];
};

// HYPOTHESIS: a relay (it builds tRelay and sets its own vftable last); the owner's name is not recovered.
class fn_005a5d88_owner : public tRelay
{
public:
	fn_005a5d88_owner();
	virtual ~fn_005a5d88_owner();

	tNewsCtlrS *m_d0;
	fn_005a5d88_other m_d4;
};

#endif
