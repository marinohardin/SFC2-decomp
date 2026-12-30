//	fn_0074ef14_time_put.h: the wide time_put's do_put.
// Evidence:  library (STL); the units fn_0074E544.cpp, fn_00750000.cpp and fn_00753000.cpp each emit it

#ifndef fn_0074ef14_time_put_h
#define fn_0074ef14_time_put_h 1

#include <locale>
#include <string>
#include <wchar.h>

typedef std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> > fn_0074ef14_Iter;

// HYPOTHESIS: the library's _Strftime, not claimed yet, so it keeps its address.
size_t fn_0074abc1( char* out, size_t count, const char* format, const tm* time, void* names );

// The wide iterator's assignment, defined at 0x0075076e.
template<> fn_0074ef14_Iter& std::ostreambuf_iterator<wchar_t, std::char_traits<wchar_t> >::operator=( wchar_t );

// MATCH-ONLY: the body is here, inline, for the reason fn_00750292_time_get.h gives.
// FUNCTION: STARFLEETOP 0x0074ef14
template<> inline fn_0074ef14_Iter std::time_put<wchar_t, fn_0074ef14_Iter>::do_put( fn_0074ef14_Iter out, std::ios_base&, const tm* time, char conversion, char modifier ) const
{
	char format[5] = { "!%x\0" };
	size_t length;
	size_t size;
	std::string text;
	if( modifier == 0 )
		format[2] = conversion;
	else
	{
		format[2] = modifier;
		format[3] = conversion;
	}
	for( size = 16; ; size *= 2 )
	{
		text.append( size, '\0' );
		if( 0 < ( length = fn_0074abc1( text.begin(), text.size(), format, time, _Tnames._Getptr() ) ) )
			break;
	}
	for( char* next = text.begin(); 0 < --length; ++out )
		*out = btowc( *++next );
	return out;
}

#endif	// fn_0074ef14_time_put_h
