//	WONAPI__AuthPubKeyBlock.h: the block of public keys the lobby service sends.
// Evidence:  class (RTTI: WONAPI::AuthPubKeyBlock; original file unknown)

#ifndef WONAPI__AuthPubKeyBlock_h
#define WONAPI__AuthPubKeyBlock_h 1

#include <list>
#include "unsorted/WONAPI__AuthCertificate.h"
#include "unsorted/tElement_006d56b0.h"

// HYPOTHESIS: the two bases are one class, seen as in WONAPI__AuthCertificate.h.
#ifdef WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
#define WONAPI_AUTHPUBKEYBLOCK_BASE WONAPI::AuthBase
#else
#define WONAPI_AUTHPUBKEYBLOCK_BASE fn_006d68c0_base
#endif

// Name from the exe's RTTI. HYPOTHESIS: the members between the counted pointer and the list are
// not known; its destructor is the compiler's own.
namespace WONAPI { class AuthPubKeyBlock : public WONAPI_AUTHPUBKEYBLOCK_BASE
	{
	public:
#ifdef WONAPI_AUTH_CERTIFICATE_CONSTRUCTOR
		AuthPubKeyBlock( const void* data, unsigned long size ) : AuthBase( data, size )
		{
			reinterpret_cast< fn_006d43f0_object* >( this )->fn_006d4340();
		}
		virtual ~AuthPubKeyBlock();	// 0x006d6ef0, the compiler's own
#else
		char field_c[ 0x1c - 0xc ];
#endif
		std::list< tElement_006d56b0 > field_1c;
		unsigned short field_28;	// HYPOTHESIS: the number the keys go by, from 0x006d86d0
	};
}

#endif	// WONAPI__AuthPubKeyBlock_h
