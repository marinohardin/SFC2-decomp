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

// HYPOTHESIS: the member tMissionComplete holds at +0x214, a std::vector by its default
// constructor, which 0x0059c810 has inline; its element is in unsorted/fn_0059E000.cpp.
class c_0059f07c
{
public:
	explicit c_0059f07c( const std::allocator< int >& al = std::allocator< int >() )
		: field_0( al ), field_4( 0 ), field_8( 0 ), field_c( 0 ) {}
	~c_0059f07c();

	std::allocator< int > field_0;
	void* field_4;
	void* field_8;
	void* field_c;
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
		// The callbacks the constructor registers for messages 2 to 7.
		void fn_0059cb25( const nDataStore::tBuffer* pBuffer );
		void fn_0059cf14( const nDataStore::tBuffer* pBuffer );
		void fn_0059d5a8( const nDataStore::tBuffer* pBuffer );
		void fn_0059d737( const nDataStore::tBuffer* pBuffer );
		void fn_0059d857( const nDataStore::tBuffer* pBuffer );
		void fn_0059d9a9( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the return type; 0x0059d9a9 uses no result.
		void fn_0059ec64();
		// HYPOTHESIS: the return types of the two it calls.
		void fn_0059ecdd();
		void fn_0059ed42();
		// HYPOTHESIS: members by their use of this; the return types. The second parameters are a
		// set of medal flags and a value that selects one medal.
		void fn_0059edcc( const nDatabase::tID& id, int32u medals );
		void fn_0059efe8( const nDatabase::tID& id, int32 level );
		// HYPOTHESIS: the return type; 0x0059d5a8 passes the characters of field_460.
		void fn_0059e8bf( std::vector< tServCharacter >& characters );
		// HYPOTHESIS: the return type; 0x0059d857 sends the value as the battle request's field_2c.
		int32 fn_0059dac4();
		// HYPOTHESIS: a member by its use of this; the parameter's meaning is not known.
		int fn_0059e793( unsigned int value );
		// 0x0059cf14 calls these two on itself; they do not read the object.
		long fn_0059e71f( long rank );
		double fn_0059e7f6( double x, double scale );
		// HYPOTHESIS: a member by its use of this; the parameter is a rank by the message it logs.
		std::string fn_0059e496( long rank );
		// HYPOTHESIS: the return type; the parameter is a victory level by the message it logs.
		float fn_0059e81b( int level );

	protected:
		std::string field_44;
		// HYPOTHESIS: the type; the constructor's parameter.
		void* field_54;
		tMissionCompleteResults field_58;
		nDatabase::tID field_88;
		std::string field_98;
		// HYPOTHESIS: a flag; 0x0059d9a9 stores the battle's result only when it is set.
		bool field_a8;
		std::vector< tServCharacter > field_ac;
		fn_00565382_Vec field_bc;
		tPoliticalTensionMatrix field_cc;
		tMetaMapHex field_130;
		// HYPOTHESIS: the types, from the values the constructor stores.
		int32 field_200;
		int32 field_204;
		int32 field_208;
		float field_20c;
		float field_210;
		c_0059f07c field_214;
		tBattles field_228;
		nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse field_460;
	};

	// The size the exe allocates (0x005a30ce).
	typedef char tMissionComplete_size_is_0x490[sizeof( tMissionComplete ) == 0x490 ? 1 : -1];
}

#endif
