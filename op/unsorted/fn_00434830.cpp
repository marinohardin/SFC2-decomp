#include <windows.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

// HYPOTHESIS: the C library's _stat; the symbol table has no name for it
int fn_00738dcf( const char* path, struct _stat* buffer );

// FUNCTION: STARFLEETOP 0x004348f2
bool fn_004348f2( char* commandLine )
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

// FUNCTION: STARFLEETOP 0x004349d8
bool fn_004349d8( const char* path )
{
	struct _stat buffer;
	return fn_00738dcf( path, &buffer ) == 0;
}
