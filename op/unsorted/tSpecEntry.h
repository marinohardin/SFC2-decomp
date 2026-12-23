//	tSpecEntry.h: tSpecEntry, one entry of the ship specifications.
// Evidence:  class (RTTI; original file unknown). Constructor 0x0058ff4d (vftable 0x007b33c4),
//            destructor 0x00590044. 0x0058be95 steps an array of them by 0x304 bytes.

#ifndef tSpecEntry_h
#define tSpecEntry_h 1

#include <string>

#include "Common/DataStore/Streamable.h"
#include "unsorted/tShip.h"	// tDamageState, tStoresState

// The layout is the constructor's; HYPOTHESIS: the meaning of the members and the names of the
// getters, which other classes share.
class tSpecEntry : public nDataStore::tStreamable
{
public:
	tSpecEntry();
	virtual ~tSpecEntry();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	int fn_0055f269();	// field_0xc
	const std::string& fn_0055d2b3();
	int fn_00559cb4();	// field_0x30
	long fn_0054deec();
	int fn_0055657f();
	tDamageState* fn_005915fe();
	tStoresState* fn_0054a889();

	int				field_0xc;
	std::string		field_0x10;
	std::string		field_0x20;
	int				field_0x30;
	long			field_0x34;
	int				field_0x38;
	int				field_0x3c[(0x88 - 0x3c) / 4];	// +0x54 is a float
	tDamageState	field_0x88;
	tStoresState	field_0xf8;
};

typedef char tSpecEntry_size_is_0x304[ sizeof( tSpecEntry ) == 0x304 ? 1 : -1 ];

#endif	// tSpecEntry_h
