//	nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse.h
//
//	Name from the exe's RTTI. The constructor is 0x00553046, the destructor 0x005530ac.
//
#if !defined( nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse_h )
#define nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse_h

#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaMapHex.h"

namespace nStoredProcedureArguments { class tGetCharacterPositionRequest::tGetCharacterPositionResponse : public nSwitch::tResponse
	{
	public:
		tGetCharacterPositionResponse();
		// HYPOTHESIS: the parameter names.
		tGetCharacterPositionResponse( const tMetaMapHex& hex, const tHexPoint& point );
		// The destructor is implicit (0x005530ac).

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the two members' types. Only the size is confirmed; 0x005531b1, next to
		// this class's functions, hands out a member at +0xe0, which leaves exactly a
		// tMetaMapHex before it and room for a tHexPoint after it.
		tMetaMapHex field_10;
		tHexPoint field_e0;
	};

}

// 0xf8, the room 0x00594c11 gives its local.
typedef char nStoredProcedureArguments_tGetCharacterPositionResponse_size_is_0xf8[ sizeof( nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse ) == 0xf8 ? 1 : -1 ];

#endif
