//	WONAPI__AuthBase.h: the base of the certificates and key blocks of the lobby service.
// Evidence:  class (RTTI: WONAPI::AuthBase; original file unknown)

#ifndef WONAPI__AuthBase_h
#define WONAPI__AuthBase_h 1

#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/fn_006d4b60_owner.h"

// Name from the exe's RTTI; its destructor is the compiler's own.
// HYPOTHESIS: the block of bytes at +8 is held by a counted pointer; the members' types.
namespace WONAPI { class AuthBase : public WONAPI::RefCount
	{
	public:
		AuthBase( const void* data, unsigned long size );	// 0x006d41f0
#ifdef WONAPI_AUTHBASE_DTOR_DECLARED	// MATCH-ONLY: for the unit that calls the compiler's destructor
		virtual ~AuthBase();
#endif
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );	// slot 1

		fn_006d4b60_ref< fn_0046de63_Object > field_08;
		unsigned short field_0c;
		unsigned short field_0e;
		unsigned long field_10;
		unsigned long field_14;
		bool field_18;	// whether the block could be taken apart
	};
}

#endif	// WONAPI__AuthBase_h
