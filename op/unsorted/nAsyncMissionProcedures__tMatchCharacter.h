//	nAsyncMissionProcedures__tMatchCharacter.h
//
//	Name from the exe's RTTI (.?AVtMatchCharacter@nAsyncMissionProcedures@@), vftable 0x007b3080.
//	The constructor is 0x0057bfd0; 0x00586503 allocates 0x3b8 bytes for one.
//
#if !defined( nAsyncMissionProcedures__tMatchCharacter_h )
#define nAsyncMissionProcedures__tMatchCharacter_h

#include <string>
#include "Common/Callback.h"
#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_0054dc44_list.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tServCharacter.h"

// HYPOTHESIS: member layout from the constructor and the destructor 0x0057c246.
namespace nAsyncMissionProcedures { class tMatchCharacter : public nSwitch::tAsyncProcedure
{
public:
	typedef tPoliticalTensionMatrix::tPoliticalTensionVector tPoliticalTensionVector;
	// HYPOTHESIS: the parameters' types and meaning.
	tMatchCharacter( void* param_1, void* param_2 );
	virtual ~tMatchCharacter();
	virtual void vfunction5();
	// The callbacks for the messages the constructor registers, 2 to 10.
	void fn_0057c354( const nDataStore::tBuffer* buffer );
	void fn_0057c4ec( const nDataStore::tBuffer* buffer );
	void fn_0057c6bb( const nDataStore::tBuffer* buffer );
	void fn_0057cc70( const nDataStore::tBuffer* buffer );
	void fn_0057cdcf( const nDataStore::tBuffer* buffer );
	void fn_0057d24a( const nDataStore::tBuffer* buffer );
	void fn_0057d4ce( const nDataStore::tBuffer* buffer );
	void fn_0057d63c( const nDataStore::tBuffer* buffer );
	void fn_0057d899( const nDataStore::tBuffer* buffer );
	// HYPOTHESIS: 0x0057d63c calls it with no argument and uses no result.
	void fn_0057da39();
	// HYPOTHESIS: 0x0057d24a and 0x0057d4ce call it with no argument when the database's answer
	// is a failure, and use no result.
	void fn_0057de99();
	// The first parameter's name is from the validate text; the second's meaning is not recovered.
	void fn_0057df90( nDatabase::tID ID, bool param_2 );
	void fn_0057e070( std::vector<tPoliticalTensionVector>::iterator& position );
	// The callback for the address's status changes.
	void fn_0057e0d4( nSwitch::tAddress::tStatusChangeInfo info );
	// HYPOTHESIS: a random test against the setting that belongs to the kind, 0 to 7.
	bool fn_0057e16e( int kind );
	// HYPOTHESIS: whether the tension between the hex's holder and the character's own empire is
	// above the limit the settings give.
	bool fn_0057e2a1();

private:
	void* field_44;
	void* field_48;
	tServCharacter field_4c;
	std::string field_1ac;
	// HYPOTHESIS: the callback the constructor allocates (12 bytes); the destructor deletes it
	// through its vtable. The symbol table's tMemberCallback names the argument type.
	tCallback<nSwitch::tAddress::tStatusChangeInfo>* field_1bc;
	tSmartPtr<nSwitch::tAddress> field_1c0;
	int32 field_1c4;	// -1 when no callback is registered with the address
	tPoliticalTensionMatrix field_1c8;
	// The list whose node allocation (0x0054dc7e) the constructor calls.
	fn_0054dc44_list field_228;
	tMetaMapHex field_238;
	// HYPOTHESIS: not set by the constructor; the ID after them is built at +0x310. 0x0057c354
	// stores the match event's value at +0x308.
	long field_308;
	long field_30c;	// HYPOTHESIS: 0x0057e16e tests it as a signed number
	nDatabase::tID field_310;
	tPreparedMissions field_320;
};

}

typedef char nAsyncMissionProcedures_tMatchCharacter_size_is_0x3b8[ sizeof( nAsyncMissionProcedures::tMatchCharacter ) == 0x3b8 ? 1 : -1 ];

#endif
