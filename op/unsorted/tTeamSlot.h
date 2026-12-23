//	tTeamSlot.h: tTeamSlot, one character's place on a mission team (RTTI .?AVtTeamSlot@@).

#if !defined( tTeamSlot_h )
#define tTeamSlot_h

#pragma once

#include <vector>

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

class tServCharacter;

// HYPOTHESIS: a streamable (its first fields sit at +0xc, after tStreamable's); the members are
// placed by the offsets 0x00541499 writes, and their names are not known. The copy constructor
// (0x0053dfdd) is the implicit one. HYPOTHESIS: so is the destructor (0x0053d944, no vtable
// store); it is declared so that its deleting destructor can be claimed.
class tTeamSlot : public nDataStore::tStreamable
{
public:
	tTeamSlot();	// 0x00540c76
	virtual ~tTeamSlot();
	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	void fn_00541499( tServCharacter* character );

	// HYPOTHESIS: two 4-byte values; the copy constructor copies each as one.
	int field_0xc;
	int field_0x10;
	int field_0x14;
	bool field_0x18;
	nDatabase::tID field_0x1c;
	std::vector< nDatabase::tID > field_0x2c;
};

#endif
