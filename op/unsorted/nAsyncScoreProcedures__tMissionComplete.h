//	nAsyncScoreProcedures__tMissionComplete.h
//
//	Name from the exe's RTTI.
//
#if !defined( nAsyncScoreProcedures__tMissionComplete_h )
#define nAsyncScoreProcedures__tMissionComplete_h

#include <string>
#include <vector>

#include "Common/Database/DatabaseID.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/fn_00565382_Vec.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tBattles.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "unsorted/tServCharacter.h"

// HYPOTHESIS: the 0x14-byte member tMissionComplete holds at +0x214, known by its destructor
// alone; the size is the distance to the next member.
class c_0059f07c
{
public:
	~c_0059f07c();

	char field_0[0x14];
};

// HYPOTHESIS: RTTI names the class; the members are those its destructor (0x0059ca3c) destroys,
// at the offsets it uses. What lies between them is not known.
namespace nAsyncScoreProcedures { class tMissionComplete : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tMissionComplete( void* relay );
		virtual ~tMissionComplete();
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tMissionComplete* scalar_deleting_destructor( unsigned char flags );

	protected:
		std::string field_44;
		int8u field_54[0x4];
		tMissionCompleteResults field_58;
		nDatabase::tID field_88;
		std::string field_98;
		int8u field_a8[0x4];
		std::vector< tServCharacter > field_ac;
		fn_00565382_Vec field_bc;
		tPoliticalTensionMatrix field_cc;
		tMetaMapHex field_130;
		int8u field_200[0x14];
		c_0059f07c field_214;
		tBattles field_228;
		nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse field_460;
	};

	// The size the exe allocates (0x005a30ce).
	typedef char tMissionComplete_size_is_0x490[sizeof( tMissionComplete ) == 0x490 ? 1 : -1];
}

#endif
