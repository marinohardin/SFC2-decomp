// Unit:      unsorted/fn_006EF000.cpp
// Functions: 0x006ef120 to 0x006efff0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#define FN_005DA180_STRING_DEFAULT_CONSTRUCTOR	// MATCH-ONLY: for 0x006ef120
#define FN_005DA180_STRING_FN_006EF000	// MATCH-ONLY: the string's constructors and destructor use _Tidy
#define FN_006EE3D0_RESULT_FN_006E3570	// MATCH-ONLY: the result made from a buffer's block
#define FN_006EF570_BLOCK_FN_006E3570	// MATCH-ONLY: the same for 0x006ef570
#define _STRING_	// MATCH-ONLY: keeps out the library's <string>, which declares basic_string again
#include "unsorted/fn_005da180_string.h"
namespace std { typedef basic_string<unsigned short> wstring; }
#include "unsorted/fn_006eed00_Object.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006eaa00_object.h"
#include "unsorted/fn_006eee00_owner.h"
#include "unsorted/fn_006ef120_object.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/fn_006eedf0_owner.h"
#include "unsorted/fn_006ef570_block.h"
#include "unsorted/fn_006f0280_object.h"
#include "unsorted/fn_006f0760_object.h"
#include "unsorted/fn_006d43f0_object.h"

int fn_006e4fe0( int a1 );	// defined in unsorted/fn_006E4000.cpp

// MATCH-ONLY: the block 0x006e3570 returns, the same counted pointer under another name, is written
// straight into the result: the hidden pointer to a returned object is passed as a first argument.
inline fn_006ee3d0_result::fn_006ee3d0_result( tObject_006e3240& buffer )
{
	typedef void (tObject_006e3240::*iBlock)( fn_006ee3d0_result* );
	typedef tRef_006e15b0 (tObject_006e3240::*iReturn)();
	iBlock block = reinterpret_cast< iBlock >( static_cast< iReturn >( &tObject_006e3240::FUN_006e3570 ) );
	( buffer.*block )( this );
}

// MATCH-ONLY: the same for the pointer 0x006ef570 returns.
inline WONAPI::SmartPtr< fn_006ef570_block >::SmartPtr( tObject_006e3240& buffer )
{
	typedef void (tObject_006e3240::*iBlock)( WONAPI::SmartPtr< fn_006ef570_block >* );
	typedef tRef_006e15b0 (tObject_006e3240::*iReturn)();
	iBlock block = reinterpret_cast< iBlock >( static_cast< iReturn >( &tObject_006e3240::FUN_006e3570 ) );
	( buffer.*block )( this );
}

extern WONAPI::BigInteger g_00c7f368;	// HYPOTHESIS: the number one

