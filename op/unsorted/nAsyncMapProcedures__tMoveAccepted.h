//	nAsyncMapProcedures__tMoveAccepted.h
//
//	Name from the exe's RTTI (.?AVtMoveAccepted@nAsyncMapProcedures@@), vftable 0x007b3f30. The
//	constructor is 0x005adf3c; 0x005c13a2 allocates 0xc0 bytes for one.
//
#if !defined( nAsyncMapProcedures__tMoveAccepted_h )
#define nAsyncMapProcedures__tMoveAccepted_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapMoveRequest.h"
#include "unsorted/nSwitch__tUniqueName.h"

namespace nAsyncMapProcedures { class tMoveAccepted : public nSwitch::tAsyncProcedure
	{
	public:
		// The parameter name is from the validate( ctlr ) text; its type is not known.
		tMoveAccepted( void* ctlr );
		virtual ~tMoveAccepted();
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 7 and 8.
		void fn_005ae07c( const nDataStore::tBuffer* buffer );
		void fn_005ae2a5( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: member names are not recovered.
		int field_44;
		nStoredProcedureArguments::tMetaMapMoveRequest::tMetaMapMoveResponse field_48;
		nSwitch::tUniqueName field_90;
	};
}

typedef char nAsyncMapProcedures_tMoveAccepted_size_is_0xc0[ sizeof( nAsyncMapProcedures::tMoveAccepted ) == 0xc0 ? 1 : -1 ];

#endif
