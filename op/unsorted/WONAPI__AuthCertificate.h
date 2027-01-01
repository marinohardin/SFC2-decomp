//	WONAPI__AuthCertificate.h: the certificates of the lobby service.
// Evidence:  class (RTTI: WONAPI::AuthCertificateBase, AuthCertificate, Auth2Certificate; original
// file unknown)

#ifndef WONAPI__AuthCertificate_h
#define WONAPI__AuthCertificate_h 1

#include <string>
#include "unsorted/fn_006d43f0_object.h"
#include "unsorted/fn_006dfe90_map.h"

// HYPOTHESIS: the second kind of map a certificate holds, by its size and the two empty objects its
// constructor takes; what it maps is not known. The first is fn_006dfe90_map.
class fn_006dbb40_map
{
public:
	struct tCompare {};
	struct tAllocator {};
	fn_006dbb40_map( const tCompare& compare = tCompare(), const tAllocator& allocator = tAllocator() );
	~fn_006dbb40_map();

	char m_00[ 0x14 ];
};

// MATCH-ONLY: unsorted/fn_006D6000.cpp sets this switch to see the members, from which the compiler
// makes the classes' destructors; the other units only call them.
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
#include "unsorted/WONAPI__BigInteger.h"
#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/fn_006dc2f0_Tree.h"
#include "unsorted/fn_006dc510_Tree.h"
#include "unsorted/fn_006dc150_tree.h"

