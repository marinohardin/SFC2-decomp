//	WONAPI__AuthPubKeyBlock.h: the block of public keys the lobby service sends.
// Evidence:  class (RTTI: WONAPI::AuthPubKeyBlock; original file unknown)

#ifndef WONAPI__AuthPubKeyBlock_h
#define WONAPI__AuthPubKeyBlock_h 1

// HYPOTHESIS: the two bases are one class, seen as in WONAPI__AuthCertificate.h.
#ifdef WONAPI_AUTHPUBKEYBLOCK_READER	// MATCH-ONLY: for unsorted/fn_006D7000.cpp, which reads the keys into a list class of its own
#define WONAPI_AUTHPUBKEYBLOCK_BASE WONAPI::AuthBase
typedef fn_006d73f0_list fn_006d6ef0_list;
#else
#include <list>
#include "unsorted/WONAPI__AuthCertificate.h"
#include "unsorted/tElement_006d56b0.h"
#ifdef WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
#define WONAPI_AUTHPUBKEYBLOCK_BASE WONAPI::AuthBase
#else
#define WONAPI_AUTHPUBKEYBLOCK_BASE fn_006d68c0_base
#endif
typedef std::list< tElement_006d56b0 > fn_006d6ef0_list;
#endif

// Name from the exe's RTTI. HYPOTHESIS: fn_006d7690_owner is this class; the members between the
// counted pointer and the list are not known; its destructor is the compiler's own.
namespace WONAPI { class AuthPubKeyBlock : public WONAPI_AUTHPUBKEYBLOCK_BASE
	{
	public:
#ifdef WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
		AuthPubKeyBlock( const void* data, unsigned long size ) : AuthBase( data, size )
		{
			reinterpret_cast< fn_006d43f0_object* >( this )->fn_006d4340();
		}
		virtual ~AuthPubKeyBlock();	// 0x006d6ef0, the compiler's own
#elif defined( WONAPI_AUTHPUBKEYBLOCK_READER )
		virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );	// slot 1
#else
		char field_c[ 0x1c - 0xc ];
#endif
		fn_006d6ef0_list field_1c;
		unsigned short field_28;	// HYPOTHESIS: the number the keys go by, from 0x006d86d0
	};
}

#endif	// WONAPI__AuthPubKeyBlock_h
