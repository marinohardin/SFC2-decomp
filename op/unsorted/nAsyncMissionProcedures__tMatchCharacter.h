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
#include "unsorted/nStoredProcedureArguments__tGetNewsRequest.h"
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
	void fn_0057e070( std::vector<tPoliticalTensionVector>::iterator& position );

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
	// HYPOTHESIS: the element type is that of the list destructor it calls (0x0057a5be).
	std::list<tNewsStory> field_228;
	tMetaMapHex field_238;
	// HYPOTHESIS: not set by the constructor; the ID after it is built at +0x310.
	char field_308[0x8];
	nDatabase::tID field_310;
	tPreparedMissions field_320;
};

}

typedef char nAsyncMissionProcedures_tMatchCharacter_size_is_0x3b8[ sizeof( nAsyncMissionProcedures::tMatchCharacter ) == 0x3b8 ? 1 : -1 ];

#endif
