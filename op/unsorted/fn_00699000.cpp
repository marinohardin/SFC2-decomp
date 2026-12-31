// Unit:      unsorted/fn_00699000.cpp
// Functions: 0x00699660 to 0x00699ba0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern int g_00c69d08;

#define _WIN32_WINNT 0x0400	// for KBDLLHOOKSTRUCT
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

extern char g_00c69d0c[];	// the window's title
extern char g_00c69e18[];	// the window class's name
extern int g_00c69e14;
extern int g_00c69fb4;	// the window's left edge
extern int g_00c69fb8;	// the window's top edge
extern int g_00c69fbc;	// the window's height
extern int g_00c69fc0;	// the client area's width
extern HMENU g_00c69fc4;
extern int g_00c69fc8;	// the client area's height
extern int g_00c69fcc;	// the window's width
extern int g_00c69fe4;	// HYPOTHESIS: set while the application is active
extern DWORD g_00c69fe8;	// the window's style

bool fn_0040135f();
int fn_0069a470();
void fn_00699b30();
LRESULT CALLBACK fn_00699ba0( HWND window, UINT message, WPARAM wParam, LPARAM lParam );

// Makes the application's window and runs its message loop: WinMain without the previous instance.
// HYPOTHESIS: the two hook functions take the window, which they do not use; they are claimed
// without a parameter, so the calls cast them.
// FUNCTION: STARFLEETOP 0x006997c0
int fn_006997c0( HINSTANCE instance, char *commandLine, int show )
{
	try
	{
		try
		{
			fn_0069a170_Object *object = (fn_0069a170_Object *)fn_0040c28c();
			if ( !object )
				return -1;

			object->vfunction5( g_00c69e18 );
			object->vfunction6( g_00c69d0c );
			if ( !g_00c69e18[0] )
				sprintf( g_00c69e18, "QSIApp%d", rand() );

			g_00c69e10 = instance;
			if ( fn_0040135f() && fn_0069a470() )
			{
				HWND window = FindWindow( g_00c69e18, g_00c69d0c );
				MessageBox( window, "Application is running already!", "Warning", MB_OK );
				return 0;
			}

			if ( !object->vfunction19( commandLine ) )
				return 0;

			WNDCLASS windowClass;
			memset( &windowClass, 0, sizeof( windowClass ) );
			windowClass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
			windowClass.lpfnWndProc = fn_00699ba0;
			windowClass.cbClsExtra = 0;
			windowClass.cbWndExtra = 0;
			windowClass.hInstance = g_00c69e10;
			windowClass.hIcon = NULL;
			windowClass.hCursor = LoadCursor( NULL, IDC_ARROW );
			windowClass.hbrBackground = NULL;
			windowClass.lpszMenuName = NULL;
			windowClass.lpszClassName = g_00c69e18;
			if ( !RegisterClass( &windowClass ) )
				return -1;

			g_00c69fc0 = object->vfunction7();
			g_00c69fc8 = object->vfunction8();
			g_00c69fe8 = WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MAXIMIZEBOX | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
			g_00c69fc4 = LoadMenu( g_00c69e10, "MAINMENU" );

			RECT rect;
			rect.left = 0;
			rect.top = 0;
			rect.right = g_00c69fc0;
			rect.bottom = g_00c69fc8;
			AdjustWindowRect( &rect, g_00c69fe8, g_00c69fc4 != NULL );
			g_00c69fcc = rect.right - rect.left;
			g_00c69fbc = rect.bottom - rect.top;
			g_00c69fb4 = object->vfunction11();
			g_00c69fb8 = object->vfunction12();

			g_00c69d08 = (int)CreateWindowEx( 0, g_00c69e18, g_00c69d0c, g_00c69fe8, g_00c69fb4, g_00c69fb8,
				g_00c69fcc, g_00c69fbc, NULL, g_00c69fc4, g_00c69e10, NULL );
			if ( !g_00c69d08 )
				return -1;

			( (void (*)( HWND ))fn_006996e0 )( (HWND)g_00c69d08 );
			ShowWindow( (HWND)g_00c69d08, show );
			UpdateWindow( (HWND)g_00c69d08 );
			g_00c69e14 = 1;
			g_00c69fe4 = 1;

			MSG message;
			for ( ;; )
			{
				object = (fn_0069a170_Object *)fn_0040c28c();
				if ( !g_00c69fe4 && ( !object || !object->vfunction20() ) )
				{
					if ( GetMessage( &message, NULL, 0, 0 ) <= 0 )
						break;
					TranslateMessage( &message );
					DispatchMessage( &message );
				}
				else if ( PeekMessage( &message, NULL, 0, 0, PM_REMOVE ) )
				{
					if ( message.message == WM_QUIT )
						break;
					TranslateMessage( &message );
					DispatchMessage( &message );
				}
				else
				{
					object = (fn_0069a170_Object *)fn_0040c28c();
					if ( !g_00c69fd0 && object && !object->vfunction24() )
						break;
				}
			}

			fn_00699b30();
			( (void (*)( HWND ))fn_00699770 )( (HWND)g_00c69d08 );
			return 0;
		}
		catch ( ... )
		{
			( (void (*)( HWND ))fn_00699770 )( (HWND)g_00c69d08 );
			throw;
		}
	}
	catch ( int code )	// 0x0069aa10 throws it
	{
		fn_00699b30();
		return code;
	}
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

extern int g_00c69fd4;	// HYPOTHESIS: the window's GWL_ID value while it has its frame
extern int g_00c69fd8;	// HYPOTHESIS: a screen saver may start while it is set
extern int g_00c69fe0;	// HYPOTHESIS: set while the application itself changes the window's size

int fn_0069a170();
void fn_0069a190();
int fn_0069a1f0( HWND window, WPARAM wParam );
int fn_0069a230( unsigned int key );
int fn_0069a440( unsigned int key );

// The window procedure: hands the mouse, the keys and the window's state to the application.
// HYPOTHESIS: 0x00699770 and 0x0069a1f0 are claimed with fewer parameters than this function
// gives them, so the calls cast them.
// FUNCTION: STARFLEETOP 0x00699ba0
LRESULT CALLBACK fn_00699ba0( HWND window, UINT message, WPARAM wParam, LPARAM lParam )
{
	fn_0069a170_Object *object;

	if ( message >= WM_MOUSEFIRST && message <= WM_MBUTTONDBLCLK )
	{
		POINT point;
		point.x = (short)LOWORD( lParam );
		point.y = (short)HIWORD( lParam );
		int event;	// the original leaves it unset for any other message
		switch ( message )
		{
			case WM_MOUSEMOVE:		event = 1;	break;
			case WM_LBUTTONDOWN:	event = 2;	break;
			case WM_LBUTTONUP:		event = 3;	break;
			case WM_LBUTTONDBLCLK:	event = 4;	break;
			case WM_RBUTTONDOWN:	event = 8;	break;
			case WM_RBUTTONUP:		event = 9;	break;
			case WM_RBUTTONDBLCLK:	event = 10;	break;
			case WM_MBUTTONDOWN:	event = 5;	break;
			case WM_MBUTTONUP:		event = 6;	break;
			case WM_MBUTTONDBLCLK:	event = 7;	break;
		}

		int flags = 0;
		if ( wParam & MK_CONTROL )
			flags |= 8;
		if ( wParam & MK_SHIFT )
			flags |= 0x10;
		if ( wParam & MK_LBUTTON )
			flags |= 1;
		if ( wParam & MK_RBUTTON )
			flags |= 4;
		if ( wParam & MK_MBUTTON )
			flags |= 2;

		object = (fn_0069a170_Object *)fn_0040c28c();
		if ( !g_00c69fd0 && object && object->vfunction18( point.x, point.y, flags, event ) )
			return 0;
		return DefWindowProc( window, message, wParam, lParam );
	}

	switch ( message )
	{
		case WM_CREATE:
			g_00c69d08 = (int)window;
			g_00c69fd4 = GetWindowLong( window, GWL_ID );
			return fn_0069a170() ? 0 : -1;

		case WM_PAINT:
			fn_0069a190();
			return 0;

		case WM_SIZE:
			if ( wParam == SIZE_RESTORED )
			{
				g_00c69fc0 = LOWORD( lParam );
				g_00c69fc8 = HIWORD( lParam );
			}
			break;

		case WM_SETFOCUS:
			object = (fn_0069a170_Object *)fn_0040c28c();
			if ( object )
				object->vfunction22();
			break;

		case WM_KILLFOCUS:
			object = (fn_0069a170_Object *)fn_0040c28c();
			if ( object )
				object->vfunction23();
			break;

		case WM_ACTIVATE:
			if ( LOWORD( wParam ) != WA_INACTIVE && HIWORD( wParam ) == 0 )
			{
				if ( !g_00c69fe4 )
				{
					g_00c69fe4 = 1;
					object = (fn_0069a170_Object *)fn_0040c28c();
					if ( object )
						object->vfunction21( 1 );
				}
			}
			else
			{
				if ( g_00c69fe4 )
				{
					g_00c69fe4 = 0;
					object = (fn_0069a170_Object *)fn_0040c28c();
					if ( object )
						object->vfunction21( 0 );
				}
			}
			break;

		case WM_ACTIVATEAPP:
			g_00c69e14 = wParam != 0;
			break;

		case WM_SYSKEYDOWN:
			if ( wParam != VK_F10 )
				break;
			// F10 is handled as any other key.
		case WM_KEYDOWN:
			object = (fn_0069a170_Object *)fn_0040c28c();
			if ( !object || g_00c69fd0 )
				return 0;
			if ( object->vfunction14() )
			{
				int key = fn_0069a230( wParam );
				if ( key && object->vfunction15( key ) )
					return 0;
			}
			else
			{
				int key = fn_0069a440( wParam );
				if ( key && object->vfunction17( key ) )
					return 0;
			}
			break;

		case WM_CHAR:
			object = (fn_0069a170_Object *)fn_0040c28c();
			if ( !object || g_00c69fd0 )
				return 0;
			if ( object->vfunction14() )
				return object->vfunction16( wParam );
			if ( object->vfunction17( wParam ) )
				return 0;
			break;

		case WM_GETMINMAXINFO:
			if ( !g_00c69fe0 )
			{
				MINMAXINFO *info = (MINMAXINFO *)lParam;
				info->ptMaxSize.x = g_00c69fcc;
				info->ptMaxSize.y = g_00c69fbc;
				info->ptMaxPosition.x = 0;
				info->ptMaxPosition.y = 0;
				info->ptMaxTrackSize.x = g_00c69fcc;
				info->ptMaxTrackSize.y = g_00c69fbc;
				info->ptMinTrackSize.x = g_00c69fcc;
				info->ptMinTrackSize.y = g_00c69fbc;
				return 0;
			}
			break;

		case WM_COMMAND:
			if ( ( (int (*)( UINT, WPARAM, LPARAM ))fn_0069a1f0 )( message, wParam, lParam ) )
				return 0;
			break;

		case WM_PALETTECHANGED:
			if ( (HWND)wParam == window )
				break;
			// Another window changed the palette: draw again.
		case WM_QUERYNEWPALETTE:
			object = (fn_0069a170_Object *)fn_0040c28c();
			if ( !g_00c69fd0 && object )
				object->vfunction9();
			InvalidateRect( window, NULL, FALSE );
			break;

		case WM_SYSCOMMAND:
			if ( wParam == SC_SCREENSAVE && !g_00c69fd8 )
				return 0;
			break;

		case WM_DESTROY:
			( (void (*)( HWND ))fn_00699770 )( window );
			PostQuitMessage( 0 );
			return 0;

		case WM_CLOSE:
			DestroyWindow( window );
			return 0;
	}
	return DefWindowProc( window, message, wParam, lParam );
}
