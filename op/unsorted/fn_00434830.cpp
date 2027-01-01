#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

// HYPOTHESIS: the C library's _stat; the symbol table has no name for it
int fn_00738dcf( const char* path, struct _stat* buffer );

BOOL fn_004348f2( char* commandLine );
BOOL fn_00434940( char* directory );
BOOL fn_004349d8( const char* path );

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x00434824
void fn_00434824()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00434830
BOOL fn_00434830( const char* url, const char* file )
{
	char commandLine[260];
	char program[260];
	char directory[260];
	if( !url || !*url || !file || !*file )
		return FALSE;
	if( fn_00434940( directory ) )
	{
		sprintf( program, "%s\\programs\\mplaunch.exe", directory );
		if( fn_004349d8( program ) )
		{
			sprintf( commandLine, "%s %s", program, file );
			return fn_004348f2( commandLine );
		}
	}
	sprintf( commandLine, "rundll32.exe url.dll,FileProtocolHandler %s", url );
	return fn_004348f2( commandLine );
}

// FUNCTION: STARFLEETOP 0x004348f2
BOOL fn_004348f2( char* commandLine )
{
	STARTUPINFOA startup;
	PROCESS_INFORMATION process;
	memset( &startup, 0, sizeof( startup ) );
	startup.cb = sizeof( startup );
	startup.dwFlags = STARTF_USESHOWWINDOW;
	startup.wShowWindow = SW_SHOWNORMAL;
	return CreateProcessA( NULL, commandLine, NULL, NULL, FALSE, CREATE_DEFAULT_ERROR_MODE, NULL, NULL,
		&startup, &process ) != 0;
}

// FUNCTION: STARFLEETOP 0x00434940
BOOL fn_00434940( char* directory )
{
	HKEY key;
	DWORD size;
	DWORD type;
	char keyName[] = "software\\mpath\\mplayer\\main";
	char valueName[] = "root directory";
	char value[260];
	if( RegOpenKeyExA( HKEY_LOCAL_MACHINE, keyName, 0, KEY_READ, &key ) == ERROR_SUCCESS )
	{
		size = sizeof( value );
		if( RegQueryValueExA( key, valueName, NULL, &type, (BYTE*)value, &size ) == ERROR_SUCCESS )
		{
			sprintf( directory, "%s", value );
			return TRUE;
		}
		RegCloseKey( key );
	}
	return FALSE;
}

// FUNCTION: STARFLEETOP 0x004349d8
BOOL fn_004349d8( const char* path )
{
	struct _stat buffer;
	return fn_00738dcf( path, &buffer ) == 0;
}
