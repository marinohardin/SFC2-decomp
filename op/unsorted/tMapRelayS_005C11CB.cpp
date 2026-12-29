// HYPOTHESIS: the owner is tMapRelayS (the symbol table puts the preceding vtable function in
// that class); the field at +0xd4 is passed on to the new 0x68-byte object's constructor.
#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
// The class is in unsorted/nAsyncMapProcedures__tCreateBaseAIs.h; empty lines keep the line numbers.






#include "unsorted/nAsyncMapProcedures__tInitialize.h"
// The 0x1cc-byte object built at 0x005c120e is nAsyncMapProcedures::tInitialize, whose
// constructor is 0x005aca6f (unsorted/nAsyncMapProcedures__tInitialize.h). tMapRelayS.h still
// types the factory's out-parameter as the incomplete tMemberCallback_tInitialize, so the
// factory casts the new object to it.




// HYPOTHESIS: the 0x48-byte object built at 0x005b3286 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tRequestMapSize, nDataStore::tBuffer const*>, which does
// not fit a one-argument constructor). Real name and header unknown.
class tMemberCallback_tRequestMapSize;	// built as nAsyncMapProcedures::tRequestMapSize; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tRequestMapSize.h"




// HYPOTHESIS: the object built at 0x005b2dbc (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tRequestMapData, nDataStore::tBuffer const*>); size unknown.
class tMemberCallback_tRequestMapData;	// built as nAsyncMapProcedures::tRequestMapData; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tRequestMapData.h"




// HYPOTHESIS: the object built at 0x005b26e4 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tProcessMap, nDataStore::tBuffer const*>); one-argument
// constructor and 0x48-byte size taken from the call site. Real name and header unknown.
class tMemberCallback_tProcessMap;	// built as nAsyncMapProcedures::tProcessMap; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tProcessMap.h"




// HYPOTHESIS: the object built at 0x005b349b (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tRequestTerrainAtHex, nDataStore::tBuffer const*>); size unknown.
class tMemberCallback_tRequestTerrainAtHex;	// built as nAsyncMapProcedures::tRequestTerrainAtHex; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tRequestTerrainAtHex.h"




class tMemberCallback_tMoveAccepted;
class tMemberCallback_tCharacterLoggedOn;
class tMemberCallback_tTurnBreak;
class tMemberCallback_tGetStartLocation;
class tMemberCallback_tGetHex;
class tMemberCallback_tGetHexForUpdate;
class tMemberCallback_tUpdateHex;
class tMemberCallback_tChangeHexAttribute;
class tMemberCallback_tBaseTransitionVictoryPointAdjustment;
class tMemberCallback_fn_005c15f3;
class tMemberCallback_tMoveAIs;
class tMemberCallback_tEconomicStatusRequest;
class tMemberCallback_tGetPoliticalTension;
class tMemberCallback_tGetPoliticalTensionMatrix;
class tMemberCallback_tGetPoliticalTensionMatrixForUpdate;
class tMemberCallback_tUpdatePoliticalTensionMatrix;
class tMemberCallback_fn_005c17c7;
class tMemberCallback_fn_005c180a;
class tMemberCallback_fn_005c1851;
class tMemberCallback_fn_005c1894;
class tMemberCallback_fn_005c18d7;
class tMemberCallback_fn_005c191b;
class tMemberCallback_fn_005c195f;

#include "unsorted/tMapRelayS.h"
// The class tMapRelayS is in unsorted/tMapRelayS.h; empty lines keep the line numbers.



































// FUNCTION: STARFLEETOP 0x005c11cb
void tMapRelayS::fn_005c11cb( nAsyncMapProcedures::tCreateBaseAIs** out )
{
	*out = new nAsyncMapProcedures::tCreateBaseAIs( m_d4 );
}

// FUNCTION: STARFLEETOP 0x005c120e
void tMapRelayS::fn_005c120e( tMemberCallback_tInitialize** out )
{
	*out = (tMemberCallback_tInitialize*) new nAsyncMapProcedures::tInitialize( m_d4, this );
}

