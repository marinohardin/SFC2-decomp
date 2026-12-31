//	WONAPI__AuthSession.h: the session two sides of the lobby service hold once they know each other.
// Evidence:  class (RTTI: WONAPI::AuthSession; original file unknown)

#ifndef WONAPI__AuthSession_h
#define WONAPI__AuthSession_h 1

#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_006ed560_object.h"

#ifdef WONAPI_AUTHSESSION_EMIT
// MATCH-ONLY: the two strings of the keyed object as the session's constructor copies them: _Tidy is
// called for the first and expanded for the second. The destructor (0x006d79d0) expands both.
template< bool tnCallTidy > class fn_006d7740_string
{
public:
	fn_006d7740_string( const fn_006d7740_string& other ) : m00( other.m00 )
	{
		if( tnCallTidy )
			reinterpret_cast< std::string* >( this )->_TidyEmpty();
		else
			m04 = 0, m08 = 0, m0c = 0;
		reinterpret_cast< std::string* >( this )->fn_006dbde0( reinterpret_cast< const std::string& >( other ), 0, (unsigned int)-1 );
	}
	~fn_006d7740_string()
	{
		typedef std::basic_string<unsigned char> tBytes;
		reinterpret_cast< tBytes* >( this )->tBytes::~tBytes();
	}

private:
	char m00;	// the allocator
	unsigned char* m04;
	unsigned int m08;
	unsigned int m0c;
};

// MATCH-ONLY: fn_006ed560_object under a name of its own, member by member, with those strings; the
// copy constructor is the compiler's.
class fn_006d7740_key
{
private:
	unsigned long m0000[ 256 ];
	unsigned long m0400[ 256 ];
	unsigned long m0800[ 256 ];
	unsigned long m0c00[ 256 ];
	unsigned long m1000[ 18 ];
	fn_006d7740_string< true > m1048;
	fn_006d7740_string< false > m1058;
	long m1068;
	long m106c;
	long m1070;
	long m1074;
	long m1078;
	long m107c;
	long m1080;
	long m1084;
	long m1088;
	long m108c;
	long m1090;
	long m1094;
	long m1098;
	long m109c;
	long m10a0;
	long m10a4;
	long m10a8;
	long m10ac;
	bool m10b0;
};
#endif

// HYPOTHESIS: fn_006d7a50_owner of fn_006D7000.cpp is this class: its members, and its size of
// 0x10cc bytes, are the ones the constructor's arguments fill. The base is the counted object.
namespace WONAPI { class AuthSession : public fn_0046de63_Object
	{
	public:
		// HYPOTHESIS: the parameters' names: the kind, the session's number, its keyed object and
		// the size of the length in front of a message.
		AuthSession( int kind, unsigned short id, fn_006ed560_object key, unsigned char lengthSize );	// 0x006d7740
		// No destructor is declared: the original's (0x006d79d0) is the compiler's own.

	private:
#ifdef WONAPI_AUTHSESSION_EMIT	// MATCH-ONLY: for the unit that defines the constructor
		int field_08;	// HYPOTHESIS: the members' meaning, as in fn_006d7a50_owner
		unsigned char field_0c;
		unsigned short field_0e;
		unsigned short field_10;
		unsigned short field_12;
		fn_006d7740_key field_14;
		long field_10c8;	// when it was last used
#else
		char field_08[ 0x105c - 0x8 ];
			// HYPOTHESIS: the two strings of the keyed object at +0x14, which the destructor releases
			// here; they are declared by themselves so that the class's destructor expands them.
			std::basic_string<unsigned char> field_105c;
			std::basic_string<unsigned char> field_106c;
			char field_107c[ 0x10cc - 0x107c ];
#endif
	};
}

#endif	// WONAPI__AuthSession_h
