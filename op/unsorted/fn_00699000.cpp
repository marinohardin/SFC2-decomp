// Unit:      unsorted/fn_00699000.cpp
// Functions: 0x00699660 to 0x00699b92, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int g_00c69d08;

#include <windows.h>
#include "unsorted/fn_006997b0.h"

extern HINSTANCE g_00c69e10;	// HYPOTHESIS: the program's instance; SetWindowsHookEx takes it
extern OSVERSIONINFO g_00c69f20;
extern HHOOK g_00c69fec;

LRESULT CALLBACK fn_00699660( int code, WPARAM wParam, LPARAM lParam );

// Installs the low-level keyboard hook 0x00699660; before version 4 it tells the system that a
// screen saver runs instead.
// FUNCTION: STARFLEETOP 0x006996e0
void fn_006996e0()
{
	LPVOID message;
	BOOL old;

	g_00c69f20.dwOSVersionInfoSize = sizeof( OSVERSIONINFO );
	GetVersionEx( &g_00c69f20 );
	if ( g_00c69f20.dwMajorVersion >= 4 )
	{
		// 13 is WH_KEYBOARD_LL, which the headers declare for later versions only.
		g_00c69fec = SetWindowsHookEx( 13, fn_00699660, g_00c69e10, 0 );
		if ( !g_00c69fec )
		{
			FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				NULL, GetLastError(), MAKELANGID( LANG_NEUTRAL, SUBLANG_DEFAULT ), (LPTSTR)&message, 0, NULL );
			LocalFree( message );
		}
	}
	else
	{
		SystemParametersInfo( SPI_SCREENSAVERRUNNING, TRUE, &old, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x006997b0
int fn_006997b0()
{
	return g_00c69d08;
}
