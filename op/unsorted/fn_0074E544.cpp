// Unit:      unsorted/fn_0074E544.cpp
// Functions: 0x0074e544 to 0x0074eff0, 27 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

// HYPOTHESIS: the shared cleanup registered at exit, as at 0x005fbc4c.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0074e544
void fn_0074e544()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0074e550
void fn_0074e550()
{
	atexit(fn_004bd431);
}

#include <new>

// HYPOTHESIS: the guarded object at 0x00c80740 uses the bad_alloc constructor
// at 0x0074e5a7. The throw copies it through 0x0074e604.
// FUNCTION: STARFLEETOP 0x0074e55c
void fn_0074e55c()
{
	static const std::bad_alloc g_00c80740("bad allocation");
	throw g_00c80740;
}

#include <locale>
#include <wchar.h>

int fn_0074d2ae(unsigned short value);

// HYPOTHESIS: deletes the one pointer an object holds at offset zero; the class is not
// known and only unwind entries reach it.
class fn_0074eb78_Holder
{
public:
	void* m0;
	void fn_0074eb78();
};

// FUNCTION: STARFLEETOP 0x0074eb78
void fn_0074eb78_Holder::fn_0074eb78()
{
	operator delete(m0);
}

#include <limits.h>

int fn_0074d188( char* out, unsigned short value, int* state, const _Cvtvec* locale );

// HYPOTHESIS: the library's codecvt<wchar_t,char,int>::do_length, written on a stand-in class
// because the header defines it in the class. The conversion table is at +0x08.
class fn_0074ecd6_Codecvt
{
public:
	int fn_0074ecd6( int& state, const unsigned short* first, const unsigned short* last, size_t count ) const;
	char pad00[0x08];
	_Cvtvec cvt;
};

// FUNCTION: STARFLEETOP 0x0074ecd6
int fn_0074ecd6_Codecvt::fn_0074ecd6( int& state, const unsigned short* first, const unsigned short* last, size_t count ) const
{
	const unsigned short* next;
	char buffer[MB_LEN_MAX];
	int length;
	for( next = first; next != last && 0 < count; ++next, count -= length )
		if( ( length = fn_0074d188( buffer, *next, &state, &cvt ) ) <= 0 || count < length )
			break;
	return next - first;
}

// FUNCTION: STARFLEETOP 0x0074ed25
template<> bool std::ctype<unsigned short>::do_is( mask flags, unsigned short value ) const
{
	return ( _Ctype._Table[narrow( value )] & flags ) != 0;
}

// FUNCTION: STARFLEETOP 0x0074ed4c
template<> const unsigned short* std::ctype<unsigned short>::do_is( const unsigned short* first, const unsigned short* last, mask* dest ) const
{
	for( ; first != last; ++first, ++dest )
		*dest = _Ctype._Table[narrow( *first )];
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ed8b
template<> const unsigned short* std::ctype<unsigned short>::do_scan_is( mask flags, const unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last && !is( flags, *first ); ++first )
		;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074edb7
template<> const unsigned short* std::ctype<unsigned short>::do_scan_not( mask flags, const unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last && is( flags, *first ); ++first )
		;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ede3
template<> unsigned short std::ctype<unsigned short>::do_tolower( unsigned short value ) const
{
	return widen( _Tolower( narrow( value ), &_Ctype ) );
}

// FUNCTION: STARFLEETOP 0x0074ee14
template<> const unsigned short* std::ctype<unsigned short>::do_tolower( unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last; ++first )
		*first = _Tolower( *first, &_Ctype );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ee41
template<> unsigned short std::ctype<unsigned short>::do_toupper( unsigned short value ) const
{
	return widen( _Toupper( narrow( value ), &_Ctype ) );
}

// FUNCTION: STARFLEETOP 0x0074ee72
template<> const unsigned short* std::ctype<unsigned short>::do_toupper( unsigned short* first, const unsigned short* last ) const
{
	for( ; first != last; ++first )
		*first = _Toupper( *first, &_Ctype );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074ee9f
template<> unsigned short std::ctype<unsigned short>::do_widen(char value) const
{
	return btowc(value);
}

// FUNCTION: STARFLEETOP 0x0074eeae
template<> const char* std::ctype<unsigned short>::do_widen( const char* first, const char* last, unsigned short* dest ) const
{
	for( ; first != last; ++first, ++dest )
		*dest = btowc( *first );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074eedb
template<> char std::ctype<unsigned short>::do_narrow(unsigned short value, char) const
{
	return (char)fn_0074d2ae(value);
}

// FUNCTION: STARFLEETOP 0x0074eee8
template<> const unsigned short* std::ctype<unsigned short>::do_narrow( const unsigned short* first, const unsigned short* last, char, char* dest ) const
{
	for( ; first != last; ++first, ++dest )
		*dest = (char)fn_0074d2ae( *first );
	return first;
}

// MATCH-ONLY: the table of virtual members emits the two specializations above.
template class std::ctype<unsigned short>;
