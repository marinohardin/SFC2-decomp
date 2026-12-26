//	nAsyncMissionProcedures__tChooseMission.h
//
//	Name from the exe's RTTI (.?AVtChooseMission@nAsyncMissionProcedures@@), vftable 0x007b2f7c.
//	The constructor is 0x0057727b; 0x00586570 allocates 0x620 bytes for one.
//
#if !defined( nAsyncMissionProcedures__tChooseMission_h )
#define nAsyncMissionProcedures__tChooseMission_h

#include <string>
#include <vector>
#include "Common/Callback.h"
#include "Common/SmartPtr.h"
#include "Common/Database/DatabaseID.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0057a66b_vector.h"
#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAICharacterParameters.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMissionProfile.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"

class tMissionMatcherCtlrS;

// HYPOTHESIS: member layout from the destructor 0x005776a5.
namespace nAsyncMissionProcedures { class tChooseMission : public nSwitch::tAsyncProcedure
{
public:
	virtual ~tChooseMission();

protected:
	// The constructor (0x0057727b) registers it as a callback.
	void fn_005778c8( const nDataStore::tBuffer* buffer );
	void fn_00577ab3( const nDataStore::tBuffer* buffer );
	void fn_00577e43( const nDataStore::tBuffer* buffer );
	void fn_00578222( const nDataStore::tBuffer* buffer );
	// 0x00578222 calls it last; its asserts name AsyncMissionProcedures_ChooseMissionProcedure.cpp.
	void fn_005783e5();
	// HYPOTHESIS: the parameters' types; 0x00577ab3 hands each the ID at +0x1d4, the second and
	// the third by value.
	void fn_00579ed9( const nDatabase::tID& id );
	void fn_0057a1c7( nDatabase::tID id, int32 param_2 );
	void fn_0057a2d6( nDatabase::tID id );

private:
	// 0x00577ab3 calls 0x0058319a on it.
	tMissionMatcherCtlrS* field_44;
	int8u field_48[0x4];
	// HYPOTHESIS: this response by its size and its one member with a destructor, at +0x14.
	nStoredProcedureArguments::tChooseMissionRequest::tChooseMissionResponse field_4c;
	tServCharacter field_74;
	nDatabase::tID field_1d4;
	std::string field_1e4;
	// HYPOTHESIS: the callback registered with the address below; RTTI names a member callback of
	// this class for the address's status changes.
	tCallback<nSwitch::tAddress::tStatusChangeInfo>* field_1f4;
	tSmartPtr<nSwitch::tAddress> field_1f8;
	int32 field_1fc;	// -1 when no callback is registered with the address
	tPoliticalTensionMatrix field_200;
	// HYPOTHESIS: the element type is that of the list destructor it calls (0x0057a5be).
	std::list<tNewsStory> field_260;
	int8u field_26c[0x4];
	tMetaMapHex field_270;
	tMissionProfile field_340;
	tMatchedMission field_3b4;
	fn_005717f7_vector field_4e8;
	std::vector< tAICharacterParameters > field_4f8;
	std::vector< nDatabase::tID > field_508;
	fn_0057a66b_vector field_518;
	std::vector< nDatabase::tID > field_528;
	std::vector< nDatabase::tID > field_538;
	std::vector< nDatabase::tID > field_548;
	std::vector< nDatabase::tID > field_558;
	int8u field_568[0x8];
	// HYPOTHESIS: four callbacks, deleted through their first virtual; RTTI names this class's
	// member callbacks for a buffer, a number and an ID, but not which is which here.
	tCallback<unsigned long>* field_570;
	tCallback<unsigned long>* field_574;
	tCallback<unsigned long>* field_578;
	tCallback<unsigned long>* field_57c;
	tPreparedMissions field_580;
	int8u field_618[0x8];
};

}

typedef char nAsyncMissionProcedures_tChooseMission_size_is_0x620[ sizeof( nAsyncMissionProcedures::tChooseMission ) == 0x620 ? 1 : -1 ];

#endif