// FUNCTION: STARFLEETOP 0x005c1255
void tMapRelayS::fn_005c1255( tMemberCallback_tRequestMapSize** out )
{
	*out = (tMemberCallback_tRequestMapSize*) new nAsyncMapProcedures::tRequestMapSize( m_d4 );
}

// FUNCTION: STARFLEETOP 0x005c1298
void tMapRelayS::fn_005c1298( tMemberCallback_tRequestMapData** out )
{
	*out = (tMemberCallback_tRequestMapData*) new nAsyncMapProcedures::tRequestMapData( m_d4 );
}

// FUNCTION: STARFLEETOP 0x005c12db
void tMapRelayS::fn_005c12db( tMemberCallback_tProcessMap** out )
{
	*out = (tMemberCallback_tProcessMap*) new nAsyncMapProcedures::tProcessMap( m_d4 );
}

// FUNCTION: STARFLEETOP 0x005c131e
void tMapRelayS::fn_005c131e( tMemberCallback_tRequestTerrainAtHex** out )
{
	*out = (tMemberCallback_tRequestTerrainAtHex*) new nAsyncMapProcedures::tRequestTerrainAtHex( m_d4 );
}

#include "unsorted/nAsyncMapProcedures__tMoveRequest.h"

// HYPOTHESIS: a tMapRelayS member: the factory has the form of the ones around it, and it passes
// its own object to the procedure as the relay.
// FUNCTION: STARFLEETOP 0x005c1361
void tMapRelayS::fn_005c1361( nAsyncMapProcedures::tMoveRequest** out )
{
	*out = new nAsyncMapProcedures::tMoveRequest( this );
}

// HYPOTHESIS: the object built at 0x005adf3c (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tMoveAccepted, nDataStore::tBuffer const*>); one-argument
// constructor, size unknown.
class tMemberCallback_tMoveAccepted;	// built as nAsyncMapProcedures::tMoveAccepted; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tMoveAccepted.h"




// FUNCTION: STARFLEETOP 0x005c13a2
void tMapRelayS::fn_005c13a2( tMemberCallback_tMoveAccepted** out )
{
	*out = (tMemberCallback_tMoveAccepted*) new nAsyncMapProcedures::tMoveAccepted( m_d4 );
}

// HYPOTHESIS: the object built at 0x005aa306 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tCharacterLoggedOn, nDataStore::tBuffer const*>); size unknown.
class tMemberCallback_tCharacterLoggedOn;	// built as nAsyncMapProcedures::tCharacterLoggedOn; empty lines keep the line numbers
#include "Source/MetaClient/MetaClientCharacter/nAsyncClientCharacterProcedures__tCharacterLoggedOn.h"




// FUNCTION: STARFLEETOP 0x005c13e8
void tMapRelayS::fn_005c13e8( tMemberCallback_tCharacterLoggedOn** out )
{
	*out = (tMemberCallback_tCharacterLoggedOn*) new nAsyncMapProcedures::tCharacterLoggedOn( m_d4 );
}

// HYPOTHESIS: the object built at 0x005b431c (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tTurnBreak, nDataStore::tBuffer const*>); size unknown.
class tMemberCallback_tTurnBreak;	// built as nAsyncMapProcedures::tTurnBreak; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"




// FUNCTION: STARFLEETOP 0x005c142b
void tMapRelayS::fn_005c142b( tMemberCallback_tTurnBreak** out )
{
	*out = (tMemberCallback_tTurnBreak*) new nAsyncMapProcedures::tTurnBreak( this, m_d4 );
}

// HYPOTHESIS: the object built at 0x005ac897 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tGetStartLocation, nDataStore::tBuffer const*>); size
// taken from its siblings. Real name and header unknown.
class tMemberCallback_tGetStartLocation;	// built as nAsyncMapProcedures::tGetStartLocation; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tGetStartLocation.h"




