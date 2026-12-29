//	unsorted/nStoredProcedureArguments__tMetaMapDescRequest.h
//
//	nStoredProcedureArguments::tMetaMapDescRequest, the request for the map's description. Its
//	functions are in unsorted/nStoredProcedureArguments__tMetaMapDescRequest.cpp,
//	unsorted/nStoredProcedureArguments__tMetaMapDescRequest_0054CC7F.cpp and unsorted/nStoredProcedureArguments__tMetaMapDescRequest_0055532D.cpp.
//
//	Name from the exe's RTTI (.?AVtMetaMapDescRequest@nStoredProcedureArguments@@, derived from
//	nSwitch::tRequestWithResponse). Its vtable 0x007b0f84 holds the deleting destructor (0x0054cbd3,
//	a body the linker shares with tScrapShipsRequest), StreamOut (0x0054cc7f) and StreamIn
//	(0x0055532d), then tRequestWithResponse's slots. The constructors are 0x0054cbbd (no
//	argument) and 0x0054cbef.

#if !defined( nStoredProcedureArguments__tMetaMapDescRequest_h )
#define nStoredProcedureArguments__tMetaMapDescRequest_h

#include "Common/BaseTypes.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tMetaMapDescRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// Name from the exe's RTTI (.?AVtResponse@tMetaMapDescRequest@nStoredProcedureArguments@@);
		// declared here so that its own header can define it.
		class tResponse;

		// 0x0054cbbd calls tRequestWithResponse's constructor without arguments and clears +0x18.
		tMetaMapDescRequest();
		// 0x0054cbef (ret 0xc) hands the reply address and one dword to tRequestWithResponse's
		// constructor, and stores the third argument at +0x18.
		tMetaMapDescRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool flag );

		// The destructor is the implicit one.
		// Both call tRequestWithResponse's first, then write or read the byte at +0x18 (StreamIn
		// through the out-of-line tInput::Get, 0x0042a309, stored as != 0).
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: the name is not recovered; streamed as one byte and read back as a bool.
		bool field_18;
	};
}

typedef char nStoredProcedureArguments_tMetaMapDescRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tMetaMapDescRequest ) == 0x1c ? 1 : -1 ];

#endif