// MATCH-ONLY: the body of the library's _Tidy (0x005da20a): the original expands it in some places and
// calls it in others. A template, not a specialization: VC6 then compiles it after the functions
// below, and keeps the unwind states around its calls, as the original does.
template< class C, class Tr, class A > inline void std::basic_string< C, Tr, A >::_Tidy( bool _Built )
{
	if ( !_Built || _Ptr == 0 )
		;
	else if ( _Refcnt( _Ptr ) != 0 )
		--_Refcnt( _Ptr );
	else
		_Al.deallocate( _Ptr - 1, _Res + 2 );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// Encrypts bytes in blocks three shorter than the modulus, each padded in front and with its count
// behind. The result holds the number of blocks and, for each, the pair of numbers, in as many bytes
// as the modulus has; it is empty when no key is set or a block cannot be encrypted.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names, and so are
// this class, fn_006eee00_owner and fn_006eed00_Object; the casts call the members where they are
// claimed.
// HYPOTHESIS: not exact by one reference only, as 0x006d85d0: the instructions are the original's, but
// the scorer knows the callee 0x006e33f0 under a library's name as well as under the claimed one.
// FUNCTION: STARFLEETOP 0x006ef120
fn_006ee3d0_result fn_006ef120_object::fn_006ef120( const unsigned char* data, int size )
{
	fn_006eed00_Object* self = reinterpret_cast< fn_006eed00_Object* >( this );
	if ( !reinterpret_cast< fn_006eee00_owner* >( this )->fn_006eee00() )
		return 0;

	int blockSize = self->m_0x19c - 3;
	int blocks = size / blockSize;
	if ( size % blockSize != 0 )
		blocks++;

	WONAPI::WriteBuffer buffer( 0 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3320( blocks * self->m_0x19c * 2 + 4 );
	int pos = 0;
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3430( blocks );
	while ( pos < size )
	{
		int count = blockSize;
		if ( size - pos < count )
			count = size - pos;

		std::basic_string<char> block( self->m_0x19c - 1, 0 );
		int from = pos;
		int i;
		for ( i = self->m_0x19c - count - 2; i < self->m_0x19c - 2; i++, from++ )
			block.fn_006dc010_at( i ) = data[from];
		block.fn_006dc010_at( self->m_0x19c - 2 ) = (char)count;

		WONAPI::BigInteger result[2];
		if ( !self->fn_006efe20( WONAPI::BigInteger( reinterpret_cast< const fn_006eaa30_string& >( block ) ), result ) )
			return 0;

		std::basic_string<char> first;
		std::basic_string<char> second;
		reinterpret_cast< fn_006eaa00_object& >( result[0] ).fn_006ead60( reinterpret_cast< fn_006eaa30_string& >( first ) );
		reinterpret_cast< fn_006eaa00_object& >( result[1] ).fn_006ead60( reinterpret_cast< fn_006eaa30_string& >( second ) );

		if ( first.size() == self->m_0x19c )
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( first.c_str(), first.size() );
		else if ( first.size() > self->m_0x19c )
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( first.c_str() + ( first.size() - self->m_0x19c ), self->m_0x19c );
		else
		{
			for ( i = first.size(); i < self->m_0x19c; i++ )
				reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 0 );
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( first.c_str(), first.size() );
		}

		if ( second.size() == self->m_0x19c )
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( second.c_str(), second.size() );
		else if ( second.size() > self->m_0x19c )
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( second.c_str() + ( second.size() - self->m_0x19c ), self->m_0x19c );
		else
		{
			for ( i = second.size(); i < self->m_0x19c; i++ )
				reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 0 );
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( second.c_str(), second.size() );
		}

		pos += count;
	}

	return reinterpret_cast< tObject_006e3240& >( buffer );
}

// Decrypts what 0x006ef120 makes: the number of blocks and a pair of numbers for each. The bytes of a
// block stand in front of their count, which is its last byte. The result is empty when no private key
// is set, when bytes are missing or when a block cannot be decrypted.
// HYPOTHESIS: this class and fn_006eed00_Object are one class under two names, as above.
// FUNCTION: STARFLEETOP 0x006ef570
WONAPI::SmartPtr< fn_006ef570_block > fn_006eedf0_owner::fn_006ef570( const void* data, int size )
{
	fn_006eed00_Object* self = reinterpret_cast< fn_006eed00_Object* >( this );
	if ( !fn_006eedf0() )
		return 0;

	if ( size < 4 )
		return 0;

	int blocks = *(const int*)data;
	blocks = fn_006e4fe0( blocks );
	int pos = 4;
	if ( size - 4 < blocks * self->m_0x19c * 2 - 4 )
		return 0;

	std::basic_string<char> first( self->m_0x19c, 0 );
	std::basic_string<char> second( self->m_0x19c, 0 );
	WONAPI::WriteBuffer buffer( 0 );
	WONAPI::BigInteger firstNumber;
	WONAPI::BigInteger secondNumber;
	WONAPI::BigInteger result;
	for ( int i = 0; i < blocks; i++ )
	{
		first._AssignCalls( (const char*)data + pos, self->m_0x19c );
		pos += self->m_0x19c;
		second._AssignCalls( (const char*)data + pos, self->m_0x19c );
		pos += self->m_0x19c;

		reinterpret_cast< fn_006eaa00_object& >( firstNumber ).fn_006eaf60( reinterpret_cast< const fn_006eaa30_string& >( first ) );
		reinterpret_cast< fn_006eaa00_object& >( secondNumber ).fn_006eaf60( reinterpret_cast< const fn_006eaa30_string& >( second ) );
		if ( !self->fn_006efff0( firstNumber, secondNumber, result ) )
			return 0;

		std::basic_string<char> block;
		reinterpret_cast< fn_006eaa00_object& >( result ).fn_006ead60( reinterpret_cast< fn_006eaa30_string& >( block ) );
		if ( block.size() == 0 )
			return 0;
		int count = (unsigned char)block.fn_006dc010_at( block.size() - 1 );
		if ( count > self->m_0x19c - 3 )
			return 0;
		reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( block.c_str() + block.size() - count - 1, count );
	}

	return reinterpret_cast< tObject_006e3240& >( buffer );
}

