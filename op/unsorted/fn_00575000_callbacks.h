#ifndef fn_00575000_callbacks_h
#define fn_00575000_callbacks_h

// Callback receivers shared with tDataBaseHandler. Preserve the existing symbol bindings.
class fn_0057430c_object;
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
namespace nAsyncDatabaseProcedure { class tAddPreparedMission; }
namespace nAsyncDatabaseProcedure { class tCheckExistencePreparedMission; }
namespace nAsyncDatabaseProcedure { class tClearPreparedMissionsID; }
namespace nAsyncDatabaseProcedure { class tCloseBids; }
namespace nAsyncDatabaseProcedure { class tGetAuctionShips; }
namespace nAsyncDatabaseProcedure { class tGetCharacterMedals; }
namespace nAsyncDatabaseProcedure { class tGetCharacterOpenBidShipIDs; }
namespace nAsyncDatabaseProcedure { class tGetCharacterPosition; }
namespace nAsyncDatabaseProcedure { class tGetCharacterPrestige; }
namespace nAsyncDatabaseProcedure { class tGetCharacterRank; }
namespace nAsyncDatabaseProcedure { class tGetCharacterShipIDs; }
namespace nAsyncDatabaseProcedure { class tGetCurrentTurn; }
namespace nAsyncDatabaseProcedure { class tGetFleetData; }
namespace nAsyncDatabaseProcedure { class tGetLoggedOnCharacterIDs; }
namespace nAsyncDatabaseProcedure { class tGetPreparedMission; }
namespace nAsyncDatabaseProcedure { class tKillPreparedMission; }
namespace nAsyncDatabaseProcedure { class tLockCurrentTurn; }
namespace nAsyncDatabaseProcedure { class tLogOffCharacter; }
namespace nAsyncDatabaseProcedure { class tRepairShips; }
namespace nAsyncDatabaseProcedure { class tSetPreparedMissionsID; }
namespace nAsyncDatabaseProcedure { class tTransactionUpdateStores; }
namespace nAsyncDatabaseProcedure { class tUnlockCurrentTurn; }
namespace nAsyncDatabaseProcedure { class tUpdatePreparedMission; }

