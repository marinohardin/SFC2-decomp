//	unsorted/tMapRelayS.h
//
//	tMapRelayS, the server's map relay. Its functions are in unsorted/tMapRelayS.cpp and
//	unsorted/tMapRelayS_005C11CB.cpp.
//
//	Name from the exe's RTTI (.?AVtMapRelayS@@); base tRelay from the RTTI hierarchy, the slots
//	from its vtable at 0x007b4258.

#if !defined( tMapRelayS_h )
#define tMapRelayS_h

#include <string>
#include <vector>

#include "Common/Object.h"
#include "Common/SmartPtr.h"
#include "unsorted/tRelay.h"
#include "unsorted/fn_005cf073_owner.h"

namespace nAsyncMapProcedures { class tCreateBaseAIs; }
class tHexPoint;
class tIdiom;
namespace nAsyncMapProcedures { class tMoveRequest; }
class tMapCtlrS;
class tMetaMapHex;

// The objects the factories build; the classes are declared in unsorted/tMapRelayS_005C11CB.cpp.
class tMemberCallback_tInitialize;
class tMemberCallback_tRequestMapSize;
class tMemberCallback_tRequestMapData;
class tMemberCallback_tProcessMap;
class tMemberCallback_tRequestTerrainAtHex;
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

// HYPOTHESIS: the member at tMapRelayS +0xdc. Its destructor is the empty body at 0x005d80e0,
// which the linker shares among classes, so the class is not recovered; its size is what is left
// of tMapRelayS, whose constructor calls 0x005cf073 on it.
// MATCH-ONLY: an inline constructor, so the call is made while the members are built.
class fn_005c19a3_Object : public fn_005cf073_owner {
public:
	fn_005c19a3_Object() { fn_005cf073(); }
	~fn_005c19a3_Object();
	// HYPOTHESIS: the battle procedure (0x005b1c10) calls it on the object 0x005c19a3 returns, with
	// the result of 0x005bac96 and the hex, and passes its result on as a tIdiom.
	tIdiom fn_005bdc65( std::string param_1, tMetaMapHex hex );
	// HYPOTHESIS: the battle procedure (0x005b1ce0) calls it on the same object, with the results of
	// two calls of 0x005bac96 around the hex, and passes its result on as a tIdiom.
	tIdiom fn_005bde4e( std::string param_1, tMetaMapHex hex, std::string param_3 );
	// HYPOTHESIS: the battle procedure (0x005b1662) calls it on the same object, as it does 0x005bdc65.
	tIdiom fn_005be272( std::string param_1, tMetaMapHex hex );
	// The news of the empires' economic points and alliances: the controller (0x005b9f79, 0x005ba488,
	// 0x005ba77c) loads ecx with the object 0x005c19a3 returns for each.
	tIdiom fn_005bd853( std::string empire, std::vector< std::string > allies );
	tIdiom fn_005bda5c( std::string empire, std::vector< std::string > enemies );
	tIdiom fn_005be45b( std::string empire, std::string second, std::string third );
	tIdiom fn_005be645( std::string empire, int newRank, int oldRank );
	tIdiom fn_005be851( std::string empire, int rank, long points );
	// The random news: 0x005b286e calls these on the same object.
	tIdiom fn_005bea13( std::string empire, tHexPoint position );
	tIdiom fn_005bebef( tHexPoint position );
	tIdiom fn_005bed95( tHexPoint position );
	tIdiom fn_005bef3b( tHexPoint position );
	tIdiom fn_005bf0e1( tHexPoint position );
	tIdiom fn_005bf287();
	tIdiom fn_005bf35d( tHexPoint position );
	tIdiom fn_005bf503( tHexPoint position );
	tIdiom fn_005bf6a9( tHexPoint position );
	tIdiom fn_005bf84f( tHexPoint position );
	tIdiom fn_005bf9f5( tHexPoint position );
	tIdiom fn_005bfb9b( tHexPoint position );
	tIdiom fn_005bfd41( tHexPoint position );
	tIdiom fn_005bfee7( tHexPoint position );
	tIdiom fn_005c008d( tHexPoint position );
	tIdiom fn_005c0233( tHexPoint position );
	tIdiom fn_005c03d9( tHexPoint position );
	tIdiom fn_005c057f( tHexPoint position );
	tIdiom fn_005c0725( std::string name );
	tIdiom fn_005c087e( tHexPoint position );
	tIdiom fn_005c0a24();

