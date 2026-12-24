//	tShipStrength.h
#if !defined( tShipStrength_h )
#define tShipStrength_h

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/SharedEnums.h"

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

#endif