// Reads a number from the bytes of a digest, no longer than m_0xf8: what is over is shifted out.
// FUNCTION: STARFLEETOP 0x006ef9c0
bool fn_006eed00_Object::fn_006ef9c0( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value )
{
	const WONAPI::BigInteger& order = m_0xf8;
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	if ( (unsigned int)( size * 8 ) < order.fn_006ed100() )
	{
		if ( !reader.fn_006f0520( size, value ) )
			return false;
	}
	else
	{
		if ( !reader.fn_006f0520( order.fn_006ea9e0(), value ) )
			return false;
		value.fn_006ed020( value.fn_006ed3c0( order.fn_006ea9e0() * 8 - order.fn_006ed100() + 1 ) );
	}
	return true;
}

// Verifies the signature of a block of bytes: two numbers, each as long as m_0xf8, of its MD5 digest.
// HYPOTHESIS: this class and fn_006eed00_Object are one class under two names, as above.
// FUNCTION: STARFLEETOP 0x006efb00
bool fn_006efb00_object::fn_006efb00( char* begin, unsigned int used, char* current, unsigned int left )
{
	fn_006eed00_Object* self = reinterpret_cast< fn_006eed00_Object* >( this );
	if ( !reinterpret_cast< fn_006eee00_owner* >( this )->fn_006eee00() )
		return false;

	if ( left != self->m_0xf8.fn_006ea9e0() * 2 )
		return false;

	fn_006f0760_object digest;
	digest.fn_006f0bf0( begin, used );
	std::basic_string<char> hash = digest.fn_006f07e0();
	WONAPI::BigInteger value;
	if ( !self->fn_006ef9c0( reinterpret_cast< const std::basic_string<unsigned char>& >( hash ), value ) )
		return false;

	std::basic_string<char> first( std::basic_string<char>::_assignInside, self->m_0xf8.fn_006ea9e0(), 0 );
	std::basic_string<char> second( self->m_0xf8.fn_006ea9e0(), 0 );
	first._AssignCopy( current, first.size() );
	second._AssignCopyEos( current + first.size(), second.size() );
	WONAPI::BigInteger r( reinterpret_cast< const fn_006eaa30_string& >( first ) );
	WONAPI::BigInteger s( reinterpret_cast< const fn_006eaa30_string& >( second ) );
	return self->fn_006f00d0( value, r, s );
}

// Encrypts a number with a random exponent that has no factor in common with m_0xd8 - 1; the
// result is a pair of numbers.
// FUNCTION: STARFLEETOP 0x006efe20
bool fn_006eed00_Object::fn_006efe20( const WONAPI::BigInteger& value, WONAPI::BigInteger* result )
{
	try
	{
		WONAPI::BigInteger order = m_0xd8.fn_006ed320( g_00c7f368 );
		WONAPI::BigInteger exponent;
		do
		{
			exponent.fn_006ed020( WONAPI::BigInteger( m_0xd8.fn_006ed100() - 1, m_0x00 ) );
			if ( !exponent.fn_006ed040( 0 ) )
				exponent.fn_006ed020( exponent.fn_006ed060( 0 ) );
		}
		while ( !exponent.fn_006ed080( order ).fn_006ed3e0( g_00c7f368 ) );

		result[0].fn_006ed020( m_0x118.fn_006ed110( exponent, m_0xd8, m_0x178, m_0x198 ) );
		result[1].fn_006ed020( m_0x138.fn_006ed110( exponent, m_0xd8, m_0x178, m_0x198 ).fn_006ed480( value, m_0xd8, m_0x178, m_0x198 ) );
		return true;
	}
	catch ( ... )
	{
		return false;
	}
}

