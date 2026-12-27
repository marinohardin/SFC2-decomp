// Unit:      unsorted/fn_00699000.cpp
// Functions: 0x00699660 to 0x00699b92, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int g_00c69d08;

#define _WIN32_WINNT 0x0400	// for KBDLLHOOKSTRUCT
#include <windows.h>
#include "unsorted/fn_006997b0.h"
#include "unsorted/fn_0069a170_Object.h"

// HYPOTHESIS: set, and the calls counted, when the application is told to close.
extern int g_00c69fd0;
extern int g_00c69fdc;

class fn_0040c28c_object;
fn_0040c28c_object *fn_0040c28c();

extern HINSTANCE g_00c69e10;	// HYPOTHESIS: the program's instance; SetWindowsHookEx takes it
extern OSVERSIONINFO g_00c69f20;
extern HHOOK g_00c69fec;

LRESULT CALLBACK fn_00699660( int code, WPARAM wParam, LPARAM lParam );

// The low-level keyboard hook: swallows Ctrl+Esc, Alt+Tab and Alt+Esc.
// FUNCTION: STARFLEETOP 0x00699660
LRESULT CALLBACK fn_00699660( int code, WPARAM wParam, LPARAM lParam )
{
	KBDLLHOOKSTRUCT *key = (KBDLLHOOKSTRUCT*)lParam;

	if ( code == HC_ACTION )
	{
		BOOL control = GetAsyncKeyState( VK_CONTROL ) >> 15;
		if ( key->vkCode == VK_ESCAPE && control )
			return 1;
		if ( key->vkCode == VK_TAB && ( key->flags & LLKHF_ALTDOWN ) )
			return 1;
		if ( key->vkCode == VK_ESCAPE && ( key->flags & LLKHF_ALTDOWN ) )
			return 1;
	}
	return CallNextHookEx( g_00c69fec, code, wParam, lParam );
}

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

// Takes back what 0x006996e0 did.
// FUNCTION: STARFLEETOP 0x00699770
void fn_00699770()
{
	BOOL old;

	g_00c69f20.dwOSVersionInfoSize = sizeof( OSVERSIONINFO );
	GetVersionEx( &g_00c69f20 );
	if ( g_00c69f20.dwMajorVersion >= 4 )
		UnhookWindowsHookEx( g_00c69fec );
	else
		SystemParametersInfo( SPI_SCREENSAVERRUNNING, FALSE, &old, 0 );
}

// FUNCTION: STARFLEETOP 0x006997b0
int fn_006997b0()
{
	return g_00c69d08;
}

// Tells the application to close, the first time only.
// FUNCTION: STARFLEETOP 0x00699b30
void fn_00699b30()
{
	g_00c69fd0 = 1;
	if ( g_00c69fdc++ == 0 )
	{
		fn_0069a170_Object *object = (fn_0069a170_Object *)fn_0040c28c();
		if ( object )
		{
			try
			{
				object->vfunction3();
			}
			catch ( ... )
			{
			}
		}
	}
}
