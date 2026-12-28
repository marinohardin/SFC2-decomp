// Unit:      unsorted/fn_006EF000.cpp
// Functions: 0x006ef120 to 0x006efff0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_BIGINTEGER_NOTHROW	// MATCH-ONLY: see the header
#define FN_006ED560_OBJECT_FN_005DA180_STRING	// MATCH-ONLY: the string members at 0x005da180 are called by their claimed names
#define FN_005DA180_STRING_DEFAULT_CONSTRUCTOR	// MATCH-ONLY: for 0x006ef120
#define FN_005DA180_STRING_FN_006EF000	// MATCH-ONLY: the string's constructors and destructor use _Tidy
#define FN_006EE3D0_RESULT_FN_006E3570	// MATCH-ONLY: the result made from a buffer's block
#define _STRING_	// MATCH-ONLY: keeps out the library's <string>, which declares basic_string again
#include "unsorted/fn_005da180_string.h"
namespace std { typedef basic_string<unsigned short> wstring; }
#include "unsorted/fn_006eed00_Object.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006eaa00_object.h"
#include "unsorted/fn_006eee00_owner.h"
#include "unsorted/fn_006ef120_object.h"
#include "unsorted/tObject_006e3240.h"

// MATCH-ONLY: the block 0x006e3570 returns, the same counted pointer under another name, is written
// straight into the result: the hidden pointer to a returned object is passed as a first argument.
inline fn_006ee3d0_result::fn_006ee3d0_result( tObject_006e3240& buffer )
{
	typedef void (tObject_006e3240::*iBlock)( fn_006ee3d0_result* );
	typedef tRef_006e15b0 (tObject_006e3240::*iReturn)();
	iBlock block = reinterpret_cast< iBlock >( static_cast< iReturn >( &tObject_006e3240::FUN_006e3570 ) );
	( buffer.*block )( this );
}

extern WONAPI::BigInteger g_00c7f368;	// HYPOTHESIS: the number one

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized so that VC6 compiles it here: the
// original expands it in some places and calls it in others.
template<> inline void std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Tidy( bool _Built )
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