// Decrypts the pair of numbers 0x006efe20 makes, with the private exponent m_0x158.
// FUNCTION: STARFLEETOP 0x006efff0
bool fn_006eed00_Object::fn_006efff0( const WONAPI::BigInteger& first, const WONAPI::BigInteger& second, WONAPI::BigInteger& result )
{
	try
	{
		result.fn_006ed020( second.fn_006ed480( first.fn_006ed110( m_0x158, m_0xd8, m_0x178, m_0x198 ).fn_006ed1a0( m_0xd8 ), m_0xd8, m_0x178, m_0x198 ) );
		return true;
	}
	catch ( ... )
	{
		return false;
	}
}
// TEMP-BEGIN
struct VV : fn_006eed00_Object
{
	bool va( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value );
	bool vb( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value );
	bool vc( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value );
	bool vd( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value );
	bool ve( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value );
	bool w1( char* begin, unsigned int used, char* current, unsigned int left );
	bool w2( char* begin, unsigned int used, char* current, unsigned int left );
	bool w3( char* begin, unsigned int used, char* current, unsigned int left );
};
#define TAIL( Q, S ) \
	if ( (unsigned int)( S * 8 ) < Q.fn_006ed100() ) \
	{ \
		if ( !reader.fn_006f0520( S, value ) ) \
			return false; \
	} \
	else \
	{ \
		if ( !reader.fn_006f0520( Q.fn_006ea9e0(), value ) ) \
			return false; \
		value.fn_006ed020( value.fn_006ed3c0( Q.fn_006ea9e0() * 8 - Q.fn_006ed100() + 1 ) ); \
	} \
	return true;
bool VV::va( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	unsigned int size = data.size();
	TAIL( m_0xf8, size )
}
bool VV::vb( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value )
{
	const WONAPI::BigInteger& order = m_0xf8;
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	TAIL( order, size )
}
bool VV::vc( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	if ( (unsigned int)( size * 8 ) < m_0xf8.fn_006ed100() )
	{
		if ( reader.fn_006f0520( size, value ) )
			return true;
	}
	else if ( reader.fn_006f0520( m_0xf8.fn_006ea9e0(), value ) )
	{
		short shift = m_0xf8.fn_006ea9e0() * 8 - m_0xf8.fn_006ed100() + 1;
		value.fn_006ed020( value.fn_006ed3c0( shift ) );
		return true;
	}
	return false;
}
inline bool vread( fn_006f0280_object& reader, int size, const WONAPI::BigInteger& order, WONAPI::BigInteger& value )
{
	TAIL( order, size )
}
bool VV::vd( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	if ( !vread( reader, data.size(), m_0xf8, value ) )
		return false;
	return true;
}
bool VV::ve( const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	if ( (unsigned int)( size * 8 ) < m_0xf8.fn_006ed100() )
	{
		if ( !reader.fn_006f0520( size, value ) )
			return false;
	}
	else
	{
		if ( !reader.fn_006f0520( m_0xf8.fn_006ea9e0(), value ) )
			return false;
		int bits = m_0xf8.fn_006ea9e0() * 8;
		bits -= m_0xf8.fn_006ed100();
		value.fn_006ed020( value.fn_006ed3c0( bits + 1 ) );
	}
	return true;
}
#define HEAD( T ) \
	fn_006eed00_Object* self = this; \
	if ( !reinterpret_cast< fn_006eee00_owner* >( this )->fn_006eee00() ) \
		return false; \
	if ( left != self->m_0xf8.fn_006ea9e0() * 2 ) \
		return false; \
	fn_006f0760_object digest; \
	digest.fn_006f0bf0( begin, used ); \
	std::basic_string<char> hash = digest.fn_006f07e0(); \
	WONAPI::BigInteger value; \
	if ( !self->fn_006ef9c0( reinterpret_cast< const std::basic_string<unsigned char>& >( hash ), value ) ) \
		return false; \
	std::basic_string<char> first( (std::basic_string<char>::T*)0, self->m_0xf8.fn_006ea9e0(), 0 ); \
	std::basic_string<char> second( self->m_0xf8.fn_006ea9e0(), 0 ); \
	first._AssignCopy( current, first.size() ); \
	second._AssignCopyEos( current + first.size(), second.size() );
