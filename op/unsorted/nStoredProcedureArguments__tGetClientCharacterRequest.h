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
// in 0x00553cfb. Its name and return type are not known.
void fn_00554004( nDataStore::tInput& input, tAddItem& item );

namespace nStoredProcedureArguments
{

	class tGetClientCharacterRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// HYPOTHESIS: the reply address, as tRegisterForTurnBreakRequest takes it, and the
		// character's database identifier. The logon information procedure pushes a 0 before
		// the identifier, read here as a third argument; the constructor's ret 0x10 says it
		// takes four, so its declaration in that unit may have been an older one.
		tGetClientCharacterRequest( tSmartPtr<tObject_005d3679> replyAddress, const nDatabase::tID& characterID, int32 unknown );

		// The response (RTTI .?AVtGetClientCharacterResponse@tGetClientCharacterRequest@
		// nStoredProcedureArguments@@), constructor 0x00553c24: the tResponse base (0x10 bytes)
		// followed by a tAddItem at +0x10.
		class tGetClientCharacterResponse : public nSwitch::tResponse
		{
		public:
			tGetClientCharacterResponse();

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			int32 fn_0058c2e1();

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
