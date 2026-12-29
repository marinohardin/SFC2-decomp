#include "unsorted/tDataBaseHandler.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBTimeProc/AsyncDatabaseProcedure_GetCurrentTurn.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBTimeProc/AsyncDatabaseProcedure_LockCurrentTurn.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBTimeProc/AsyncDatabaseProcedure_UnlockCurrentTurn.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_RepairShips.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_LogOffCharacter.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetLoggedOnCharacterIDs.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetFleetData.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterPosition.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterShipIDs.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterPrestige.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterOpenBidShipIDs.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterRank.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_GetCharacterMedals.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_SetPreparedMissionsID.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBCharacterProc/AsyncDatabaseProcedure_ClearPreparedMissionsID.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMissionProc/AsyncDatabaseProcedure_CheckExistencePreparedMission.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMissionProc/AsyncDatabaseProcedure_UpdatePreparedMission.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMissionProc/AsyncDatabaseProcedure_KillPreparedMission.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_TransactionUpdateStores.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMissionProc/AsyncDatabaseProcedure_AddPreparedMission.h"
#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBMissionProc/AsyncDatabaseProcedure_GetPreparedMission.h"

// HYPOTHESIS: the 0x48-byte object built by fn_00575023 is unnamed.
class fn_0057430c_object
{
public:
	fn_0057430c_object(void* arg);
	char m_pad[0x48];
};

// HYPOTHESIS: the 0x4c-byte object built by fn_00575066 is unnamed; its constructor takes the value at +0xd0 and the owner
class fn_00575066_object
{
public:
	fn_00575066_object(void* arg, tDataBaseHandler* owner);
	char m_pad[0x4c];
};