// FUNCTION: STARFLEETOP 0x005c1472
void tMapRelayS::fn_005c1472( tMemberCallback_tGetStartLocation** out )
{
	*out = (tMemberCallback_tGetStartLocation*) new nAsyncMapProcedures::tGetStartLocation( m_d4 );
}

// HYPOTHESIS: the object built at 0x005abbd9 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tGetHex, nDataStore::tBuffer const*>); size taken from its siblings.
class tMemberCallback_tGetHex;	// built as nAsyncMapProcedures::tGetHex; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tGetHex.h"




// FUNCTION: STARFLEETOP 0x005c14b5
void tMapRelayS::fn_005c14b5( tMemberCallback_tGetHex** out )
{
	*out = (tMemberCallback_tGetHex*) new nAsyncMapProcedures::tGetHex( m_d4 );
}

// HYPOTHESIS: the object built at 0x005abdc0 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tGetHexForUpdate, nDataStore::tBuffer const*>); takes no
// argument, size 0x74 from the allocation.
class tMemberCallback_tGetHexForUpdate;	// built as nAsyncMapProcedures::tGetHexForUpdate; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tGetHexForUpdate.h"




// FUNCTION: STARFLEETOP 0x005c14f8
void tMapRelayS::fn_005c14f8( tMemberCallback_tGetHexForUpdate** out )
{
	*out = (tMemberCallback_tGetHexForUpdate*) new nAsyncMapProcedures::tGetHexForUpdate;
}

// HYPOTHESIS: the object built at 0x005b4a0b (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tUpdateHex, nDataStore::tBuffer const*>); size unknown.
class tMemberCallback_tUpdateHex;	// built as nAsyncMapProcedures::tUpdateHex; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tUpdateHex.h"




// FUNCTION: STARFLEETOP 0x005c1531
void tMapRelayS::fn_005c1531( tMemberCallback_tUpdateHex** out )
{
	*out = (tMemberCallback_tUpdateHex*) new nAsyncMapProcedures::tUpdateHex( m_d4 );
}

// HYPOTHESIS: the object built at 0x005a9b56 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tChangeHexAttribute, nDataStore::tBuffer const*>);
// one-argument constructor, size above 0x7f from the allocation.
class tMemberCallback_tChangeHexAttribute;	// built as nAsyncMapProcedures::tChangeHexAttribute; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tChangeHexAttribute.h"




// FUNCTION: STARFLEETOP 0x005c1574
void tMapRelayS::fn_005c1574( tMemberCallback_tChangeHexAttribute** out )
{
	*out = (tMemberCallback_tChangeHexAttribute*) new nAsyncMapProcedures::tChangeHexAttribute( m_d4 );
}

// HYPOTHESIS: the object built at 0x005a94bd (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tBaseTransitionVictoryPointAdjustment, nDataStore::tBuffer const*>).
class tMemberCallback_tBaseTransitionVictoryPointAdjustment;	// built as nAsyncMapProcedures::tBaseTransitionVictoryPointAdjustment; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tBaseTransitionVictoryPointAdjustment.h"




// FUNCTION: STARFLEETOP 0x005c15ba
void tMapRelayS::fn_005c15ba( tMemberCallback_tBaseTransitionVictoryPointAdjustment** out )
{
	*out = (tMemberCallback_tBaseTransitionVictoryPointAdjustment*) new nAsyncMapProcedures::tBaseTransitionVictoryPointAdjustment;
}

// HYPOTHESIS: the object built at 0x005b3701; size, constructor arguments and real name unknown.
class tMemberCallback_fn_005c15f3 {
public:
	tMemberCallback_fn_005c15f3( void* a );
	char pad00[0xc0];
};

// FUNCTION: STARFLEETOP 0x005c15f3
void tMapRelayS::fn_005c15f3( tMemberCallback_fn_005c15f3** out )
{
	*out = new tMemberCallback_fn_005c15f3( m_d4 );
}

// HYPOTHESIS: the object built at 0x005ae434 (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tMoveAIs); size and arguments guessed.
class tMemberCallback_tMoveAIs;	// built as nAsyncMapProcedures::tMoveAIs; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"




