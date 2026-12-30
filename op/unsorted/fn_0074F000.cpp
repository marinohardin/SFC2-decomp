// Unit:      unsorted/fn_0074F000.cpp
// Functions: 0x0074f19a to 0x0074ff99, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <errno.h>
#include <limits.h>
#include <locale>
#include <stdlib.h>
#include "unsorted/fn_0074eff0_num_get.h"

// FUNCTION: STARFLEETOP 0x0074f19a
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, unsigned short& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	int base = _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) );
	char* digits = text[0] == '-' ? text + 1 : text;
	const unsigned long number = strtoul( digits, &end, base );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == digits || errno != 0 || USHRT_MAX < number )
		state |= std::ios_base::failbit;
	else
		value = (unsigned short)( text[0] == '-' ? 0 - number : number );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f266
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, unsigned int& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	int base = _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) );
	char* digits = text[0] == '-' ? text + 1 : text;
	const unsigned long number = strtoul( digits, &end, base );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == digits || errno != 0 || UINT_MAX < number )
		state |= std::ios_base::failbit;
	else
		value = (unsigned int)( text[0] == '-' ? 0 - number : number );
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f32e
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, long& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	const long number = strtol( text, &end, _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f3dc
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, unsigned long& value ) const
{
	char text[32];
	char* end;
	errno = 0;
	const unsigned long number = strtoul( text, &end, _Getifld( text, first, last, stream.flags(), fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// FUNCTION: STARFLEETOP 0x0074f48a
template<> fn_0074eff0_Iter std::num_get<wchar_t, fn_0074eff0_Iter>::do_get( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream, std::ios_base::iostate& state, float& value ) const
{
	char text[76];
	char* end;
	errno = 0;
	float number = _Stof( text, &end, _Getffld( text, first, last, fn_0074eff0_getloc( stream ) ) );
	if( first == last )
		state |= std::ios_base::eofbit;
	if( end == text || errno != 0 )
		state |= std::ios_base::failbit;
	else
		value = number;
	return first;
}

// MATCH-ONLY: VC6 emits the five specializations above only where they are called; the facet's own
// table would bring its other overloads too.
struct fn_emit_0074f19a : std::num_get<wchar_t, fn_0074eff0_Iter>
{
	void emit( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream,
		std::ios_base::iostate& state, unsigned short& shortValue, unsigned int& intValue,
		long& longValue, unsigned long& unsignedLongValue, float& floatValue );
};

#pragma inline_depth( 0 )
void fn_emit_0074f19a::emit( fn_0074eff0_Iter first, fn_0074eff0_Iter last, std::ios_base& stream,
	std::ios_base::iostate& state, unsigned short& shortValue, unsigned int& intValue,
	long& longValue, unsigned long& unsignedLongValue, float& floatValue )
{
	typedef std::num_get<wchar_t, fn_0074eff0_Iter> InputFacet;
	this->InputFacet::do_get( first, last, stream, state, shortValue );
	this->InputFacet::do_get( first, last, stream, state, intValue );
	this->InputFacet::do_get( first, last, stream, state, longValue );
	this->InputFacet::do_get( first, last, stream, state, unsignedLongValue );
	this->InputFacet::do_get( first, last, stream, state, floatValue );
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0074fd64
template<> int std::messages<unsigned short>::do_open(const std::string&, const std::locale&) const
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x0074fd69
template<> std::basic_string<unsigned short> std::messages<unsigned short>::do_get( catalog, int, int message, const string_type& fallback ) const
{
	if( message == 0 )
		return string_type( _No );
	if( message == 1 )
		return string_type( _Yes );
	return fallback;
}

// MATCH-ONLY: the table of virtual members emits the specialization above.
template class std::messages<unsigned short>;
