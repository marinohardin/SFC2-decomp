// Unit:      unsorted/fn_005F745F.cpp
// Functions: 0x005f745f to 0x005f7fd4, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
#include <string>
#include "Common/Thread/Optex.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only, and its out-of-line copy (0x004297fa) is
// claimed in tClientCharacter.cpp. The original sets no unwind state before the guard's release, so
// the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// The object at 0x005f745f, its queues and their values are declared in this header; empty lines
// keep the line numbers.
#include "unsorted/fn_005f745f_object.h"

































// HYPOTHESIS: a position in fn_005f77c6_object: an index and the owner; 0x005f77a7 builds one
// past the last entry and steps it back, 0x005f7c17 reads the entry it points at.
class fn_005f7c17_iterator
{
public:
	fn_005f7c17_iterator( int index, fn_005f77c6_object* owner )
		: fIndex( index ), fOwner( owner )
	{
	}
	fn_005f7c17_iterator& operator-=( int n )
	{
		fIndex -= n;
		return *this;
	}
	fn_005f7c17_iterator operator-( int n ) const
	{
		fn_005f7c17_iterator tmp = *this;
		return tmp -= n;
	}
	fn_005f74a6_entry& FUN_005f7c17();

	int fIndex;
	fn_005f77c6_object* fOwner;
};

class fn_005f7961_object;

#include "unsorted/fn_0055fe12_value.h"











// HYPOTHESIS: a position in fn_005f7961_object: an index and the owner; 0x005f7db6
// reads the value it points at.
class fn_005f7db6_iterator
{
public:
	fn_005f7db6_iterator( unsigned int index, fn_005f7961_object* owner )
		: fIndex( index ), fOwner( owner )
	{
	}
	fn_0055fe12_value& FUN_005f7db6();

	unsigned int fIndex;
	fn_005f7961_object* fOwner;
};
































class fn_005f7a6a_object;

#include "unsorted/c_0045dece_iterator.h"

// HYPOTHESIS: a position in fn_005f7a6a_object, as fn_005f7c17_iterator; 0x005f7efa reads the
// value it points at.
class fn_005f7efa_iterator
{
public:
	fn_005f7efa_iterator( int index, fn_005f7a6a_object* owner )
		: fIndex( index ), fOwner( owner )
	{
	}
	fn_005f7efa_iterator& operator-=( int n )
	{
		fIndex -= n;
		return *this;
	}
	fn_005f7efa_iterator operator-( int n ) const
	{
		fn_005f7efa_iterator tmp = *this;
		return tmp -= n;
	}
	// MATCH-ONLY: inline, so that 0x005f7a4b calls the one name 0x0045dd02 uses.
	fn_005f7a4b_value& FUN_005f7efa()
	{
		return *(fn_005f7a4b_value*) reinterpret_cast<c_0045dece_iterator*>( this )->fn_005f7efa();
	}

	int fIndex;
	fn_005f7a6a_object* fOwner;
};









































