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
#include "unsorted/fn_0054dc44_list.h"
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

class tHeartbeatTimer;
class tMissionMatcherCtlrS;
class tTaskAssignTeams;
class fn_00581aaf_object;

// HYPOTHESIS: member layout from the constructor and the destructor 0x005776a5.
namespace nAsyncMissionProcedures { class tChooseMission : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the parameters' types and meaning.
	tChooseMission( void* param_1, void* param_2 );
	virtual ~tChooseMission();
	// HYPOTHESIS: 0x00579ca9, in this class's vftable; the slot is the one the sibling procedures override.
	virtual void vfunction5();

	// HYPOTHESIS: a friend: 0x0057ecda calls 0x0057a3c5 on this class.
	friend class ::tTaskAssignTeams;
	// HYPOTHESIS: a friend: 0x00581eb2 calls 0x0057a3c5 and 0x0057a42f on this class.
	friend class ::fn_00581aaf_object;

protected:
	// The callbacks for the messages the constructor (0x0057727b) registers, 3 to 12.
	void fn_005778c8( const nDataStore::tBuffer* buffer );
	void fn_00577ab3( const nDataStore::tBuffer* buffer );
	void fn_00577e43( const nDataStore::tBuffer* buffer );
	void fn_00578222( const nDataStore::tBuffer* buffer );
	void fn_00578aaf( const nDataStore::tBuffer* buffer );
	void fn_00578e53( const nDataStore::tBuffer* buffer );
	void fn_00579034( const nDataStore::tBuffer* buffer );
	void fn_005792ad( const nDataStore::tBuffer* buffer );
	void fn_005794ec( const nDataStore::tBuffer* buffer );
	void fn_00579960( const nDataStore::tBuffer* buffer );
	// The callbacks kept at +0x574 and +0x57c.
	void fn_005788c0( unsigned long param_1 );
	void fn_0057987e( unsigned long param_1 );
	// The callback for the address's status changes.
	void fn_00579e4c( nSwitch::tAddress::tStatusChangeInfo info );
	// Finds the political tensions of the character at +0x74 by its value at +0x110.
	void fn_0057a272( std::vector<tPoliticalTensionMatrix::tPoliticalTensionVector>::iterator& position );
	// 0x00578222 calls it last; its asserts name AsyncMissionProcedures_ChooseMissionProcedure.cpp.
	void fn_005783e5();
	// HYPOTHESIS: the parameters' types; 0x00577ab3 hands each the ID at +0x1d4, the second and
	// the third by value.
	void fn_00579ed9( const nDatabase::tID& id );
	void fn_0057a1c7( nDatabase::tID id, bool param_2 );
	void fn_0057a2d6( nDatabase::tID id );
	// HYPOTHESIS: the results' types; 0x005788c0 hands each an ID by value and calls 0x0054340c on
	// the character 0x0057a3c5 returns.
	void fn_00579fcd( nDatabase::tID id );
	void fn_0057a0fd( nDatabase::tID id );	// 0x00579fcd calls it last
	tServCharacter* fn_0057a3c5( nDatabase::tID id );
	// HYPOTHESIS: one human fewer to wait for; the parameter's type by its copy and destructor.
	void fn_0057a08b( nDatabase::tID id );
	// The political tensions whose value at +0xc is this one.
	std::vector<tPoliticalTensionMatrix::tPoliticalTensionVector>::iterator fn_0057a42f( int value );
	// 0x005788c0 and 0x00578aaf call it last.
	void fn_00578cc7();
	// 0x00578cc7 and 0x00578e53 call it last.
	void fn_00578f73();
	// 0x00579034 calls it last.
	void fn_005791af();
	// 0x0057987e and 0x00579960 call it last.
	void fn_00579add();

private:
	// 0x00577ab3 calls 0x0058319a on it.
	tMissionMatcherCtlrS* field_44;
	void* field_48;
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
	// The list whose node allocation (0x0054dc7e) the constructor calls.
	fn_0054dc44_list field_260;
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
	// HYPOTHESIS: the number of answers still awaited: 0x00578aaf takes one off for each response.
	int32 field_568;
	int32 field_56c;	// 0x005794ec sets it to 0, 0x00579960 adds one for each play response
	// Two timers and two callbacks, all allocated by the constructor. HYPOTHESIS: each callback
	// belongs to the timer before it.
	tHeartbeatTimer* field_570;
	tCallback<unsigned long>* field_574;
	tHeartbeatTimer* field_578;
	tCallback<unsigned long>* field_57c;
	tPreparedMissions field_580;
	bool field_618;
	bool field_619;
	bool field_61a;
	int8u field_61b[0x5];
};

}

typedef char nAsyncMissionProcedures_tChooseMission_size_is_0x620[ sizeof( nAsyncMissionProcedures::tChooseMission ) == 0x620 ? 1 : -1 ];

#endif
