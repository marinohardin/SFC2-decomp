//	WONAPI__HTTPGetOp.h: WONAPI::HTTPGetOp, shared by fn_006E5000.cpp and fn_006E7000.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__HTTPGetOp_h
#define WONAPI__HTTPGetOp_h 1

#include <string>
#include "unsorted/fn_006e5cf0_object.h"

#ifdef WONAPI_HTTPGETOP_MEMBERS
#include "unsorted/WONAPI__AsyncOpWithTracker.h"

// HYPOTHESIS: a counted pointer that starts empty; its destructor expands the release.
template< class T > class fn_006e5a30_ref
{
public:
	fn_006e5a30_ref() : mPtr( 0 ) {}
	~fn_006e5a30_ref()
	{
		if( mPtr )
			fn_006e5be0_release( reinterpret_cast< fn_006e0520_owner* >( mPtr ) );
	}

	T* mPtr;
};

// MATCH-ONLY: an empty std::string whose destructor calls _Tidy (0x005da20a): 0x006e5a30 expands it for
// the first three strings only, and VC6 otherwise expands it for the fourth too.
class fn_006e5a30_text
{
public:
	fn_006e5a30_text( const std::allocator< char >& allocator = std::allocator< char >() ) : m_allocator( allocator )
	{
		reinterpret_cast< std::string* >( this )->_TidyCalled( false );
	}
	~fn_006e5a30_text() { reinterpret_cast< std::string* >( this )->_TidyCalled( true ); }

private:
	std::allocator< char > m_allocator;
	char* m_ptr;
	unsigned int m_len, m_res;
};
#define WONAPI_HTTPGETOP_BASE WONAPI::AsyncOpWithTracker
#else
#define WONAPI_HTTPGETOP_BASE fn_006e5cf0_object
#endif

// Name from the exe's RTTI.
// HYPOTHESIS: fn_006e5cf0_object stands for the library's own class; the parameters' names.
// MATCH-ONLY: unsorted/fn_006E5000.cpp, the unit of the constructor and of the destructor the compiler
// makes, sees the real base and the members; fn_006e5cf0_object.h says what is known of them.
namespace WONAPI { class HTTPGetOp : public WONAPI_HTTPGETOP_BASE
	{
	public:
		HTTPGetOp( const std::string& host, std::string path );	// 0x006e58a0
#ifndef WONAPI_HTTPGETOP_MEMBERS
		virtual ~HTTPGetOp();	// 0x006e5a30
#endif
		bool fn_006e7460( fn_006e5cf0_object* op, int kind );	// HYPOTHESIS: a slot of the vftable, declared as a plain member
		void fn_006e7ae0();	// HYPOTHESIS: a slot of the vftable too
		void fn_006e7d40();

		// HYPOTHESIS: an inline setter: with a plain assignment 0x006e7910 differs in registers.
		void fn_set_a4( const std::string& text )
		{
			m_a4.assign( text, 0, std::string::npos );
		}
#ifdef WONAPI_HTTPGETOP_MEMBERS
		// The operation's member, called where it is claimed.
		int fn_006e07f0( int a1, int a2 )
		{
			return reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e07f0( a1, a2 );
		}

	private:
		fn_006e5a30_ref< fn_006d0110_owner > m_80;
		std::string m_84;
		std::string m_94;
		std::string m_a4;
		char m_b4[ 4 ];
		fn_006e5a30_text m_b8;
		unsigned short m_c8;
		fn_006e5a30_text m_cc;
		fn_006e5a30_text m_dc;
		long m_ec;
		long m_f0;
		long m_f4;
		fn_006e5a30_text m_f8;
		int m_108;
		fn_006e5a30_ref< fn_006e0520_owner > m_10c;
		int m_110;
		bool m_114;
		SmartPtr< WONAPI::AsyncOp > m_118;
		int m_11c;
		int m_120;
#endif
	};
}

#endif	// WONAPI__HTTPGetOp_h
