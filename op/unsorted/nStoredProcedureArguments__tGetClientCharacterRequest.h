//	nStoredProcedureArguments__tGetClientCharacterRequest.h
//
//	Name from the exe's RTTI (.?AVtGetClientCharacterRequest@nStoredProcedureArguments@@).
//	Constructor 0x00553e1e. The layout follows the logon information procedure, which builds
//	one on the stack and destroys it inline: a member at +0x18 (destructor 0x0053d691), then
//	the base.
//
#if !defined( nStoredProcedureArguments__tGetClientCharacterRequest_h )
#define nStoredProcedureArguments__tGetClientCharacterRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tAddItem.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Database/DatabaseID.h"
#include <vector>

// HYPOTHESIS: reads the response's list from the stream; cdecl by the two pops after the call
// in 0x00553cfb. Its name is not known; it returns the stream.
nDataStore::tInput& fn_00554004( nDataStore::tInput& input, tAddItem& item );

namespace nStoredProcedureArguments
{

	class tGetClientCharacterRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tGetClientCharacterRequest();

		// The constructor pops four arguments. The second comes from
		// 0x00719580 in the logon procedure and is 4 in the player list.
		// The character identifier follows it, then the flag passed as
		// 0 in the logon procedure and 1 in the player list.
		tGetClientCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& characterID, bool param_4 );
		// 0x00553db2: the same request with no identifiers.
		tGetClientCharacterRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool param_3 );

		// The response (RTTI .?AVtGetClientCharacterResponse@tGetClientCharacterRequest@
		// nStoredProcedureArguments@@), constructor 0x00553c24: the tResponse base (0x10 bytes)
		// followed by a tAddItem at +0x10.
		class tGetClientCharacterResponse : public nSwitch::tResponse
		{
		public:
			tGetClientCharacterResponse();
			// HYPOTHESIS: 0x00553c9e; 0x0059607d passes it the address of its tAddItem.
			tGetClientCharacterResponse( const tAddItem& characters );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			int32 fn_0058c2e1();
			// HYPOTHESIS: the response's character, or null; 0x00587d2d checks it.
			tClientCharacter* fn_00553d1a();

			tAddItem	field_10;
		};

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// The default constructor 0x00553d3b clears a vector at +0x18 (the allocator byte, then
		// three pointers), whose destructor 0x0053d691 is ~vector<tID>; StreamOut 0x00553e9c
		// writes it with 0x0053d6fe, then pushes the byte at +0x28.
		std::vector<nDatabase::tID> field_18;
		bool field_28;	// HYPOTHESIS: the flag the callers pass as 0 or 1; one byte by StreamOut.
	};

};

typedef char nStoredProcedureArguments_tGetClientCharacterRequest_size_is_0x2c[ sizeof( nStoredProcedureArguments::tGetClientCharacterRequest ) == 0x2c ? 1 : -1 ];

#endif