inline bool wver( fn_006eed00_Object* self, const WONAPI::BigInteger& value, const std::basic_string<char>& first, const std::basic_string<char>& second )
{
	WONAPI::BigInteger r( reinterpret_cast< const fn_006eaa30_string& >( first ) );
	WONAPI::BigInteger s( reinterpret_cast< const fn_006eaa30_string& >( second ) );
	return self->fn_006f00d0( value, r, s );
}
bool VV::w1( char* begin, unsigned int used, char* current, unsigned int left )
{
	HEAD( _T1 )
	return wver( self, value, first, second );
}
bool VV::w2( char* begin, unsigned int used, char* current, unsigned int left )
{
	HEAD( _T2 )
	bool ok;
	{
		WONAPI::BigInteger a( reinterpret_cast< const fn_006eaa30_string& >( first ) );
		WONAPI::BigInteger b( reinterpret_cast< const fn_006eaa30_string& >( second ) );
		ok = self->fn_006f00d0( value, a, b );
	}
	return ok;
}
bool VV::w3( char* begin, unsigned int used, char* current, unsigned int left )
{
	HEAD( _T3 )
	WONAPI::BigInteger y( reinterpret_cast< const fn_006eaa30_string& >( first ) );
	WONAPI::BigInteger x( reinterpret_cast< const fn_006eaa30_string& >( second ) );
	return self->fn_006f00d0( value, y, x );
}
struct VX : fn_006eed00_Object
{
	bool x1( char* begin, unsigned int used, char* current, unsigned int left );
	bool x2( char* begin, unsigned int used, char* current, unsigned int left );
	bool x3( char* begin, unsigned int used, char* current, unsigned int left );
	bool x4( char* begin, unsigned int used, char* current, unsigned int left );
	bool x5( char* begin, unsigned int used, char* current, unsigned int left );
	bool x6( char* begin, unsigned int used, char* current, unsigned int left );
	bool x7( char* begin, unsigned int used, char* current, unsigned int left );
	bool x8( char* begin, unsigned int used, char* current, unsigned int left );
	bool x9( char* begin, unsigned int used, char* current, unsigned int left );
};
#define XV( F, T ) \
bool VX::F( char* begin, unsigned int used, char* current, unsigned int left ) \
{ \
	HEAD( T ) \
	return wver( self, value, first, second ); \
}
XV( x1, _V1 )
XV( x2, _V2 )
XV( x3, _V3 )
XV( x4, _V4 )
XV( x5, _V5 )
XV( x6, _V6 )
XV( x7, _V7 )
XV( x8, _V8 )
XV( x9, _V9 )
#define DV const std::basic_string<unsigned char>& data, WONAPI::BigInteger& value
struct VY : fn_006eed00_Object
{
	int qb() const { return m_0xf8.fn_006ed100(); }
	int qn() const { return m_0xf8.fn_006ea9e0(); }
	const WONAPI::BigInteger& q() const { return m_0xf8; }
	bool ya( DV );
	bool yb( DV );
	bool yc( DV );
	bool yd( DV );
	bool ye( DV );
	bool yf( DV );
	bool yg( DV );
	bool yh( DV );
};
bool VY::ya( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	unsigned int bits = m_0xf8.fn_006ed100();
	if ( size * 8 < bits )
	{
		if ( !reader.fn_006f0520( size, value ) )
			return false;
	}
	else
	{
		if ( !reader.fn_006f0520( m_0xf8.fn_006ea9e0(), value ) )
			return false;
		value.fn_006ed020( value.fn_006ed3c0( m_0xf8.fn_006ea9e0() * 8 - m_0xf8.fn_006ed100() + 1 ) );
	}
	return true;
}
bool VY::yb( DV )
{
	VY* self = this;
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	TAIL( self->m_0xf8, size )
}
bool VY::yc( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	if ( (unsigned int)( size * 8 ) < qb() )
	{
		if ( !reader.fn_006f0520( size, value ) )
			return false;
	}
	else
	{
		if ( !reader.fn_006f0520( qn(), value ) )
			return false;
		value.fn_006ed020( value.fn_006ed3c0( qn() * 8 - qb() + 1 ) );
	}
	return true;
}
bool VY::yd( DV )
{
	const WONAPI::BigInteger* order = (const WONAPI::BigInteger*)this;
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	order = (const WONAPI::BigInteger*)( (const char*)order + 0xf8 );
	TAIL( (*order), size )
}
bool VY::ye( DV )
{
	const unsigned char* bytes = data.c_str();
	int size = data.size();
	fn_006f0280_object reader( bytes, size, false );
	size = data.size();
	TAIL( m_0xf8, size )
}
bool VY::yf( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	if ( (unsigned int)( size * 8 ) >= m_0xf8.fn_006ed100() )
	{
		int count = m_0xf8.fn_006ea9e0();
		if ( !reader.fn_006f0520( count, value ) )
			return false;
		int shift = m_0xf8.fn_006ea9e0() * 8 - m_0xf8.fn_006ed100() + 1;
		value.fn_006ed020( value.fn_006ed3c0( shift ) );
	}
	else if ( !reader.fn_006f0520( size, value ) )
		return false;
	return true;
}
bool VY::yg( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	if ( (unsigned int)( size * 8 ) < q().fn_006ed100() )
	{
		if ( !reader.fn_006f0520( size, value ) )
			return false;
	}
	else
	{
		const WONAPI::BigInteger& order = q();
		if ( !reader.fn_006f0520( order.fn_006ea9e0(), value ) )
			return false;
		value.fn_006ed020( value.fn_006ed3c0( order.fn_006ea9e0() * 8 - order.fn_006ed100() + 1 ) );
	}
	return true;
}
bool VY::yh( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	unsigned int bits = data.size() * 8;
	if ( bits < m_0xf8.fn_006ed100() )
	{
		if ( !reader.fn_006f0520( data.size(), value ) )
			return false;
	}
	else
	{
		if ( !reader.fn_006f0520( m_0xf8.fn_006ea9e0(), value ) )
			return false;
		value.fn_006ed020( value.fn_006ed3c0( m_0xf8.fn_006ea9e0() * 8 - m_0xf8.fn_006ed100() + 1 ) );
	}
	return true;
}
#undef XV
#define XV( F, T ) \
struct F##S : fn_006eed00_Object { bool F( char* begin, unsigned int used, char* current, unsigned int left ); }; \
bool F##S::F( char* begin, unsigned int used, char* current, unsigned int left ) \
{ \
	HEAD( T ) \
	return wver( self, value, first, second ); \
}
XV( zw1, _W1 )
XV( zw2, _W2 )
XV( zw3, _W3 )
XV( zw4, _W4 )
#define TAIL2( B, S ) \
	if ( B < m_0xf8.fn_006ed100() ) \
	{ \
		if ( !reader.fn_006f0520( S, value ) ) \
			return false; \
	} \
	else \
	{ \
		if ( !reader.fn_006f0520( m_0xf8.fn_006ea9e0(), value ) ) \
			return false; \
		value.fn_006ed020( value.fn_006ed3c0( m_0xf8.fn_006ea9e0() * 8 - m_0xf8.fn_006ed100() + 1 ) ); \
	} \
	return true;