	int32u	field_00;
};

class tMapRelayS : public tRelay {
public:
	tMapRelayS();							// STARFLEETOP 0x005c0ba9
	virtual ~tMapRelayS();					// STARFLEETOP 0x005c0c4a
	// Slot 3 (0x005c1185).
	virtual bool fn_slot3( void );
	// Slot 4 (0x005c0ce3).
	virtual void fn_slot4( void );

	void fn_005c1531( tMemberCallback_tUpdateHex** out );
	void fn_005c1574( tMemberCallback_tChangeHexAttribute** out );
	void fn_005c15ba( tMemberCallback_tBaseTransitionVictoryPointAdjustment** out );
	void fn_005c14b5( tMemberCallback_tGetHex** out );
	void fn_005c14f8( tMemberCallback_tGetHexForUpdate** out );
	void fn_005c1472( tMemberCallback_tGetStartLocation** out );
	void fn_005c13e8( tMemberCallback_tCharacterLoggedOn** out );
	void fn_005c13a2( tMemberCallback_tMoveAccepted** out );
	void fn_005c1298( tMemberCallback_tRequestMapData** out );
	void fn_005c120e( tMemberCallback_tInitialize** out );
	void fn_005c11cb( nAsyncMapProcedures::tCreateBaseAIs** out );
	void fn_005c1255( tMemberCallback_tRequestMapSize** out );
	void fn_005c12db( tMemberCallback_tProcessMap** out );
	void fn_005c131e( tMemberCallback_tRequestTerrainAtHex** out );
	void fn_005c142b( tMemberCallback_tTurnBreak** out );
	void fn_005c15f3( tMemberCallback_fn_005c15f3** out );
	void fn_005c1639( tMemberCallback_tMoveAIs** out );
	void fn_005c167f( tMemberCallback_tEconomicStatusRequest** out );
	void fn_005c16c2( tMemberCallback_tGetPoliticalTension** out );
	void fn_005c1705( tMemberCallback_tGetPoliticalTensionMatrix** out );
	void fn_005c1748( tMemberCallback_tGetPoliticalTensionMatrixForUpdate** out );
	void fn_005c1781( tMemberCallback_tUpdatePoliticalTensionMatrix** out );
	void fn_005c17c7( tMemberCallback_fn_005c17c7** out );
	void fn_005c180a( tMemberCallback_fn_005c180a** out );
	void fn_005c1851( tMemberCallback_fn_005c1851** out );
	void fn_005c1894( tMemberCallback_fn_005c1894** out );
	void fn_005c18d7( tMemberCallback_fn_005c18d7** out );
	void fn_005c191b( tMemberCallback_fn_005c191b** out );
	void fn_005c195f( tMemberCallback_fn_005c195f** out );
	void* fn_005c19a3();
	void fn_005c1361( nAsyncMapProcedures::tMoveRequest** out );

	// +0xd0: not recovered.
	int32u	field_d0;
	// +0xd4: the pointer every factory above passes to the object it builds; the destructor
	// deletes it through slot 0 under the optex.
	// The constructor builds it with 0x005b6f8a, tMapCtlrS's constructor.
	tMapCtlrS*	m_d4;
	// +0xd8: the destructor releases a tRefCount at +0xc of the pointee, where
	// nSwitch::tAddress has it. HYPOTHESIS: the pointee is an address.
	tSmartPtr<nSwitch::tAddress>	field_d8;
	// +0xdc: fn_005c19a3 returns its address under the optex.
	fn_005c19a3_Object	field_dc;
};

typedef char tMapRelayS_size_is_0xe0[sizeof(tMapRelayS) == 0xe0 ? 1 : -1];

#endif
