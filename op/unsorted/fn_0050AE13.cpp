// Unit:      unsorted/fn_0050AE13.cpp
// Functions: 0x0050ae13 to 0x0050af7c, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );
void fn_0050af7c( char* path );

// The original stores the next screenshot number and two path buffers at these addresses.
extern long g_008586ac;
extern char g_00968ea4[];
extern char g_00968da0[];

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a guarded static of a common header; its object is not known.
// FUNCTION: STARFLEETOP 0x0050ae07
void fn_0050ae07()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0050ae13
char* fn_0050ae13()
{
	char directory[MAX_PATH];
	WIN32_FIND_DATAA found;
	char digits[40];

	if( g_008586ac < 0 )
	{
		g_008586ac = 0;
		GetModuleFileNameA( 0, directory, MAX_PATH );
		char* end = strrchr( directory, '\\' );
		if( end != 0 )
			*end = '\0';
		else
			getcwd( directory, MAX_PATH - 1 );

		end = directory + strlen( directory );
		if( *end == '\\' )
			*end = '\0';

		strcpy( g_00968ea4, directory );
		strcat( g_00968ea4, "\\SCR?????.BMP" );
		HANDLE handle = FindFirstFileA( g_00968ea4, &found );
		if( handle != INVALID_HANDLE_VALUE )
		{
			do
			{
				char* extension = strrchr( found.cFileName, '.' );
				if( extension != 0 && ( extension -= 5 ) >= found.cFileName )
				{
					char* digit = digits;
					char* src = extension;
					char c;
					while( ( c = *src++ ) != '.' )
						*digit++ = c;
					*digit = '\0';
					long number = strtol( digits, 0, 10 );
					if( number >= g_008586ac )
						g_008586ac = number;
				}
			}
			while( FindNextFileA( handle, &found ) );
			FindClose( handle );
			++g_008586ac;
		}
		strcpy( g_00968da0, directory );
		strcat( g_00968da0, "//SCR%05d.BMP" );
		fn_0050af7c( g_00968da0 );
	}

	sprintf( g_00968ea4, g_00968da0, g_008586ac );
	++g_008586ac;
	return g_00968ea4;
}

// FUNCTION: STARFLEETOP 0x0050af7c
void fn_0050af7c(char* path)
{
	if (path != 0 && *path != '\0') {
		char* src = path;
		char c;
		for (;;) {
			c = *src++;
			if (c == '\\')
				c = '/';
			*path = c;
			if (c == '\0')
				break;
			path++;
		}
		path--;
		if (*path == '/')
			*path = '\0';
	}
}
