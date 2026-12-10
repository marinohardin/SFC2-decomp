// MATCH-ONLY: keeps tInput::Get out of line, as the original calls it (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET

#include "Common/BaseTypes.h"
#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

// HYPOTHESIS: the SDK's ShipClasses.h enum; no shared header declares it yet.
enum eClassTypes
{
	kNoClassType = -1,
	kClassShuttle = 0,
	kClassPseudoFighter,
	kClassFreighter,
	kClassFrigate,
	kClassDestroyer,
	kClassWarDestroyer,
	kClassLightCruiser,
	kClassHeavyCruiser,
	kClassNewHeavyCruiser,
	kClassHeavyBattlecruiser,
	kClassCarrier,
	kClassDreadnought,
	kClassBattleship,
	kClassFirstShip = kClassShuttle,
	kClassLastShip = kClassBattleship,
	kClassListeningPost,
	kClassBaseStation,
	kClassBattleStation,
	kClassStarBase,
	kClassFirstBase = kClassListeningPost,
	kClassLastBase = kClassStarBase,
	kClassLastVessel = kClassLastBase,
	kClassMonster,
	kClassPlanets,
	kClassSpecial,
	kMaxClasses
};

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

// FUNCTION: STARFLEETOP 0x005357b0
tShipStrength::tShipStrength( void )
:	fMinClass( kClassFreighter ), fMaxClass( kClassStarBase ),
	fMinBPV( kMinBPV ), fMaxBPV( kMaxBPV ),
	fMinRatio( 0.8f ), fMaxRatio( 1.2f ),
	fRelativeToPrimaryTeam( false )
{
}

// FUNCTION: STARFLEETOP 0x005357ef
tShipStrength::tShipStrength( eClassTypes minClass, eClassTypes maxClass, int32 minBPV, int32 maxBPV )
:	fMinClass( minClass ), fMaxClass( maxClass ),
	fMinBPV( minBPV ), fMaxBPV( maxBPV ),
	fMinRatio( 0.8f ), fMaxRatio( 1.2f ),
	fRelativeToPrimaryTeam( false )
{
}

// FUNCTION: STARFLEETOP 0x00535833
tShipStrength::tShipStrength( const tShipStrength& other )
:	fMinClass( other.fMinClass ), fMaxClass( other.fMaxClass ),
	fMinBPV( other.fMinBPV ), fMaxBPV( other.fMaxBPV ),
	fMinRatio( other.fMinRatio ), fMaxRatio( other.fMaxRatio ),
	fRelativeToPrimaryTeam( other.fRelativeToPrimaryTeam )
{
}

// FUNCTION: STARFLEETOP 0x00535877
void tShipStrength::fn_00535877( tShipStrength strength )
{
	fMinClass = strength.fMinClass;
	fMaxClass = strength.fMaxClass;
	fMinBPV = strength.fMinBPV;
	fMaxBPV = strength.fMaxBPV;
	fMinRatio = strength.fMinRatio;
	fMaxRatio = strength.fMaxRatio;
	fRelativeToPrimaryTeam = strength.fRelativeToPrimaryTeam;
}

// FUNCTION: STARFLEETOP 0x005358b0
void tShipStrength::StreamOut( nDataStore::tOutput& output ) const
{
	output << (int32u)fMinClass << (int32u)fMaxClass;
	// MATCH-ONLY: the casts name the write the symbol table has at 0x00535919.
	output << (int32u)fMinBPV << (int32u)fMaxBPV;
	// HYPOTHESIS: the original called operator<<( float ), folded by the linker into the write at
	// 0x00535919: it loads the ratios through the x87 stack. That name is not the claimed one, so
	// the ratios' bits go to the claimed write here and those loads differ.
	output << *(const int32u*)&fMinRatio << *(const int32u*)&fMaxRatio;
	output << fRelativeToPrimaryTeam;
}

// FUNCTION: STARFLEETOP 0x0053593a
void tShipStrength::StreamIn( nDataStore::tInput& input )
{
	input >> *(int32s*)&fMinClass >> *(int32s*)&fMaxClass;
	input >> fMinBPV >> fMaxBPV;
	// HYPOTHESIS: the original called operator>>( float& ), folded by the linker into the read at
	// 0x00535998; the ratios' bits go to the claimed read here.
	input >> *(int32s*)&fMinRatio >> *(int32s*)&fMaxRatio;
	input >> fRelativeToPrimaryTeam;
}
