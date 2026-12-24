//	tShipStrength.h: tShipStrength, a 0x28-byte streamable value.
// Evidence:  class name from the SDK's symbols; original file unknown

#ifndef tShipStrength_h
#define tShipStrength_h 1

#include "Common/BaseTypes.h"
#include "Common/DataStore/DataStorePre.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/SharedEnums.h"

const int32 kMinBPV = 0;
const int32 kMaxBPV = 32767;

class tShipStrength : public nDataStore::tStreamable
{
public:
	tShipStrength( void );
	tShipStrength( eClassTypes minClass, eClassTypes maxClass, int32 minBPV, int32 maxBPV );
	tShipStrength( const tShipStrength& other );

	// HYPOTHESIS: name, return type and class of 0x00535877 are not recovered.
	void fn_00535877( tShipStrength strength );

	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );

	eClassTypes fMinClass;
	eClassTypes fMaxClass;
	int32 fMinBPV;
	int32 fMaxBPV;
	float fMinRatio;
	float fMaxRatio;
	bool fRelativeToPrimaryTeam;
};

#endif // tShipStrength_h
