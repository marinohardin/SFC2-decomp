//	unsorted/tDistanceToEmpireBase.h
//
//	tDistanceToEmpireBase. Its functions are in unsorted/tDistanceToEmpireBase.cpp.

#if !defined( tDistanceToEmpireBase_h )
#define tDistanceToEmpireBase_h

#include "Common/DataStore/Streamable.h"
#include "Common/Thread/Optex.h"

class tDistanceToEmpireBase : public nDataStore::tStreamable
{
public:
	tDistanceToEmpireBase();
	// HYPOTHESIS: the two arguments initialise m0c and m10; their types are those of the members.
	tDistanceToEmpireBase( long first, long second );
	tDistanceToEmpireBase( const tDistanceToEmpireBase& other );
	virtual ~tDistanceToEmpireBase();
	virtual void StreamIn( nDataStore::tInput& input );
	// Slot 2 (0x005b651a).
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	long dc_GetEmpire();
	void fn_005b64bb( float value );
	long fn_005b64dc();
	void fn_005b64f9( long value );
	// HYPOTHESIS: copies the other object's values into this one and returns it.
	tDistanceToEmpireBase& dc_CopyValues( const tDistanceToEmpireBase& other );

protected:
	// HYPOTHESIS: a 32-bit value read under the optex; its type and name are not recovered.
	long m0c;
	// HYPOTHESIS: a 32-bit value read and written under the optex; its type and name are not recovered.
	long m10;
	// HYPOTHESIS: a float (the constructor stores 1.0 through the FPU), written under the optex;
	// its name is not recovered.
	float m14;
	tOptex m18;
};

#endif
