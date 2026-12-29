// Unit:      unsorted/fn_00750000.cpp
// Functions: 0x007500cd to 0x00750f39, 34 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_0055d1a4_string.h"
#include <istream>
#include <locale>
#include <new>
#include <ostream>
#include <streambuf>







typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0075076e_Iter;

// FUNCTION: STARFLEETOP 0x0075065b
template<> std::messages<wchar_t>::~messages()
{
	delete[] _No;
	delete[] _Yes;
}

// MATCH-ONLY: Make VC6 emit 0x0075065b out of line.
// Constructing the facet makes VC6 emit its unused specialization.
void fn_emit_0075065b( void* storage, const std::_Locinfo& info )
{
	new ( storage ) std::messages<wchar_t>( info );
}

// FUNCTION: STARFLEETOP 0x007506b6
template<> std::time_get<wchar_t>::~time_get()
{
	delete[] _Days;
	delete[] _Months;
}

// MATCH-ONLY: Make VC6 emit 0x007506b6 out of line.
// Constructing the facet makes VC6 emit its unused specialization.
void fn_emit_007506b6( void* storage, const std::_Locinfo& info )
{
	new ( storage ) std::time_get<wchar_t>( info );
}

// FUNCTION: STARFLEETOP 0x007506de
template<> std::_Mpunct<wchar_t>::~_Mpunct()
{
	delete[] _Mgr;
	delete[] _Mcs;
	delete[] _Mps;
	delete[] _Mns;
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x007506de.
template class std::_Mpunct<wchar_t>;

// FUNCTION: STARFLEETOP 0x0075072e
template<> void std::time_put<wchar_t>::_Init( const std::_Locinfo& info )
{
	_Tnames = info._Gettnames();
}

// MATCH-ONLY: VC6 otherwise inlines or omits the member at 0x0075072e.
template class std::time_put<wchar_t, std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > >;

// FUNCTION: STARFLEETOP 0x0075076e
template<> fn_0075076e_Iter& std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> >::operator=( wchar_t ch )
{
	if ( !_Sbuf || _Sbuf->sputc( ch ) == std::char_traits<wchar_t>::eof() )
		_Failed = true;
	return *this;
}

// MATCH-ONLY: VC6 inlines the iterator assignment at its call sites.
// Taking its address emits the original member at 0x0075076e out of line.
typedef fn_0075076e_Iter& ( fn_0075076e_Iter::*fn_0075076e_Assignment )( wchar_t );

fn_0075076e_Assignment fn_emit_0075076e()
{
	return &fn_0075076e_Iter::operator=;
}

// FUNCTION: STARFLEETOP 0x00750790
template<> std::wstreambuf::int_type std::wstreambuf::sputc( wchar_t ch )
{
	return pptr() && pptr() < epptr()
		? std::char_traits<wchar_t>::to_int_type( *_Pninc() = ch )
		: overflow( std::char_traits<wchar_t>::to_int_type( ch ) );
}

// FUNCTION: STARFLEETOP 0x00750edb
template<> char* std::num_put<wchar_t, fn_0075076e_Iter>::_Ffmt( char* buffer, char length, std::ios_base::fmtflags flags )
{
	char* p = buffer;
	*p++ = '%';
	if ( flags & std::ios_base::showpos )
		*p++ = '+';
	if ( flags & std::ios_base::showpoint )
		*p++ = '#';
	*p++ = '.';
	*p++ = '*';
	if ( length )
		*p++ = length;
	flags &= std::ios_base::floatfield;
	*p++ = flags == std::ios_base::fixed ? 'f' : flags == std::ios_base::scientific ? 'e' : 'g';
	*p = 0;
	return buffer;
}

// MATCH-ONLY: Access the protected numeric helper without instantiating
// unrelated overloads that emit a second wide string append at 0x0055d1cb.
struct dc_WideNumberOutput : std::num_put<wchar_t, fn_0075076e_Iter>
{
	static void emitFormat( char* buffer );
};

#pragma inline_depth( 0 )
void dc_WideNumberOutput::emitFormat( char* buffer )
{
	_Ffmt( buffer, 0, 0 );
}
#pragma inline_depth()
