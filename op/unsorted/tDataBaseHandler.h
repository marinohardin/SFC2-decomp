//	unsorted/tDataBaseHandler.h
//
//	tDataBaseHandler. Slot 4 registers the callbacks in the three page units that follow it.

#if !defined( tDataBaseHandler_h )
#define tDataBaseHandler_h

#include "unsorted/tRelay.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"

namespace nAsyncDatabaseProcedure
{
	class tAddNews;
	class tAddPreparedMission;
	class tCheckExistencePreparedMission;
	class tClearPreparedMissionsID;
	class tCloseBids;
	class tGetAuctionShips;
	class tGetCharacterMedals;
	class tGetCharacterOpenBidShipIDs;
	class tGetCharacterPosition;
	class tGetCharacterPrestige;
	class tGetCharacterRank;
	class tGetCharacterShipIDs;
	class tGetCurrentTurn;
	class tGetFleetData;
	class tGetLoggedOnCharacterIDs;
	class tGetNews;
	class tGetPreparedMission;
	class tKillNews;
	class tKillPreparedMission;
	class tLockCurrentTurn;
	class tLogOffCharacter;
	class tRepairShips;
	class tSetPreparedMissionsID;
	class tTransactionUpdateStores;
	class tUnlockCurrentTurn;
	class tUpdatePreparedMission;
}

class fn_0057430c_object;
class fn_00574fdf_object;
class fn_00575066_object;
class fn_00575173_object;
class fn_005751b6_object;
class fn_005751f9_object;
class fn_0057523c_object;
class fn_00575308_object;
class fn_0057534e_object;
class fn_00575394_object;
class fn_005753d7_object;
class fn_0057541a_object;
class fn_005754a0_object;
class fn_005754e3_object;
class fn_00575526_object;
class fn_00575569_object;
class fn_005755ef_object;
class fn_00575632_object;
class fn_00575675_object;
class fn_005756b8_object;
class fn_005756fb_object;
class fn_0057573e_object;
class fn_00575781_object;
class fn_00575a1f_object;
class fn_00575a62_object;
class fn_00575aa5_object;
class fn_00575ae8_object;
class fn_00575b2b_object;
class fn_00575b6e_object;
class fn_00575bb1_object;
class fn_00575bf4_object;
class fn_00575c37_object;
class fn_00575c7a_object;
class fn_00575cc0_object;
class fn_00575d03_object;
class fn_00575ed8_object;
class fn_00575f5e_object;
class fn_00575fa1_object;
class fn_00575fe4_object;

// Name from the exe's RTTI; base tRelay from the RTTI hierarchy, the slots from its vtable at
// 0x007b2e58.
class tDataBaseHandler : public tRelay
{
public:
	tDataBaseHandler();						// STARFLEETOP 0x00574544
	virtual ~tDataBaseHandler();			// STARFLEETOP 0x005745b4
	// Slot 4 (0x00574602).
	virtual void	fn_slot4( void );

	// HYPOTHESIS: slot 3 of the vtable (0x00574f77), the derived relays' fn_slot3; kept as a
	// plain member under its old symbol.
	bool fn_00574f77();