// FUNCTION: STARFLEETOP 0x005c1639
void tMapRelayS::fn_005c1639( tMemberCallback_tMoveAIs** out )
{
	*out = (tMemberCallback_tMoveAIs*) new nAsyncMapProcedures::tMoveAIs( m_d4 );
}

// HYPOTHESIS: the object built at 0x005ab671 (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tEconomicStatusRequest); size guessed.
class tMemberCallback_tEconomicStatusRequest;	// built as nAsyncMapProcedures::tEconomicStatusRequest; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tEconomicStatusRequest.h"




// FUNCTION: STARFLEETOP 0x005c167f
void tMapRelayS::fn_005c167f( tMemberCallback_tEconomicStatusRequest** out )
{
	*out = (tMemberCallback_tEconomicStatusRequest*) new nAsyncMapProcedures::tEconomicStatusRequest( m_d4 );
}

// HYPOTHESIS: the object built at 0x005ac284 (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tGetPoliticalTension); size guessed. Real name and header unknown.
class tMemberCallback_tGetPoliticalTension;	// built as nAsyncMapProcedures::tGetPoliticalTension; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTension.h"




// FUNCTION: STARFLEETOP 0x005c16c2
void tMapRelayS::fn_005c16c2( tMemberCallback_tGetPoliticalTension** out )
{
	*out = (tMemberCallback_tGetPoliticalTension*) new nAsyncMapProcedures::tGetPoliticalTension( m_d4 );
}

// HYPOTHESIS: the object built at 0x005ac452 (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tGetPoliticalTensionMatrix); size guessed. Real name and header unknown.
class tMemberCallback_tGetPoliticalTensionMatrix;	// built as nAsyncMapProcedures::tGetPoliticalTensionMatrix; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrix.h"




// FUNCTION: STARFLEETOP 0x005c1705
void tMapRelayS::fn_005c1705( tMemberCallback_tGetPoliticalTensionMatrix** out )
{
	*out = (tMemberCallback_tGetPoliticalTensionMatrix*) new nAsyncMapProcedures::tGetPoliticalTensionMatrix( m_d4 );
}

// HYPOTHESIS: the object built at 0x005ac60b (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate); no argument, size 0x60 from the allocation.
class tMemberCallback_tGetPoliticalTensionMatrixForUpdate;	// built as nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate.h"




// FUNCTION: STARFLEETOP 0x005c1748
void tMapRelayS::fn_005c1748( tMemberCallback_tGetPoliticalTensionMatrixForUpdate** out )
{
	*out = (tMemberCallback_tGetPoliticalTensionMatrixForUpdate*) new nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate;
}

// HYPOTHESIS: the object built at 0x005b4d87, a tMemberCallback instance for
// nAsyncMapProcedures::tUpdatePoliticalTensionMatrix with a tBuffer const* argument.
class tMemberCallback_tUpdatePoliticalTensionMatrix;	// built as nAsyncMapProcedures::tUpdatePoliticalTensionMatrix; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tUpdatePoliticalTensionMatrix.h"




// FUNCTION: STARFLEETOP 0x005c1781
void tMapRelayS::fn_005c1781( tMemberCallback_tUpdatePoliticalTensionMatrix** out )
{
	*out = (tMemberCallback_tUpdatePoliticalTensionMatrix*) new nAsyncMapProcedures::tUpdatePoliticalTensionMatrix( m_d4 );
}

// HYPOTHESIS: the 0x58-byte object whose constructor is at 0x005a8e41 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tAssignCombatDamagePrestige, nDataStore::tBuffer const*>).
// Real name and header unknown.
class tMemberCallback_fn_005c17c7 {
public:
	tMemberCallback_fn_005c17c7( void* a );
	char pad00[0x58];
};

// FUNCTION: STARFLEETOP 0x005c17c7
void tMapRelayS::fn_005c17c7( tMemberCallback_fn_005c17c7** out )
{
	*out = new tMemberCallback_fn_005c17c7( m_d4 );
}