// FUNCTION: STARFLEETOP 0x00575023
void tDataBaseHandler::fn_00575023(fn_0057430c_object** out)
{
	*out = new fn_0057430c_object(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575066
void tDataBaseHandler::fn_00575066(fn_00575066_object** out)
{
	*out = new fn_00575066_object(field_d0, this);
}

// FUNCTION: STARFLEETOP 0x005750aa
void tDataBaseHandler::fn_005750aa(nAsyncDatabaseProcedure::tGetCurrentTurn** out)
{
	*out = new nAsyncDatabaseProcedure::tGetCurrentTurn(field_d0);
}

// FUNCTION: STARFLEETOP 0x005750ed
void tDataBaseHandler::fn_005750ed(nAsyncDatabaseProcedure::tLockCurrentTurn** out)
{
	*out = new nAsyncDatabaseProcedure::tLockCurrentTurn(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575130
void tDataBaseHandler::fn_00575130(nAsyncDatabaseProcedure::tUnlockCurrentTurn** out)
{
	*out = new nAsyncDatabaseProcedure::tUnlockCurrentTurn(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575173 is unnamed
class fn_00575173_object
{
public:
	fn_00575173_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575173
void tDataBaseHandler::fn_00575173(fn_00575173_object** out)
{
	*out = new fn_00575173_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_005751b6 is unnamed
class fn_005751b6_object
{
public:
	fn_005751b6_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x005751b6
void tDataBaseHandler::fn_005751b6(fn_005751b6_object** out)
{
	*out = new fn_005751b6_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_005751f9 is unnamed
class fn_005751f9_object
{
public:
	fn_005751f9_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x005751f9
void tDataBaseHandler::fn_005751f9(fn_005751f9_object** out)
{
	*out = new fn_005751f9_object(field_d0);
}

// HYPOTHESIS: the 0x98-byte object built by fn_0057523c is unnamed
class fn_0057523c_object
{
public:
	fn_0057523c_object(void* arg);
	char m_pad[0x98];
};

// FUNCTION: STARFLEETOP 0x0057523c
void tDataBaseHandler::fn_0057523c(fn_0057523c_object** out)
{
	*out = new fn_0057523c_object(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575282
void tDataBaseHandler::fn_00575282(nAsyncDatabaseProcedure::tRepairShips** out)
{
	*out = new nAsyncDatabaseProcedure::tRepairShips(field_d0);
}

// FUNCTION: STARFLEETOP 0x005752c5
void tDataBaseHandler::fn_005752c5(nAsyncDatabaseProcedure::tTransactionUpdateStores** out)
{
	*out = new nAsyncDatabaseProcedure::tTransactionUpdateStores(field_d0);
}

// HYPOTHESIS: the 0xa0-byte object built by fn_00575308 is unnamed
class fn_00575308_object
{
public:
	fn_00575308_object(void* arg);
	char m_pad[0xa0];
};

// FUNCTION: STARFLEETOP 0x00575308
void tDataBaseHandler::fn_00575308(fn_00575308_object** out)
{
	*out = new fn_00575308_object(field_d0);
}

// HYPOTHESIS: the 0x234-byte object built by fn_0057534e is unnamed; its destructor is tBmpSurf's (0x0072eea0) or a related one
class fn_0057534e_object
{
public:
	fn_0057534e_object(void* arg);
	char m_pad[0x234];
};

// FUNCTION: STARFLEETOP 0x0057534e
void tDataBaseHandler::fn_0057534e(fn_0057534e_object** out)
{
	*out = new fn_0057534e_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575394 is unnamed
class fn_00575394_object
{
public:
	fn_00575394_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575394
void tDataBaseHandler::fn_00575394(fn_00575394_object** out)
{
	*out = new fn_00575394_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_005753d7 is unnamed; it has a destructor, so the new-expression carries an EH frame
class fn_005753d7_object
{
public:
	fn_005753d7_object(void* arg);
	~fn_005753d7_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x005753d7
void tDataBaseHandler::fn_005753d7(fn_005753d7_object** out)
{
	*out = new fn_005753d7_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_0057541a is unnamed; its constructor is FUN_005642ca
class fn_0057541a_object
{
public:
	fn_0057541a_object(void* arg);
	~fn_0057541a_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x0057541a
void tDataBaseHandler::fn_0057541a(fn_0057541a_object** out)
{
	*out = new fn_0057541a_object(field_d0);
}

// FUNCTION: STARFLEETOP 0x0057545d
void tDataBaseHandler::fn_0057545d(nAsyncDatabaseProcedure::tLogOffCharacter** out)
{
	*out = new nAsyncDatabaseProcedure::tLogOffCharacter(field_d0);
}

// HYPOTHESIS: the object built by fn_005754a0 is unnamed
class fn_005754a0_object
{
public:
	fn_005754a0_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x005754a0
void tDataBaseHandler::fn_005754a0(fn_005754a0_object** out)
{
	*out = new fn_005754a0_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_005754e3 is unnamed; its constructor is FUN_0056210d
class fn_005754e3_object
{
public:
	fn_005754e3_object(void* arg);
	~fn_005754e3_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x005754e3
void tDataBaseHandler::fn_005754e3(fn_005754e3_object** out)
{
	*out = new fn_005754e3_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575526 is unnamed; its constructor is FUN_00561106
class fn_00575526_object
{
public:
	fn_00575526_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575526
void tDataBaseHandler::fn_00575526(fn_00575526_object** out)
{
	*out = new fn_00575526_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575569 is unnamed; it has a destructor, so the new-expression carries an EH frame
class fn_00575569_object
{
public:
	fn_00575569_object(void* arg);
	~fn_00575569_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575569
void tDataBaseHandler::fn_00575569(fn_00575569_object** out)
{
	*out = new fn_00575569_object(field_d0);
}

// FUNCTION: STARFLEETOP 0x005755ac
void tDataBaseHandler::fn_005755ac(nAsyncDatabaseProcedure::tGetLoggedOnCharacterIDs** out)
{
	*out = new nAsyncDatabaseProcedure::tGetLoggedOnCharacterIDs(field_d0);
}

// HYPOTHESIS: the object built by fn_005755ef is unnamed; same shape as nAsyncDatabaseProcedure::tGetLoggedOnCharacterIDs
class fn_005755ef_object
{
public:
	fn_005755ef_object(void* arg);
	~fn_005755ef_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x005755ef
void tDataBaseHandler::fn_005755ef(fn_005755ef_object** out)
{
	*out = new fn_005755ef_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575632 is unnamed; constructor FUN_00562429, destructor tBmpSurf's
class fn_00575632_object
{
public:
	fn_00575632_object(void* arg);
	~fn_00575632_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575632
void tDataBaseHandler::fn_00575632(fn_00575632_object** out)
{
	*out = new fn_00575632_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575675 is unnamed; same shape as fn_00575632_object
class fn_00575675_object
{
public:
	fn_00575675_object(void* arg);
	~fn_00575675_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575675
void tDataBaseHandler::fn_00575675(fn_00575675_object** out)
{
	*out = new fn_00575675_object(field_d0);
}

// HYPOTHESIS: the object built by fn_005756b8 is unnamed; same shape as fn_00575675_object, 0x58 bytes
class fn_005756b8_object
{
public:
	fn_005756b8_object(void* arg);
	~fn_005756b8_object();
	char m_pad[0x58];
};

// FUNCTION: STARFLEETOP 0x005756b8
void tDataBaseHandler::fn_005756b8(fn_005756b8_object** out)
{
	*out = new fn_005756b8_object(field_d0);
}

// HYPOTHESIS: the object built by fn_005756fb is unnamed; same shape as fn_00575675_object
class fn_005756fb_object
{
public:
	fn_005756fb_object(void* arg);
	~fn_005756fb_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x005756fb
void tDataBaseHandler::fn_005756fb(fn_005756fb_object** out)
{
	*out = new fn_005756fb_object(field_d0);
}

// HYPOTHESIS: the object built by fn_0057573e is unnamed; 0x48 bytes like fn_005756fb_object
class fn_0057573e_object
{
public:
	fn_0057573e_object(void* arg);
	~fn_0057573e_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x0057573e
void tDataBaseHandler::fn_0057573e(fn_0057573e_object** out)
{
	*out = new fn_0057573e_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575781 is unnamed; 0x48 bytes like fn_0057573e_object
class fn_00575781_object
{
public:
	fn_00575781_object(void* arg);
	~fn_00575781_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575781
void tDataBaseHandler::fn_00575781(fn_00575781_object** out)
{
	*out = new fn_00575781_object(field_d0);
}

// FUNCTION: STARFLEETOP 0x005757c4
void tDataBaseHandler::fn_005757c4(nAsyncDatabaseProcedure::tGetFleetData** out)
{
	*out = new nAsyncDatabaseProcedure::tGetFleetData(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575807
void tDataBaseHandler::fn_00575807(nAsyncDatabaseProcedure::tGetCharacterPosition** out)
{
	*out = new nAsyncDatabaseProcedure::tGetCharacterPosition(field_d0);
}

// FUNCTION: STARFLEETOP 0x0057584a
void tDataBaseHandler::fn_0057584a(nAsyncDatabaseProcedure::tGetCharacterShipIDs** out)
{
	*out = new nAsyncDatabaseProcedure::tGetCharacterShipIDs(field_d0);
}

// FUNCTION: STARFLEETOP 0x0057588d
void tDataBaseHandler::fn_0057588d(nAsyncDatabaseProcedure::tGetCharacterPrestige** out)
{
	*out = new nAsyncDatabaseProcedure::tGetCharacterPrestige(field_d0);
}

// FUNCTION: STARFLEETOP 0x005758d0
void tDataBaseHandler::fn_005758d0(nAsyncDatabaseProcedure::tGetCharacterOpenBidShipIDs** out)
{
	*out = new nAsyncDatabaseProcedure::tGetCharacterOpenBidShipIDs(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575913
void tDataBaseHandler::fn_00575913(nAsyncDatabaseProcedure::tGetCharacterRank** out)
{
	*out = new nAsyncDatabaseProcedure::tGetCharacterRank(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575956
void tDataBaseHandler::fn_00575956(nAsyncDatabaseProcedure::tGetCharacterMedals** out)
{
	*out = new nAsyncDatabaseProcedure::tGetCharacterMedals(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575999
void tDataBaseHandler::fn_00575999(nAsyncDatabaseProcedure::tSetPreparedMissionsID** out)
{
	*out = new nAsyncDatabaseProcedure::tSetPreparedMissionsID(field_d0);
}

// FUNCTION: STARFLEETOP 0x005759dc
void tDataBaseHandler::fn_005759dc(nAsyncDatabaseProcedure::tClearPreparedMissionsID** out)
{
	*out = new nAsyncDatabaseProcedure::tClearPreparedMissionsID(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575a1f is unnamed; it has a destructor, so the new-expression carries an EH frame
class fn_00575a1f_object
{
public:
	fn_00575a1f_object(void* arg);
	~fn_00575a1f_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575a1f
void tDataBaseHandler::fn_00575a1f(fn_00575a1f_object** out)
{
	*out = new fn_00575a1f_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575a62 is unnamed; same shape as fn_00575a1f_object
class fn_00575a62_object
{
public:
	fn_00575a62_object(void* arg);
	~fn_00575a62_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575a62
void tDataBaseHandler::fn_00575a62(fn_00575a62_object** out)
{
	*out = new fn_00575a62_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575aa5 is unnamed; same shape as fn_00575a62_object
class fn_00575aa5_object
{
public:
	fn_00575aa5_object(void* arg);
	~fn_00575aa5_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575aa5
void tDataBaseHandler::fn_00575aa5(fn_00575aa5_object** out)
{
	*out = new fn_00575aa5_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575ae8 is unnamed; same shape as fn_00575aa5_object
class fn_00575ae8_object
{
public:
	fn_00575ae8_object(void* arg);
	~fn_00575ae8_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575ae8
void tDataBaseHandler::fn_00575ae8(fn_00575ae8_object** out)
{
	*out = new fn_00575ae8_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575b2b is unnamed; same shape as fn_00575ae8_object
class fn_00575b2b_object
{
public:
	fn_00575b2b_object(void* arg);
	~fn_00575b2b_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575b2b
void tDataBaseHandler::fn_00575b2b(fn_00575b2b_object** out)
{
	*out = new fn_00575b2b_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575b6e is unnamed; same shape as fn_00575b2b_object
class fn_00575b6e_object
{
public:
	fn_00575b6e_object(void* arg);
	~fn_00575b6e_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575b6e
void tDataBaseHandler::fn_00575b6e(fn_00575b6e_object** out)
{
	*out = new fn_00575b6e_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575bb1 is unnamed; same shape as fn_00575b6e_object
class fn_00575bb1_object
{
public:
	fn_00575bb1_object(void* arg);
	~fn_00575bb1_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575bb1
void tDataBaseHandler::fn_00575bb1(fn_00575bb1_object** out)
{
	*out = new fn_00575bb1_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575bf4 is unnamed; same shape as fn_00575bb1_object
class fn_00575bf4_object
{
public:
	fn_00575bf4_object(void* arg);
	~fn_00575bf4_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575bf4
void tDataBaseHandler::fn_00575bf4(fn_00575bf4_object** out)
{
	*out = new fn_00575bf4_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575c37 is unnamed; same shape as fn_00575bf4_object
class fn_00575c37_object
{
public:
	fn_00575c37_object(void* arg);
	~fn_00575c37_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575c37
void tDataBaseHandler::fn_00575c37(fn_00575c37_object** out)
{
	*out = new fn_00575c37_object(field_d0);
}

// HYPOTHESIS: the 0x1f4-byte object built by fn_00575c7a is unnamed
class fn_00575c7a_object
{
public:
	fn_00575c7a_object(void* arg);
	char m_pad[0x1f4];
};

// FUNCTION: STARFLEETOP 0x00575c7a
void tDataBaseHandler::fn_00575c7a(fn_00575c7a_object** out)
{
	*out = new fn_00575c7a_object(field_d0);
}

// HYPOTHESIS: the 0x48-byte object built by fn_00575cc0 is unnamed; constructor FUN_00565ce5
class fn_00575cc0_object
{
public:
	fn_00575cc0_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575cc0
void tDataBaseHandler::fn_00575cc0(fn_00575cc0_object** out)
{
	*out = new fn_00575cc0_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575d03 is unnamed; constructor FUN_00565b49
class fn_00575d03_object
{
public:
	fn_00575d03_object(void* arg);
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575d03
void tDataBaseHandler::fn_00575d03(fn_00575d03_object** out)
{
	*out = new fn_00575d03_object(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575d46
void tDataBaseHandler::fn_00575d46(nAsyncDatabaseProcedure::tCheckExistencePreparedMission** out)
{
	*out = new nAsyncDatabaseProcedure::tCheckExistencePreparedMission(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575d89
void tDataBaseHandler::fn_00575d89(nAsyncDatabaseProcedure::tAddPreparedMission** out)
{
	*out = new nAsyncDatabaseProcedure::tAddPreparedMission(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575dcc
void tDataBaseHandler::fn_00575dcc(nAsyncDatabaseProcedure::tUpdatePreparedMission** out)
{
	*out = new nAsyncDatabaseProcedure::tUpdatePreparedMission(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575e0f
void tDataBaseHandler::fn_00575e0f(nAsyncDatabaseProcedure::tGetPreparedMission** out)
{
	*out = new nAsyncDatabaseProcedure::tGetPreparedMission(field_d0);
}

// FUNCTION: STARFLEETOP 0x00575e52
void tDataBaseHandler::fn_00575e52(nAsyncDatabaseProcedure::tKillPreparedMission** out)
{
	*out = new nAsyncDatabaseProcedure::tKillPreparedMission(field_d0);
}

#include "unsorted/nAsyncDatabaseProcedure__tGetAuctionShips.h"

// FUNCTION: STARFLEETOP 0x00575e95
void tDataBaseHandler::fn_00575e95(nAsyncDatabaseProcedure::tGetAuctionShips** out)
{
	*out = new nAsyncDatabaseProcedure::tGetAuctionShips(field_d0);
}

// HYPOTHESIS: the object built by fn_00575ed8 is unnamed; same shape as nAsyncDatabaseProcedure::tGetAuctionShips
class fn_00575ed8_object
{
public:
	fn_00575ed8_object(void* arg);
	~fn_00575ed8_object();
	char m_pad[0x60];
};

// FUNCTION: STARFLEETOP 0x00575ed8
void tDataBaseHandler::fn_00575ed8(fn_00575ed8_object** out)
{
	*out = new fn_00575ed8_object(field_d0);
}

#include "unsorted/nAsyncDatabaseProcedure__tCloseBids.h"

// FUNCTION: STARFLEETOP 0x00575f1b
void tDataBaseHandler::fn_00575f1b(nAsyncDatabaseProcedure::tCloseBids** out)
{
	*out = new nAsyncDatabaseProcedure::tCloseBids(field_d0);
}

// HYPOTHESIS: the object built by fn_00575f5e is unnamed; same shape as nAsyncDatabaseProcedure::tCloseBids, 0x48 bytes
class fn_00575f5e_object
{
public:
	fn_00575f5e_object(void* arg);
	~fn_00575f5e_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575f5e
void tDataBaseHandler::fn_00575f5e(fn_00575f5e_object** out)
{
	*out = new fn_00575f5e_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575fa1 is unnamed; same shape as fn_00575632_object
class fn_00575fa1_object
{
public:
	fn_00575fa1_object(void* arg);
	~fn_00575fa1_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575fa1
void tDataBaseHandler::fn_00575fa1(fn_00575fa1_object** out)
{
	*out = new fn_00575fa1_object(field_d0);
}

// HYPOTHESIS: the object built by fn_00575fe4 is unnamed; same shape as fn_00575fa1_object, 0x48 bytes
class fn_00575fe4_object
{
public:
	fn_00575fe4_object(void* arg);
	~fn_00575fe4_object();
	char m_pad[0x48];
};

// FUNCTION: STARFLEETOP 0x00575fe4
void tDataBaseHandler::fn_00575fe4(fn_00575fe4_object** out)
{
	*out = new fn_00575fe4_object(field_d0);
}