struct ZZ : fn_006eed00_Object
{
	bool za( DV );
	bool zb( DV );
	bool zc( DV );
	bool zd( DV );
	bool ze( DV );
	bool zf( DV );
};
bool ZZ::za( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	unsigned int bits = size * 8;
	TAIL2( bits, size )
}
bool ZZ::zb( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	unsigned int bits = data.size() * 8;
	int size = data.size();
	TAIL2( bits, size )
}
bool ZZ::zc( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	unsigned int bits = data.size() * 8;
	TAIL2( bits, bits / 8 )
}
bool ZZ::zd( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	TAIL2( data.size() * 8, data.size() )
}
bool ZZ::ze( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int bits = data.size() * 8;
	TAIL2( (unsigned int)bits, bits / 8 )
}
bool ZZ::zf( DV )
{
	fn_006f0280_object reader( data.c_str(), data.size(), false );
	int size = data.size();
	unsigned int bits = size * 8;
	int count = size;
	if ( bits >= m_0xf8.fn_006ed100() )
		count = m_0xf8.fn_006ea9e0();
	if ( !reader.fn_006f0520( count, value ) )
		return false;
	if ( bits >= m_0xf8.fn_006ed100() )
		value.fn_006ed020( value.fn_006ed3c0( m_0xf8.fn_006ea9e0() * 8 - m_0xf8.fn_006ed100() + 1 ) );
	return true;
}
// TEMP-END
