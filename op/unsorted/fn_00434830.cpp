#include <sys/types.h>
#include <sys/stat.h>

// HYPOTHESIS: the C library's _stat; the symbol table has no name for it
int fn_00738dcf( const char* path, struct _stat* buffer );

// FUNCTION: STARFLEETOP 0x004349d8
bool fn_004349d8( const char* path )
{
	struct _stat buffer;
	return fn_00738dcf( path, &buffer ) == 0;
}