// FUNCTION: STARFLEETOP 0x005f745f
void fn_005f745f_object::FUN_005f745f( const fn_005f74a6_entry& value )
{
	tOptex::tGuard guard( &field_40 );

	field_04.FUN_005f77c6( value );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005f74a6
fn_005f74a6_entry fn_005f745f_object::FUN_005f74a6()
{
	tOptex::tGuard guard( &field_40 );

	fn_005f74a6_entry value( field_04.FUN_005f77a7() );
	field_04.FUN_005f7897();

	return value;
}

// HYPOTHESIS: the member-wise copy the compiler would generate, written out to be claimed.
// FUNCTION: STARFLEETOP 0x005f7526
fn_005f74a6_entry::fn_005f74a6_entry( const fn_005f74a6_entry& other )
	: field_00( other.field_00 ), field_10( other.field_10 ), field_14( other.field_14 )
{
}

// FUNCTION: STARFLEETOP 0x005f755c
void fn_005f745f_object::FUN_005f755c( const fn_0055fe12_value& value )
{
	tOptex::tGuard guard( &field_40 );

	field_18.FUN_005f7961( value );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005f75a3
fn_0055fe12_value fn_005f745f_object::FUN_005f75a3()
{
	tOptex::tGuard guard( &field_40 );

	fn_005f7db6_iterator front( field_18.field_0c, &field_18 );
	fn_0055fe12_value value( front.FUN_005f7db6() );
	field_18.FUN_005f7902();

	return value;
}

// HYPOTHESIS: the destructor the compiler would generate; the original has an out-of-line copy
// for the unwind of 0x005f75a3.
// MATCH-ONLY: the entries' destructor is the string's body (0x005f762d); 0x005f7897, 0x005f7902 and 0x005f7c4b call it by that name.
typedef std::string fn_005f762d_string;
inline fn_0055fe12_value::~fn_0055fe12_value()
{
}

// MATCH-ONLY: the library's string destructor, written out so that the claim has a line of its own;
// fn_emit_005f762d makes this unit emit it.
// FUNCTION: STARFLEETOP 0x005f762d
template<>
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::~basic_string()
{
	_Tidy( true );
}

// MATCH-ONLY: exists only to make this unit emit the destructor above out of line; not a function
// of the original.
#pragma inline_depth( 0 )
void fn_emit_005f762d( std::string *text )
{
	typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > basic_string_char;
	text->~basic_string_char();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x005f7635
void fn_005f745f_object::FUN_005f7635( int value )
{
	tOptex::tGuard guard( &field_40 );

	field_2c.FUN_005f7a6a( value );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005f767d
fn_005f7a4b_value fn_005f745f_object::FUN_005f767d()
{
	tOptex::tGuard guard( &field_40 );

	fn_005f7a4b_value value( field_2c.FUN_005f7a4b() );
	field_2c.FUN_005f7aeb();

	return value;
}

// FUNCTION: STARFLEETOP 0x005f76d5
bool fn_005f745f_object::FUN_005f76d5()
{
	field_40.Enter();
	bool empty = field_04.field_10 == 0;
	field_40.Leave();
	return empty;
}

// FUNCTION: STARFLEETOP 0x005f76f8
bool fn_005f745f_object::FUN_005f76f8()
{
	field_40.Enter();
	bool empty = field_18.field_10 == 0;
	field_40.Leave();
	return empty;
}

// FUNCTION: STARFLEETOP 0x005f771b
bool fn_005f745f_object::FUN_005f771b()
{
	field_40.Enter();
	bool empty = field_2c.field_10 == 0;
	field_40.Leave();
	return empty;
}

// HYPOTHESIS: builds an entry from a string and the two values at +0x10 and +0x14.
// FUNCTION: STARFLEETOP 0x005f773e
fn_005f74a6_entry::fn_005f74a6_entry( const std::string& value, int a, int b )
	: field_00( value ), field_10( a ), field_14( b )
{
}

// HYPOTHESIS: builds a value from a string and the value at +0x10.
// FUNCTION: STARFLEETOP 0x005f7776
fn_0055fe12_value::fn_0055fe12_value( const std::string& value, int a )
	: field_00( value ), field_10( a )
{
}

// FUNCTION: STARFLEETOP 0x005f77a7
fn_005f74a6_entry& fn_005f77c6_object::FUN_005f77a7()
{
	return (fn_005f7c17_iterator( field_10 + field_0c, this ) - 1).FUN_005f7c17();
}

// FUNCTION: STARFLEETOP 0x005f77c6
void fn_005f77c6_object::FUN_005f77c6( const fn_005f74a6_entry& value )
{
	if ( (field_0c + field_10) % 170 == 0 && field_08 <= (field_10 + 170) / 170 ) {
		FUN_005f7afe( 1 );
	}
	unsigned int off = field_0c + field_10;
	unsigned int block = off / 170;
	if ( field_08 <= block ) {
		block -= field_08;
	}
	if ( field_04[block] == 0 ) {
		field_04[block] = (fn_005f74a6_entry*) operator new( 170 * sizeof( fn_005f74a6_entry ) );
	}
	try {
		++field_10;
		fn_005f74a6_entry* p = field_04[block] + off % 170;
		new( p ) fn_005f74a6_entry( value );
	} catch ( ... ) {
		FUN_005f7897();
		throw;
	}
}

// FUNCTION: STARFLEETOP 0x005f7897
void fn_005f77c6_object::FUN_005f7897()
{
	if ( field_10 != 0 ) {
		unsigned int off = field_0c + field_10 - 1;
		unsigned int block = off / 170;
		if ( field_08 <= block ) {
			block -= field_08;
		}
		fn_005f74a6_entry* p = field_04[block] + off % 170;
		( (fn_005f762d_string*) p )->~fn_005f762d_string();
		if ( --field_10 == 0 ) {
			field_0c = 0;
		}
	}
}

// FUNCTION: STARFLEETOP 0x005f78e9
fn_005f77c6_object::~fn_005f77c6_object()
{
	while ( field_10 != 0 ) {
		FUN_005f7897();
	}
	FUN_005d97c1();
}

// FUNCTION: STARFLEETOP 0x005f7902
void fn_005f7961_object::FUN_005f7902()
{
	if ( field_10 != 0 ) {
		fn_0055fe12_value* p = field_04[field_0c / 204] + field_0c % 204;
		( (fn_005f762d_string*) p )->~fn_005f762d_string();
		if ( field_08 * 204 <= ++field_0c ) {
			field_0c = 0;
		}
		if ( --field_10 == 0 ) {
			field_0c = 0;
		}
	}
}

// FUNCTION: STARFLEETOP 0x005f7961
void fn_005f7961_object::FUN_005f7961( const fn_0055fe12_value& value )
{
	if ( (field_0c + field_10) % 204 == 0 && field_08 <= (field_10 + 204) / 204 ) {
		FUN_005f7c9d( 1 );
	}
	unsigned int off = field_0c + field_10;
	unsigned int block = off / 204;
	if ( field_08 <= block ) {
		block -= field_08;
	}
	if ( field_04[block] == 0 ) {
		field_04[block] = (fn_0055fe12_value*) operator new( 204 * sizeof( fn_0055fe12_value ) );
	}
	try {
		++field_10;
		fn_0055fe12_value* p = field_04[block] + off % 204;
		new( p ) fn_0055fe12_value( value );
	} catch ( ... ) {
		FUN_005f7c4b();
		throw;
	}
}

// FUNCTION: STARFLEETOP 0x005f7a32
fn_005f7961_object::~fn_005f7961_object()
{
	while ( field_10 != 0 ) {
		FUN_005f7c4b();
	}
	FUN_005d97c1();
}

// FUNCTION: STARFLEETOP 0x005f7a4b
fn_005f7a4b_value& fn_005f7a6a_object::FUN_005f7a4b()
{
	return (fn_005f7efa_iterator( field_10 + field_0c, this ) - 1).FUN_005f7efa();
}

// FUNCTION: STARFLEETOP 0x005f7a6a
void fn_005f7a6a_object::FUN_005f7a6a( const int& value )
{
	if ( (field_0c + field_10) % 1024 == 0 && field_08 <= (field_10 + 1024) / 1024 ) {
		FUN_005f7dea( 1 );
	}
	unsigned int off = field_0c + field_10;
	unsigned int block = off / 1024;
	if ( field_08 <= block ) {
		block -= field_08;
	}
	if ( field_04[block] == 0 ) {
		field_04[block] = (fn_005f7a4b_value*) operator new( 1024 * sizeof( fn_005f7a4b_value ) );
	}
	++field_10;
	int* p = (int*) ( field_04[block] + off % 1024 );
	new( p ) int( value );
}

// Unclaimed: 0x005f7aeb is called from 0x005d97a8 under another declaration; claimed again once the two are one.
void fn_005f7a6a_object::FUN_005f7aeb()
{
	if ( field_10 != 0 ) {
		if ( --field_10 == 0 ) {
			field_0c = 0;
		}
	}
}

// MATCH-ONLY: the library's uninitialized copy and fill, which the original inlined.
inline fn_005f74a6_entry** fn_005f7afe_copy( fn_005f74a6_entry** first, fn_005f74a6_entry** last, fn_005f74a6_entry** dest )
{
	for ( ; first != last; ++dest, ++first ) {
		*dest = *first;
	}
	return dest;
}

// MATCH-ONLY: as fn_005f7afe_copy.
inline void fn_005f7afe_fill( fn_005f74a6_entry** dest, unsigned int n, fn_005f74a6_entry* value )
{
	for ( ; 0 < n; --n, ++dest ) {
		*dest = value;
	}
}

#include "unsorted/fn_005d97a8_object.h"

// The library deque's pop at the back: the offset is reset when the last item goes.
// FUNCTION: STARFLEETOP 0x005f7aeb
void fn_005d97a8_object::fn_005f7aeb()
{
	if (m_size != 0)
	{
		if (--m_size == 0)
			m_0c = 0;
	}
}

// FUNCTION: STARFLEETOP 0x005f7afe
void fn_005f77c6_object::FUN_005f7afe( unsigned int count )
{
	if ( 0x101010 - field_08 < count ) {
		FUN_005f7f20();
	}
	unsigned int inc = field_08 / 2;
	if ( inc < 8 ) {
		inc = 8;
	}
	if ( count < inc && field_08 <= 0x101010 - inc ) {
		count = inc;
	}
	unsigned int boff = field_0c / 170;
	int bytes = ( field_08 + count ) * sizeof( fn_005f74a6_entry* );
	if ( bytes < 0 ) {
		bytes = 0;
	}
	fn_005f74a6_entry** newmap = (fn_005f74a6_entry**) operator new( bytes );
	fn_005f74a6_entry** p = fn_005f7afe_copy( field_04 + boff, field_04 + field_08, newmap + boff );
	if ( boff <= count ) {
		p = fn_005f7afe_copy( field_04, field_04 + boff, p );
		fn_005f7afe_fill( p, count - boff, 0 );
		fn_005f7afe_fill( newmap, boff, 0 );
	} else {
		fn_005f7afe_copy( field_04, field_04 + count, p );
		p = fn_005f7afe_copy( field_04 + count, field_04 + boff, newmap );
		fn_005f7afe_fill( p, count, 0 );
	}
	operator delete( field_04 );
	field_08 += count;
	field_04 = newmap;
}

// FUNCTION: STARFLEETOP 0x005f7c17
fn_005f74a6_entry& fn_005f7c17_iterator::FUN_005f7c17()
{
	unsigned int off = fIndex;
	unsigned int block = off / 170;
	unsigned int index = off - block * 170;
	if ( fOwner->field_08 <= block ) {
		block -= fOwner->field_08;
	}
	return fOwner->field_04[block][index];
}

// FUNCTION: STARFLEETOP 0x005f7c4b
void fn_005f7961_object::FUN_005f7c4b()
{
	if ( field_10 != 0 ) {
		unsigned int off = field_0c + field_10 - 1;
		unsigned int block = off / 204;
		if ( field_08 <= block ) {
			block -= field_08;
		}
		fn_0055fe12_value* p = field_04[block] + off % 204;
		( (fn_005f762d_string*) p )->~fn_005f762d_string();
		if ( --field_10 == 0 ) {
			field_0c = 0;
		}
	}
}

// MATCH-ONLY: the library's uninitialized copy and fill, which the original inlined.
inline fn_0055fe12_value** fn_005f7c9d_copy( fn_0055fe12_value** first, fn_0055fe12_value** last, fn_0055fe12_value** dest )
{
	for ( ; first != last; ++dest, ++first ) {
		*dest = *first;
	}
	return dest;
}

// MATCH-ONLY: as fn_005f7c9d_copy.
inline void fn_005f7c9d_fill( fn_0055fe12_value** dest, unsigned int n, fn_0055fe12_value* value )
{
	for ( ; 0 < n; --n, ++dest ) {
		*dest = value;
	}
}

// FUNCTION: STARFLEETOP 0x005f7c9d
void fn_005f7961_object::FUN_005f7c9d( unsigned int count )
{
	if ( 0x101010 - field_08 < count ) {
		FUN_005f7f7a();
	}
	unsigned int inc = field_08 / 2;
	if ( inc < 8 ) {
		inc = 8;
	}
	if ( count < inc && field_08 <= 0x101010 - inc ) {
		count = inc;
	}
	unsigned int boff = field_0c / 204;
	int bytes = ( field_08 + count ) * sizeof( fn_0055fe12_value* );
	if ( bytes < 0 ) {
		bytes = 0;
	}
	fn_0055fe12_value** newmap = (fn_0055fe12_value**) operator new( bytes );
	fn_0055fe12_value** p = fn_005f7c9d_copy( field_04 + boff, field_04 + field_08, newmap + boff );
	if ( boff <= count ) {
		p = fn_005f7c9d_copy( field_04, field_04 + boff, p );
		fn_005f7c9d_fill( p, count - boff, 0 );
		fn_005f7c9d_fill( newmap, boff, 0 );
	} else {
		fn_005f7c9d_copy( field_04, field_04 + count, p );
		p = fn_005f7c9d_copy( field_04 + count, field_04 + boff, newmap );
		fn_005f7c9d_fill( p, count, 0 );
	}
	operator delete( field_04 );
	field_08 += count;
	field_04 = newmap;
}

// FUNCTION: STARFLEETOP 0x005f7db6
fn_0055fe12_value& fn_005f7db6_iterator::FUN_005f7db6()
{
	unsigned int off = fIndex;
	unsigned int block = off / 204;
	unsigned int index = off - block * 204;
	if ( fOwner->field_08 <= block ) {
		block -= fOwner->field_08;
	}
	return fOwner->field_04[block][index];
}

// MATCH-ONLY: the library's uninitialized copy and fill, which the original inlined.
inline fn_005f7a4b_value** fn_005f7dea_copy( fn_005f7a4b_value** first, fn_005f7a4b_value** last, fn_005f7a4b_value** dest )
{
	for ( ; first != last; ++dest, ++first ) {
		*dest = *first;
	}
	return dest;
}

// MATCH-ONLY: as fn_005f7dea_copy.
inline void fn_005f7dea_fill( fn_005f7a4b_value** dest, unsigned int n, fn_005f7a4b_value* value )
{
	for ( ; 0 < n; --n, ++dest ) {
		*dest = value;
	}
}

// FUNCTION: STARFLEETOP 0x005f7dea
void fn_005f7a6a_object::FUN_005f7dea( unsigned int count )
{
	if ( 0xfffff - field_08 < count ) {
		FUN_005f7fd4();
	}
	unsigned int inc = field_08 / 2;
	if ( inc < 8 ) {
		inc = 8;
	}
	if ( count < inc && field_08 <= 0xfffff - inc ) {
		count = inc;
	}
	unsigned int boff = field_0c / 1024;
	int bytes = ( field_08 + count ) * sizeof( fn_005f7a4b_value* );
	if ( bytes < 0 ) {
		bytes = 0;
	}
	fn_005f7a4b_value** newmap = (fn_005f7a4b_value**) operator new( bytes );
	fn_005f7a4b_value** p = fn_005f7dea_copy( field_04 + boff, field_04 + field_08, newmap + boff );
	if ( boff <= count ) {
		p = fn_005f7dea_copy( field_04, field_04 + boff, p );
		fn_005f7dea_fill( p, count - boff, 0 );
		fn_005f7dea_fill( newmap, boff, 0 );
	} else {
		fn_005f7dea_copy( field_04, field_04 + count, p );
		p = fn_005f7dea_copy( field_04 + count, field_04 + boff, newmap );
		fn_005f7dea_fill( p, count, 0 );
	}
	operator delete( field_04 );
	field_04 = newmap;
	field_08 += count;
}

// HYPOTHESIS: the queue behind the iterator is the one of fn_005f7a6a_object; the two classes
// have the same block map and map size.
// FUNCTION: STARFLEETOP 0x005f7efa
const char** c_0045dece_iterator::fn_005f7efa()
{
	unsigned int off = m_pos;
	fn_005f7a6a_object* owner = reinterpret_cast<fn_005f7a6a_object*>( m_owner );
	unsigned int block = off / 1024;
	unsigned int index = off - block * 1024;
	if ( owner->field_08 <= block ) {
		block -= owner->field_08;
	}
	return (const char**) ( owner->field_04[block] + index );
}

// 0x005f7f79 and 0x005f7fd3 are not functions of their own: each is the one `pop esi` after the
// call to _CxxThrowException that ends the function before it (0x005f7f20, 0x005f7f7a), never
// reached; they are listed in analysis/results/boundary_errors.tsv.
//
//
//
//
//
//

// The library's length check of that queue (_Xlen).
// FUNCTION: STARFLEETOP 0x005f7f20
void fn_005f77c6_object::FUN_005f7f20()
{
	_THROW( std::length_error, "deque<T> too long" );
}

// The library's length check of that queue (_Xlen).
// FUNCTION: STARFLEETOP 0x005f7f7a
void fn_005f7961_object::FUN_005f7f7a()
{
	_THROW( std::length_error, "deque<T> too long" );
}

// The library's length check of that queue (_Xlen).
// FUNCTION: STARFLEETOP 0x005f7fd4
void fn_005f7a6a_object::FUN_005f7fd4()
{
	_THROW( std::length_error, "deque<T> too long" );
}