	// Slot 4 installs these methods on this handler. The callback vftable at 0x007b2e94
	// identifies tDataBaseHandler as the receiver. Each method creates one procedure.
	void fn_00574fdf(fn_00574fdf_object** out);
	void fn_00575023(fn_0057430c_object** out);
	void fn_00575066(fn_00575066_object** out);
	void fn_005750aa(nAsyncDatabaseProcedure::tGetCurrentTurn** out);
	void fn_005750ed(nAsyncDatabaseProcedure::tLockCurrentTurn** out);
	void fn_00575130(nAsyncDatabaseProcedure::tUnlockCurrentTurn** out);
	void fn_00575173(fn_00575173_object** out);
	void fn_005751b6(fn_005751b6_object** out);
	void fn_005751f9(fn_005751f9_object** out);
	void fn_0057523c(fn_0057523c_object** out);
	void fn_00575282(nAsyncDatabaseProcedure::tRepairShips** out);
	void fn_005752c5(nAsyncDatabaseProcedure::tTransactionUpdateStores** out);
	void fn_00575308(fn_00575308_object** out);
	void fn_0057534e(fn_0057534e_object** out);
	void fn_00575394(fn_00575394_object** out);
	void fn_005753d7(fn_005753d7_object** out);
	void fn_0057541a(fn_0057541a_object** out);
	void fn_0057545d(nAsyncDatabaseProcedure::tLogOffCharacter** out);
	void fn_005754a0(fn_005754a0_object** out);
	void fn_005754e3(fn_005754e3_object** out);
	void fn_00575526(fn_00575526_object** out);
	void fn_00575569(fn_00575569_object** out);
	void fn_005755ac(nAsyncDatabaseProcedure::tGetLoggedOnCharacterIDs** out);
	void fn_005755ef(fn_005755ef_object** out);
	void fn_00575632(fn_00575632_object** out);
	void fn_00575675(fn_00575675_object** out);
	void fn_005756b8(fn_005756b8_object** out);
	void fn_005756fb(fn_005756fb_object** out);
	void fn_0057573e(fn_0057573e_object** out);
	void fn_00575781(fn_00575781_object** out);
	void fn_005757c4(nAsyncDatabaseProcedure::tGetFleetData** out);
	void fn_00575807(nAsyncDatabaseProcedure::tGetCharacterPosition** out);
	void fn_0057584a(nAsyncDatabaseProcedure::tGetCharacterShipIDs** out);
	void fn_0057588d(nAsyncDatabaseProcedure::tGetCharacterPrestige** out);
	void fn_005758d0(nAsyncDatabaseProcedure::tGetCharacterOpenBidShipIDs** out);
	void fn_00575913(nAsyncDatabaseProcedure::tGetCharacterRank** out);
	void fn_00575956(nAsyncDatabaseProcedure::tGetCharacterMedals** out);
	void fn_00575999(nAsyncDatabaseProcedure::tSetPreparedMissionsID** out);
	void fn_005759dc(nAsyncDatabaseProcedure::tClearPreparedMissionsID** out);
	void fn_00575a1f(fn_00575a1f_object** out);
	void fn_00575a62(fn_00575a62_object** out);
	void fn_00575aa5(fn_00575aa5_object** out);
	void fn_00575ae8(fn_00575ae8_object** out);
	void fn_00575b2b(fn_00575b2b_object** out);
	void fn_00575b6e(fn_00575b6e_object** out);
	void fn_00575bb1(fn_00575bb1_object** out);
	void fn_00575bf4(fn_00575bf4_object** out);
	void fn_00575c37(fn_00575c37_object** out);
	void fn_00575c7a(fn_00575c7a_object** out);
	void fn_00575cc0(fn_00575cc0_object** out);
	void fn_00575d03(fn_00575d03_object** out);
	void fn_00575d46(nAsyncDatabaseProcedure::tCheckExistencePreparedMission** out);
	void fn_00575d89(nAsyncDatabaseProcedure::tAddPreparedMission** out);
	void fn_00575dcc(nAsyncDatabaseProcedure::tUpdatePreparedMission** out);
	void fn_00575e0f(nAsyncDatabaseProcedure::tGetPreparedMission** out);
	void fn_00575e52(nAsyncDatabaseProcedure::tKillPreparedMission** out);
	void fn_00575e95(nAsyncDatabaseProcedure::tGetAuctionShips** out);
	void fn_00575ed8(fn_00575ed8_object** out);
	void fn_00575f1b(nAsyncDatabaseProcedure::tCloseBids** out);
	void fn_00575f5e(fn_00575f5e_object** out);
	void fn_00575fa1(fn_00575fa1_object** out);
	void fn_00575fe4(fn_00575fe4_object** out);
	void fn_00576027(nAsyncDatabaseProcedure::tAddNews** out);
	void fn_0057606a(nAsyncDatabaseProcedure::tGetNews** out);
	void fn_005760ad(nAsyncDatabaseProcedure::tKillNews** out);

protected:
	// HYPOTHESIS: the member's type is the class the constructor allocates.
	nAsyncDatabaseProcedure::tAsyncDatabaseSingle*	field_d0;
};
typedef char tDataBaseHandler_size_is_0xd4[sizeof(tDataBaseHandler) == 0xd4 ? 1 : -1];

#endif
