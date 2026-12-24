//	unsorted/fn_005cae00_owner.h
//
//	The constructor is in unsorted/fn_005CAE00.cpp.
//
#if !defined( fn_005cae00_owner_h )
#define fn_005cae00_owner_h

#include "unsorted/tRelay.h"
#include "unsorted/fn_005cf073_owner.h"

// HYPOTHESIS: the part the constructor builds is unknown; only its constructor (0x005c8efd) and the
// 0x174 bytes it takes are evidence.
class fn_005cae00_part
{
public:
	fn_005cae00_part();
	char m_00[0x174];
};

// HYPOTHESIS: the member at +0xd4; only the call of 0x005cf073 on it is evidence.
// MATCH-ONLY: an inline constructor, so the call is made while the members are built.
class fn_005cae00_other : public fn_005cf073_owner
{
public:
	fn_005cae00_other() { fn_005cf073(); }
	char m_00[4];
};

// HYPOTHESIS: a relay (it builds tRelay and sets its own vftable last); the owner's name is not recovered.
class fn_005cae00_owner : public tRelay
{
public:
	fn_005cae00_owner();
	virtual ~fn_005cae00_owner();

	fn_005cae00_part *m_d0;
	fn_005cae00_other m_d4;
};

#endif