class fn_00575023_owner
{
public:
	void fn_005750aa(nAsyncDatabaseProcedure::tGetCurrentTurn** out);
	void fn_005750ed(nAsyncDatabaseProcedure::tLockCurrentTurn** out);
	void fn_00575130(nAsyncDatabaseProcedure::tUnlockCurrentTurn** out);
	void fn_00575023(fn_0057430c_object** out);
	void fn_00575066(fn_00575066_object** out);
	void fn_00575173(fn_00575173_object** out);
	void fn_005751b6(fn_005751b6_object** out);
	void fn_005751f9(fn_005751f9_object** out);
	void fn_0057523c(fn_0057523c_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575282_owner
{
public:
	void fn_00575282(nAsyncDatabaseProcedure::tRepairShips** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005752c5_owner
{
public:
	void fn_005752c5(nAsyncDatabaseProcedure::tTransactionUpdateStores** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575308_owner
{
public:
	void fn_00575308(fn_00575308_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_0057534e_owner
{
public:
	void fn_0057534e(fn_0057534e_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575394_owner
{
public:
	void fn_00575394(fn_00575394_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005753d7_owner
{
public:
	void fn_005753d7(fn_005753d7_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_0057541a_owner
{
public:
	void fn_0057541a(fn_0057541a_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_0057545d_owner
{
public:
	void fn_0057545d(nAsyncDatabaseProcedure::tLogOffCharacter** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005754a0_owner
{
public:
	void fn_005754a0(fn_005754a0_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005754e3_owner
{
public:
	void fn_005754e3(fn_005754e3_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575526_owner
{
public:
	void fn_00575526(fn_00575526_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575569_owner
{
public:
	void fn_00575569(fn_00575569_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005755ac_owner
{
public:
	void fn_005755ac(nAsyncDatabaseProcedure::tGetLoggedOnCharacterIDs** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005755ef_owner
{
public:
	void fn_005755ef(fn_005755ef_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575632_owner
{
public:
	void fn_00575632(fn_00575632_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575675_owner
{
public:
	void fn_00575675(fn_00575675_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005756b8_owner
{
public:
	void fn_005756b8(fn_005756b8_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005756fb_owner
{
public:
	void fn_005756fb(fn_005756fb_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_0057573e_owner
{
public:
	void fn_0057573e(fn_0057573e_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575781_owner
{
public:
	void fn_00575781(fn_00575781_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005757c4_owner
{
public:
	void fn_005757c4(nAsyncDatabaseProcedure::tGetFleetData** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575807_owner
{
public:
	void fn_00575807(nAsyncDatabaseProcedure::tGetCharacterPosition** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_0057584a_owner
{
public:
	void fn_0057584a(nAsyncDatabaseProcedure::tGetCharacterShipIDs** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_0057588d_owner
{
public:
	void fn_0057588d(nAsyncDatabaseProcedure::tGetCharacterPrestige** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005758d0_owner
{
public:
	void fn_005758d0(nAsyncDatabaseProcedure::tGetCharacterOpenBidShipIDs** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575913_owner
{
public:
	void fn_00575913(nAsyncDatabaseProcedure::tGetCharacterRank** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575956_owner
{
public:
	void fn_00575956(nAsyncDatabaseProcedure::tGetCharacterMedals** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575999_owner
{
public:
	void fn_00575999(nAsyncDatabaseProcedure::tSetPreparedMissionsID** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_005759dc_owner
{
public:
	void fn_005759dc(nAsyncDatabaseProcedure::tClearPreparedMissionsID** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575a1f_owner
{
public:
	void fn_00575a1f(fn_00575a1f_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575a62_owner
{
public:
	void fn_00575a62(fn_00575a62_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575aa5_owner
{
public:
	void fn_00575aa5(fn_00575aa5_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575ae8_owner
{
public:
	void fn_00575ae8(fn_00575ae8_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575b2b_owner
{
public:
	void fn_00575b2b(fn_00575b2b_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575b6e_owner
{
public:
	void fn_00575b6e(fn_00575b6e_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575bb1_owner
{
public:
	void fn_00575bb1(fn_00575bb1_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575bf4_owner
{
public:
	void fn_00575bf4(fn_00575bf4_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575c37_owner
{
public:
	void fn_00575c37(fn_00575c37_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575c7a_owner
{
public:
	void fn_00575c7a(fn_00575c7a_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575cc0_owner
{
public:
	void fn_00575cc0(fn_00575cc0_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575d03_owner
{
public:
	void fn_00575d03(fn_00575d03_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575d46_owner
{
public:
	void fn_00575d46(nAsyncDatabaseProcedure::tCheckExistencePreparedMission** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575d89_owner
{
public:
	void fn_00575d89(nAsyncDatabaseProcedure::tAddPreparedMission** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575dcc_owner
{
public:
	void fn_00575dcc(nAsyncDatabaseProcedure::tUpdatePreparedMission** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575e0f_owner
{
public:
	void fn_00575e0f(nAsyncDatabaseProcedure::tGetPreparedMission** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575e52_owner
{
public:
	void fn_00575e52(nAsyncDatabaseProcedure::tKillPreparedMission** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575e95_owner
{
public:
	void fn_00575e95(nAsyncDatabaseProcedure::tGetAuctionShips** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575ed8_owner
{
public:
	void fn_00575ed8(fn_00575ed8_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575f1b_owner
{
public:
	void fn_00575f1b(nAsyncDatabaseProcedure::tCloseBids** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575f5e_owner
{
public:
	void fn_00575f5e(fn_00575f5e_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575fa1_owner
{
public:
	void fn_00575fa1(fn_00575fa1_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

class fn_00575fe4_owner
{
public:
	void fn_00575fe4(fn_00575fe4_object** out);
	char m_pad[0xd0];
	void* m_d0;
};

#endif
