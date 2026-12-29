// Unit:      unsorted/fn_0073A000.cpp
// Functions: 0x0073a032 to 0x0073af90, 44 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>









long fn_0073aaa1( tm* value, int local );


void fn_00736d7c();
void fn_007460c5();
extern unsigned char g_00c7ffb0;


extern int g_00c7fed4;
void fn_00745df0();
void fn_00745e29( int error );


void fn_0073b130( int lock );


void fn_0073b191( int lock );


void fn_0073a9ef( FILE* stream );
void fn_0073aa41( FILE* stream );
int fn_0073cb5b( FILE* stream, const char* format, va_list args );

// FUNCTION: STARFLEETOP 0x0073a3cd
void fn_0073a3cd( int error )
{
	if ( g_00c7fed4 == 1 )
		fn_00745df0();
	fn_00745e29( error );
	ExitProcess( 255 );
}

// FUNCTION: STARFLEETOP 0x0073a644
int __cdecl fscanf( FILE* stream, const char* format, ... )
{
	va_list args;
	va_start( args, format );
	fn_0073a9ef( stream );
	int result = fn_0073cb5b( stream, format, args );
	fn_0073aa41( stream );
	va_end( args );
	return result;
}

// FUNCTION: STARFLEETOP 0x0073a6a6
char* fn_0073a6a6( const char* src )
{
	if ( src )
	{
		char* dst = (char*)malloc( strlen( src ) + 1 );
		if ( dst )
			return strcpy( dst, src );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073a9db
void fn_0073a9db()
{
	fn_00736d7c();
	if ( g_00c7ffb0 )
		fn_007460c5();
}

// FUNCTION: STARFLEETOP 0x0073a9ef
void fn_0073a9ef( FILE* stream )
{
	if ( stream >= &_iob[0] && stream <= &_iob[19] )
		fn_0073b130( 28 + ( stream - _iob ) );
	else
		EnterCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa1e
void fn_0073aa1e( int index, FILE* stream )
{
	if ( index < 20 )
		fn_0073b130( 28 + index );
	else
		EnterCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa41
void fn_0073aa41( FILE* stream )
{
	if ( stream >= &_iob[0] && stream <= &_iob[19] )
		fn_0073b191( 28 + ( stream - _iob ) );
	else
		LeaveCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa70
void fn_0073aa70( int index, FILE* stream )
{
	if ( index < 20 )
		fn_0073b191( 28 + index );
	else
		LeaveCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa93
long fn_0073aa93( tm* value )
{
	return fn_0073aaa1( value, 1 );
}