// HYPOTHESIS: the 0x1e0-byte object built at 0x005b0833 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tProcessBattle, nDataStore::tBuffer const*>); it is
// tProcessBattle itself.
class tMemberCallback_fn_005c180a;	// built as nAsyncMapProcedures::tProcessBattle; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tProcessBattle.h"




// FUNCTION: STARFLEETOP 0x005c180a
void tMapRelayS::fn_005c180a( tMemberCallback_fn_005c180a** out )
{
	*out = (tMemberCallback_fn_005c180a*) new nAsyncMapProcedures::tProcessBattle( this, m_d4 );
}

// HYPOTHESIS: the object built by 0x005ac098 (the symbol table calls it
// tMemberCallback<nAsyncMapProcedures::tGetNearestBase, nDataStore::tBuffer const*>).
// Real name and header unknown.
class tMemberCallback_fn_005c1851 {
public:
	tMemberCallback_fn_005c1851( void* a );
	char pad00[0x78];
};

// FUNCTION: STARFLEETOP 0x005c1851
void tMapRelayS::fn_005c1851( tMemberCallback_fn_005c1851** out )
{
	*out = new tMemberCallback_fn_005c1851( m_d4 );
}

// HYPOTHESIS: the object built at 0x005aba18 (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tGetEmpireStatus); size guessed. Real name and header unknown.
class tMemberCallback_fn_005c1894;	// built as nAsyncMapProcedures::tGetEmpireStatus; empty lines keep the line numbers
#include "unsorted/nAsyncMapProcedures__tGetEmpireStatus.h"




// FUNCTION: STARFLEETOP 0x005c1894
void tMapRelayS::fn_005c1894( tMemberCallback_fn_005c1894** out )
{
	*out = (tMemberCallback_fn_005c1894*) new nAsyncMapProcedures::tGetEmpireStatus( m_d4 );
}

// HYPOTHESIS: the object built by 0x005b27d9 (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tRandomNews); size guessed. Real name and header unknown.
class tMemberCallback_fn_005c18d7 {
public:
	tMemberCallback_fn_005c18d7( tMapRelayS* a, void* b );
	char pad00[0x4c];
};

// FUNCTION: STARFLEETOP 0x005c18d7
void tMapRelayS::fn_005c18d7( tMemberCallback_fn_005c18d7** out )
{
	*out = new tMemberCallback_fn_005c18d7( this, m_d4 );
}

// HYPOTHESIS: the object built by 0x005ab5a5 (the symbol table calls it a tMemberCallback
// instance for nAsyncMapProcedures::tEconomicReport); size from the operator new argument.
// Real name and header unknown.
class tMemberCallback_fn_005c191b {
public:
	tMemberCallback_fn_005c191b( tMapRelayS* a, void* b );
	char pad00[0x4c];
};

// FUNCTION: STARFLEETOP 0x005c191b
void tMapRelayS::fn_005c191b( tMemberCallback_fn_005c191b** out )
{
	*out = new tMemberCallback_fn_005c191b( this, m_d4 );
}

// HYPOTHESIS: another tMemberCallback instance for nAsyncMapProcedures; size and
// constructor arguments are guesses. Real name and header unknown.
class tMemberCallback_fn_005c195f {
public:
	tMemberCallback_fn_005c195f( tMapRelayS* a, void* b );
	char pad00[0x4c];
};

// FUNCTION: STARFLEETOP 0x005c195f
void tMapRelayS::fn_005c195f( tMemberCallback_fn_005c195f** out )
{
	*out = new tMemberCallback_fn_005c195f( this, m_d4 );
}

#include "Common/Thread/Optex.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: a tMapRelayS member (neighbouring address); the returned pointer's type is a guess.
// FUNCTION: STARFLEETOP 0x005c19a3
void* tMapRelayS::fn_005c19a3()
{
	tOptex::tGuard guard( &field_b8 );
	return &field_dc;
}