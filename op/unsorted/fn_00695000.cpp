#include <windows.h>

void *fn_00695150( int zero, int size );

// HYPOTHESIS: the first value asks for zeroed memory.
// FUNCTION: STARFLEETOP 0x00695120
void *fn_00695120( int zero, int size )
{
	return fn_00695150( zero, size );
}

// HYPOTHESIS: only the low byte of the first value is tested, so it was probably a truth value.
// FUNCTION: STARFLEETOP 0x00695150
void *fn_00695150( int zero, int size )
{
	return GlobalLock( GlobalAlloc( ( (char)zero ? GMEM_ZEROINIT : 0 ) + GMEM_MOVEABLE | GMEM_DDESHARE, size ) );
}

// FUNCTION: STARFLEETOP 0x00695180
int fn_00695180( void *p ) throw()
{
	HGLOBAL handle = GlobalHandle( p );
	GlobalUnlock( handle );
	return GlobalFree( handle ) == NULL;
}
