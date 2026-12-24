//	tEmpireEconomicStatus.h
//
//	Name from the exe's RTTI; vftable 0x007b4220, constructors 0x005b65f8, 0x005b6689 and
//	0x005b66f7, destructor 0x005b67cf.
//
#if !defined( tEmpireEconomicStatus_h )
#define tEmpireEconomicStatus_h

#pragma once

#include "Common/DataStore/Streamable.h"
#include "Common/Thread/Optex.h"

// HYPOTHESIS: derived from tStreamable. 0x2c: tEconomicStatusResponse's StreamOut 0x0054b4ea
// writes this status at +0x10 and the response's next member at +0x3c.
class tEmpireEconomicStatus : public nDataStore::tStreamable
{
public:
	// 0x005b65f8 and 0x005b66f7.
	tEmpireEconomicStatus();
	tEmpireEconomicStatus( const tEmpireEconomicStatus& copy );
	// HYPOTHESIS: the three arguments initialise the three values, with their types.
	tEmpireEconomicStatus( long first, long second, float third );
	virtual ~tEmpireEconomicStatus();
	// HYPOTHESIS: 0x005b676a is its assignment operator.
	tEmpireEconomicStatus& fn_005b676a( const tEmpireEconomicStatus& other );
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
	// HYPOTHESIS: 0x005a768d calls this on the status and consumes an x87 result.
	float fn_005b681f();
	// HYPOTHESIS: reads three floats under the lock at +0x18; a stream-in by its body.
	void fn_005b68a4( nDataStore::tInput& input );
	// HYPOTHESIS: 0x005b676a; returns this, as an assignment does.
	tEmpireEconomicStatus& fn_005b676a( const tEmpireEconomicStatus& other );
	// MATCH-ONLY: the union keeps the byte view that the older bodies use.
	union
	{
		int8u field_0c[0x0c];
		// HYPOTHESIS: two longs and a float, as the writes of StreamOut and the readers of
		// the assignment show; their names are not recovered.
		struct
		{
			long m0c;
			long m10;
			float m14;
		};
	};
	// The lock the readers and the streaming take.
	tOptex field_18;
};

typedef char tEmpireEconomicStatus_size_is_0x2c[ sizeof( tEmpireEconomicStatus ) == 0x2c ? 1 : -1 ];

#endif
