//	unsorted/nAsyncCharacterProcedures__tGetClientCharacter.h
//
//	Name from the exe's RTTI (.?AVtGetClientCharacter@nAsyncCharacterProcedures@@).

#if !defined( nAsyncCharacterProcedures__tGetClientCharacter_h )
#define nAsyncCharacterProcedures__tGetClientCharacter_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddItem.h"

namespace nAsyncCharacterProcedures
{

	class tGetClientCharacter : public nSwitch::tAsyncProcedure
	{
	public:
		// 0x00595b91
		tGetClientCharacter( void* relay, void* ctlr );
		virtual ~tGetClientCharacter();

		// HYPOTHESIS: the destructor shows only the members it destroys: a counted address at
		// +0x4c, the request at +0x50 and a tAddItem at +0x80. The words between are not known.
		int32u field_44;
		int32u field_48;
		tSmartPtr<tObject_005d3679> field_4c;
		nStoredProcedureArguments::tGetClientCharacterRequest field_50;
		int32u field_7c;
		tAddItem field_80;
		// HYPOTHESIS: 0x0059ad41 allocates 0x94 bytes; the destructor shows nothing here.
		int32u field_90;
	};

}

#endif