// MATCH-ONLY: the library's ~_Tree for the three maps of the second certificate, written out on the
// range erase the original calls for each: two of them are claimed on classes derived from the trees.
class fn_006d6cf0_map1 : public fn_006dc150_tree
{
public:
	void destroy()
	{
		erase( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

class fn_006d6cf0_map2 : public fn_006dc2f0_Tree
{
public:
	void destroy()
	{
		fn_006dc2f0( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

class fn_006d6cf0_map3 : public fn_006dc510_Tree
{
public:
	void destroy()
	{
		fn_006dc510( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// MATCH-ONLY: the room of such a map, with that destructor in place of the library's.
template< class T > class fn_006d6cf0_holder
{
public:
	~fn_006d6cf0_holder() { reinterpret_cast< T* >( this )->destroy(); }

	char m_00[ 0x14 ];
};

// HYPOTHESIS: the counted pointer of fn_006d4b60_owner.h, whose release is the member 0x0046de63.
class fn_006d68c0_ref
{
public:
	fn_006d68c0_ref() : m_00( 0 ) {}
	~fn_006d68c0_ref()
	{
		if( m_00 )
			m_00->fn_0046de63();
	}

	fn_0046de63_Object* m_00;
};

// HYPOTHESIS: the three strings of the key below, a member or base of their own, by the unwind
// states of the destructors.
struct fn_006d6a10_strings
{
	std::string field_00;
	std::string field_10;
	char m_20[ 0xb8 - 0x20 ];
	std::string field_b8;
	char m_c8[ 0xd8 - 0xc8 ];
};

// HYPOTHESIS: the key the certificates and the peer data hold.
struct fn_006d6a10_key
{
	fn_006d6a10_strings field_00;
	WONAPI::BigInteger field_d8;
	WONAPI::BigInteger field_f8;
	WONAPI::BigInteger field_118;
	WONAPI::BigInteger field_138;
	WONAPI::BigInteger field_158;
	WONAPI::BigInteger field_178;
};

#define FN_006D68C0_ROOT : public WONAPI::RefCount
#else
#define FN_006D68C0_ROOT
#endif

// MATCH-ONLY: unsorted/fn_006D9000.cpp sets this switch for the constructor of the base, which calls
// the constructor of its own base, WONAPI::AuthBase (RTTI), and then that of the key.
#ifdef WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
#include "unsorted/fn_006eed00_Object.h"
#define WONAPI_AUTHBASE_DTOR_DECLARED
#include "unsorted/WONAPI__AuthBase.h"

// HYPOTHESIS: a second base, by the order of the constructor's stores: a pointer that starts empty and
// the key. Its name and the pointer's meaning are not known.
#pragma pack( push, 4 )	// MATCH-ONLY: the base starts at +0x1c, not on a boundary of eight
class fn_006d96e0_base
{
public:
	fn_006d96e0_base() : field_1c( 0 ) {}

	long field_1c;
	fn_006eed00_Object m_key;
};
#pragma pack( pop )
#endif

// HYPOTHESIS: a counted base of the certificate and the public key block with one counted pointer,
// by the unwind states of their destructors. The units that see no members have it empty, so their
// layout does not change.
class fn_006d68c0_base FN_006D68C0_ROOT
{
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
public:
	long field_4;	// HYPOTHESIS: the reference count
	fn_006d68c0_ref field_8;
#endif
};

// HYPOTHESIS: fn_006d43f0_object is this class; its members are claimed there, so the constructors
// below cast to it. The members' types and meaning are not known.
#ifdef WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
#define FN_006D96E0_BASES public WONAPI::AuthBase, public fn_006d96e0_base
#else
#define FN_006D96E0_BASES public fn_006d68c0_base
#endif

namespace WONAPI { class AuthCertificateBase : FN_006D96E0_BASES
	{
	public:
		AuthCertificateBase( const void* data, unsigned long size );	// 0x006d96e0
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
		AuthCertificateBase() {}	// MATCH-ONLY: emits the vftable
#else
		virtual ~AuthCertificateBase();
#endif
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );
		// HYPOTHESIS: the three parameters' types; the body reads none.
		virtual bool fn_006d6890( long first, long second, long third );

#ifdef WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
		// MATCH-ONLY: the key read as bytes, the name the other units' layout has for it.
		__declspec( property( get = fn_key_bytes ) ) char* field_20;
		char* fn_key_bytes() { return reinterpret_cast< char* >( &m_key ); }
#else
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
		char field_0c[ 0x18 - 0xc ];
#else
		char field_04[ 0x18 - 0x4 ];
#endif
		bool field_18;	// whether the certificate could be taken apart
		char field_19[ 0x1c - 0x19 ];
		unsigned long field_1c;	// HYPOTHESIS: the type
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
		fn_006d6a10_key field_20;
		char field_1b8[ 0x1c8 - 0x1b8 ];
#else
		char field_20[ 0x1c8 - 0x20 ];	// HYPOTHESIS: starts with the key 0x006ef120 runs
#endif
#endif
	};
}

namespace WONAPI { class AuthCertificate : public WONAPI::AuthCertificateBase
	{
	public:
		AuthCertificate( const void* data, unsigned long size ) :
			AuthCertificateBase( data, size ), field_1c8( 0 ), field_1cc( 0 )
		{
			reinterpret_cast< fn_006d43f0_object* >( this )->fn_006d4340();
		}
#ifndef WONAPI_AUTH_CERTIFICATE_MEMBERS
		virtual ~AuthCertificate();
#endif
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );
		virtual bool fn_006d4520( unsigned long first, unsigned long second, unsigned short value );

	private:
		unsigned long field_1c8;
		unsigned short field_1cc;
	};
}

namespace WONAPI { class Auth2Certificate : public WONAPI::AuthCertificateBase
	{
	public:
		Auth2Certificate( const void* data, unsigned long size ) : AuthCertificateBase( data, size )
		{
			reinterpret_cast< fn_006d43f0_object* >( this )->fn_006d4340();
		}
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
		Auth2Certificate() {}	// MATCH-ONLY: emits the vftable
#else
		virtual ~Auth2Certificate();	// 0x006d8bc0
#endif
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );
		virtual bool fn_006d48e0( unsigned long first, unsigned long second, unsigned short value );

	private:
#ifdef WONAPI_AUTH2CERTIFICATE_SECTIONS	// MATCH-ONLY: for the unit of 0x006d4560, which expands the first
		bool fn_readNumbers( fn_006e19b0_object& reader );
		// Declared only: that unit has the bodies of these two in its switch.
		void fn_readBlock( fn_006e19b0_object& reader );
		void fn_readText( fn_006e19b0_object& reader );
#endif

		std::wstring field_1c8;
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
		fn_006d6cf0_holder< fn_006d6cf0_map1 > field_1d8;
		fn_006d6cf0_holder< fn_006d6cf0_map2 > field_1ec;
		fn_006d6cf0_holder< fn_006d6cf0_map3 > field_200;
#else
		fn_006dfe90_map field_1d8;
		fn_006dbb40_map field_1ec;
		fn_006dfe90_map field_200;
#endif
		long field_214;
	};
}

#endif	// WONAPI__AuthCertificate_h
