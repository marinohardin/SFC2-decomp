//	unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h
//
//	nAsyncCharacterProcedures::tLogOnCharacter, a procedure of the character server. Its
//	functions are in unsorted/nAsyncCharacterProcedures__tLogOnCharacter.cpp; its constructor
//	(0x005974ed, which the symbol table names after the class's callback) is in
//	Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_LogOnCharacter.cpp.
//	Not the database procedure nAsyncDatabaseProcedure::tLogOnCharacter.
//
//	Name from the exe's RTTI (.?AVtLogOnCharacter@nAsyncCharacterProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b36fc replaces only the destructor (slot 0,
//	0x00597621); the destructor is 0x0059763d.

#if !defined( nAsyncCharacterProcedures__tLogOnCharacter_h )
#define nAsyncCharacterProcedures__tLogOnCharacter_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tClientCharacter.h"

// nStoredProcedureArguments::tCharacterRequest and its tCharacterResponse are declared nowhere
// else yet; their functions belong to unsorted/nStoredProcedureArguments__tCharacterRequest.cpp
// and unsorted/nStoredProcedureArguments__tCharacterRequest__tCharacterResponse.cpp. Names from
// the exe's RTTI.
// The request opens on its namespace's line and the response in a block, each as its unit
// defines its members: tools/manifest.py compares the two as text.

// HYPOTHESIS: derived from tRequestWithResponse like the other stored procedure requests;
// 0x120 bytes, the distance from tLogOnCharacter's request to its response.
namespace nStoredProcedureArguments { class tCharacterRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tCharacterResponse;

		// 0x005557ba
		tCharacterRequest();
		// 0x0055586b, 0x0055596a and 0x00555a64. The parameters' meanings are not recovered.
		tCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::string& param_3, const std::string& param_4, const std::string& param_5, int param_6, bool param_7 );
		tCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::string& param_3, const std::string& param_4, const std::string& param_5, const std::string& param_6 );
		tCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::string& param_3, const std::string& param_4, int param_5, bool param_6, int param_7 );
		// The destructor is implicit: 0x00555824 stores no vftable. tLogOnCharacter's destructor
		// calls it out of line.
		// MATCH-ONLY: the compiler's deleting destructor (0x00555808), written out as a member.
		tCharacterRequest* scalar_deleting_destructor( unsigned char flags );

		// HYPOTHESIS: the class's two vtable functions 0x00555b4d and 0x00555b7a are these
		// stream slots, as in the other requests.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// The constructors build a tClientCharacter (0x004292ab) here and a string at +0x110.
		tClientCharacter	field_18;
		std::string	field_110;
	};

};

namespace nStoredProcedureArguments
{

	class tCharacterRequest::tCharacterResponse : public nSwitch::tResponse
	{
	public:
		// 0x005556cc
		tCharacterResponse();
		// HYPOTHESIS: 0x005556cc passes one argument to tResponse, as the other responses do.
		tCharacterResponse( int32 param_1 );
		// The destructor is implicit: tLogOnCharacter's destructor (0x0059763d) inlines it
		// with no vtable store, destroying the tClientCharacter at +0x10 and then calling
		// tResponse's destructor. 0x00555724 is its out-of-line copy.

		tClientCharacter	field_10;
	};

};

namespace nAsyncCharacterProcedures { class tLogOnCharacter; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncCharacterProcedures::tLogOnCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameters' types and names, as in tConnectPlayer.
		tLogOnCharacter( void* relay, void* ctlr );
		virtual ~tLogOnCharacter();
		// The callbacks the constructor registers for messages 5 to 7.
		void fn_0059769f( const nDataStore::tBuffer* pBuffer );
		void fn_005977b4( const nDataStore::tBuffer* pBuffer );
		void fn_005978d9( const nDataStore::tBuffer* pBuffer );

	protected:
		// The destructor (0x0059763d) destroys the response at +0x164 and then the request at
		// +0x44, in reverse order of declaration.
		nStoredProcedureArguments::tCharacterRequest	field_44;
		nStoredProcedureArguments::tCharacterRequest::tCharacterResponse	field_164;
		// HYPOTHESIS: the types; the constructor checks its parameters as "relay" and "ctlr".
		void* field_26c;
		void* field_270;
	};

// 0x0059ac00 allocates 0x274 bytes for one.
typedef char nAsyncCharacterProcedures_tLogOnCharacter_size_is_0x274[ sizeof( nAsyncCharacterProcedures::tLogOnCharacter ) == 0x274 ? 1 : -1 ];

#endif
