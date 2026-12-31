// Unit:      unsorted/fn_00756E17.cpp
// Functions: 0x00756e17 to 0x00756fce, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <wchar.h>
#include <xlocinfo.h>

extern int g_00c81d48;
extern long g_00c81d4c;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
extern unsigned long g_00c7ffd8;
extern unsigned int g_00c7fff0;

int fn_00756e7a( wchar_t* out, const char* bytes, size_t count, mbstate_t* state, const _Cvtvec* cvt );

extern unsigned long g_00c7ffdc;
extern unsigned int g_00c7ffec;
extern int g_0088eddc;
extern unsigned short* g_0088ebd0;

// FUNCTION: STARFLEETOP 0x00756e17
int __cdecl _Mbrtowc( wchar_t* out, const char* bytes, size_t count,
	mbstate_t* state, const _Cvtvec* cvt )
{
	InterlockedIncrement( &g_00c81d4c );
	int locked = 0;
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	int result = fn_00756e7a( out, bytes, count, state, cvt );
	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	return result;
}

// FUNCTION: STARFLEETOP 0x00756e7a
int fn_00756e7a( wchar_t* out, const char* bytes, size_t count, mbstate_t* state, const _Cvtvec* cvt )
{
	if ( !bytes || !count )
		return 0;
	if ( !*bytes )
	{
		if ( out )
			*out = 0;
		return 0;
	}

	unsigned long locale;
	unsigned int page;
	if ( !cvt )
	{
		locale = g_00c7ffdc;
		page = g_00c7ffec;
	}
	else
	{
		locale = cvt->_Hand;
		page = cvt->_Page;
	}
	if ( !locale )
	{
		if ( out )
			*out = (unsigned char)*bytes;
		return 1;
	}

	if ( *state )
	{
		( (char*)state )[1] = *bytes;
		if ( g_0088eddc <= 1 ||
			MultiByteToWideChar( page, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS,
				(const char*)state, 2, out, out != 0 ) == 0 )
		{
			*state = 0;
			errno = EILSEQ;
			return -1;
		}
		*state = 0;
		return g_0088eddc;
	}
	else if ( g_0088ebd0[(unsigned char)*bytes] & 0x8000 )
	{
		if ( count < (size_t)g_0088eddc )
		{
			*(char*)state = *bytes;
			return -2;
		}
		else if ( g_0088eddc <= 1 ||
			MultiByteToWideChar( page, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS,
				bytes, g_0088eddc, out, out != 0 ) == 0 )
		{
			if ( !bytes[1] )
			{
				*state = 0;
				errno = EILSEQ;
				return -1;
			}
		}
		return g_0088eddc;
	}
	else
	{
		if ( MultiByteToWideChar( page, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS,
			bytes, 1, out, out != 0 ) == 0 )
		{
			errno = EILSEQ;
			return -1;
		}
		return 1;
	}
}

// MATCH-ONLY: the cast widens the result to int, as the original's zero extension does.
// FUNCTION: STARFLEETOP 0x00756f8d
wint_t __cdecl btowc( int c )
{
	if ( c == EOF )
		return WEOF;
	char byte = (char)c;
	mbstate_t state = 0;
	wchar_t result;
	return _Mbrtowc( &result, &byte, 1, &state, 0 ) < 0 ? WEOF : (int)result;
}

// FUNCTION: STARFLEETOP 0x00756fce
extern "C" _Collvec __cdecl _Getcoll()
{
	InterlockedIncrement( &g_00c81d4c );
	int locked = 0;
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	_Collvec result;
	result._Hand = g_00c7ffd8;
	result._Page = g_00c7fff0;
	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	return result;
}
