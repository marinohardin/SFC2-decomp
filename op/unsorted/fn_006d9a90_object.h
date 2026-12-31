//	fn_006d9a90_object.h: the object of fn_006D9000.cpp and fn_006DA000.cpp that sets up a session.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d9a90_object_h
#define fn_006d9a90_object_h 1

#include "unsorted/fn_006d7360_owner.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/fn_006e7f40_object.h"
#include "unsorted/fn_006ed560_object.h"

namespace WONAPI { class AuthCertificateBase; }
namespace WONAPI { class AuthSession; }

// HYPOTHESIS: a counted pointer that starts empty; only its destructor makes the frame.
class fn_006d9a90_ref
{
public:
	fn_006d9a90_ref() : m00( 0 ) {}
	~fn_006d9a90_ref();
	// HYPOTHESIS: field_00 below points at the class of 0x006d7360, by its member at +0x18 and the
	// function next to that one; field_2174 at a certificate and field_2178 at a session.
	fn_006d7360_owner* operator->() const { return static_cast< fn_006d7360_owner* >( m00 ); }
	WONAPI::AuthCertificateBase* certificate() const { return static_cast< WONAPI::AuthCertificateBase* >( m00 ); }
	fn_006d9a90_ref& operator=( WONAPI::AuthCertificateBase* object )
	{
		reinterpret_cast< fn_006e7f40_object* >( this )->fn_006e7f40( object );
		return *this;
	}

	void* m00;
};

class tRef_006e15b0;

#ifdef FN_006D9A90_OBJECT_EXPANDED_KEYS
#include "unsorted/fn_006d9a90_keyed.h"
#endif

// HYPOTHESIS: an object with two of the keyed objects; its name and the members' are unknown.
class fn_006d9a90_object
{
public:
	fn_006d9a90_object();
	~fn_006d9a90_object();
	void fn_006d9b10();
	int fn_006d9b20( fn_006e19b0_object& reader, tRef_006e15b0& param_2 );
	int fn_006d9e60( tRef_006e15b0& message );
	int fn_006da080( fn_006e19b0_object& reader );
	tRef_006e15b0 fn_006da560( fn_006d7360_owner* owner, int kind, unsigned char lengthSize );
	int fn_006da6f0( const void* data, long size, tRef_006e15b0& message );

	fn_006d9a90_ref field_00;
	int field_04;	// HYPOTHESIS: the kind of the session: 1 has a number, 3 needs no session object
#ifdef FN_006D9A90_OBJECT_EXPANDED_KEYS
	fn_006d9a90_keyed field_08;
	fn_006d9a90_keyed field_10bc;
#else
	fn_006ed560_object field_08;
	fn_006ed560_object field_10bc;
#endif
	unsigned char field_2170;	// the size of the length in front of a message
	bool field_2171;
	fn_006d9a90_ref field_2174;
	fn_006d9a90_ref field_2178;
	int field_217c;	// HYPOTHESIS: the step the object is at
};

#endif	// fn_006d9a90_object_h
