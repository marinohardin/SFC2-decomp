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

// HYPOTHESIS: fn_006d43f0_object is this class; its members are claimed there, so the constructors
// below cast to it. The members' types and meaning are not known.
namespace WONAPI { class AuthCertificateBase
	{
	public:
		AuthCertificateBase( const void* data, unsigned long size );	// 0x006d96e0
		virtual ~AuthCertificateBase();
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );

		char field_04[ 0x18 - 0x4 ];
		bool field_18;	// whether the certificate could be taken apart
		char field_19[ 0x1c - 0x19 ];
			unsigned long field_1c;	// HYPOTHESIS: the type
		char field_20[ 0x1c8 - 0x20 ];	// HYPOTHESIS: starts with the key 0x006ef120 runs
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
		virtual ~AuthCertificate();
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
		virtual ~Auth2Certificate();	// 0x006d8bc0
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
		fn_006dfe90_map field_1d8;
		fn_006dbb40_map field_1ec;
		fn_006dfe90_map field_200;
		long field_214;
	};
}

#endif	// WONAPI__AuthCertificate_h
