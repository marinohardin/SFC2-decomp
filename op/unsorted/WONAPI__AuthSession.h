//	WONAPI__AuthSession.h: the session two sides of the lobby service hold once they know each other.
// Evidence:  class (RTTI: WONAPI::AuthSession; original file unknown)

#ifndef WONAPI__AuthSession_h
#define WONAPI__AuthSession_h 1

#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_006ed560_object.h"

// HYPOTHESIS: fn_006d7a50_owner of fn_006D7000.cpp is this class: its members, and its size of
// 0x10cc bytes, are the ones the constructor's arguments fill. The base is the counted object.
namespace WONAPI { class AuthSession : public fn_0046de63_Object
	{
	public:
		// HYPOTHESIS: the parameters' names: the kind, the session's number, its keyed object and
		// the size of the length in front of a message.
		AuthSession( int kind, unsigned short id, fn_006ed560_object key, unsigned char lengthSize );	// 0x006d7740
#ifdef WONAPI_AUTHSESSION_EMIT	// MATCH-ONLY: for the unit that emits the compiler's destructor
		AuthSession() {}
#endif
		// No destructor is declared: the original's (0x006d79d0) is the compiler's own.

	private:
		char field_08[ 0x105c - 0x8 ];
			// HYPOTHESIS: the two strings of the keyed object at +0x14, which the destructor releases
			// here; they are declared by themselves so that the class's destructor expands them.
			std::basic_string<unsigned char> field_105c;
			std::basic_string<unsigned char> field_106c;
			char field_107c[ 0x10cc - 0x107c ];
	};
}

#endif	// WONAPI__AuthSession_h
