// Unit:      unsorted/fn_0069A000.cpp
// Functions: 0x0069a01a to 0x0069afc0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unsorted/tApplication.h"
#include "unsorted/tDMPEvt.h"

// HYPOTHESIS: the value this accessor answers lives in a global, not in the application object.
extern int g_00c69d08;

#include "unsorted/fn_0069a170_Object.h"







class fn_0040c28c_object;
fn_0040c28c_object *fn_0040c28c();

// FUNCTION: STARFLEETOP 0x0069a170
int fn_0069a170()
{
	fn_0069a170_Object *object = (fn_0069a170_Object *)fn_0040c28c();
	if (object && object->vfunction2() == 1)
		return 1;
	return 0;
}

// HYPOTHESIS: set once the application has been told to close (unsorted/fn_00699000.cpp).
extern int g_00c69fd0;

// Paints the window: the application draws unless it is closing.
// FUNCTION: STARFLEETOP 0x0069a190
void fn_0069a190()
{
	RECT rect;
	PAINTSTRUCT paint;

	BOOL update = GetUpdateRect( (HWND)g_00c69d08, &rect, FALSE );
	BeginPaint( (HWND)g_00c69d08, &paint );
	if ( update )
	{
		fn_0069a170_Object *object = (fn_0069a170_Object *)fn_0040c28c();
		if ( !g_00c69fd0 && object )
			object->vfunction10();
	}
	EndPaint( (HWND)g_00c69d08, &paint );
}

// Hands a menu or accelerator command to the application. The first argument is not used.
// FUNCTION: STARFLEETOP 0x0069a1f0
int fn_0069a1f0( HWND window, WPARAM wParam )
{
	if ( !g_00c69fd0 )
	{
		fn_0069a170_Object *object = (fn_0069a170_Object *)fn_0040c28c();
		if ( object && HIWORD( wParam ) == 0 )
			return object->vfunction13( LOWORD( wParam ) );
	}
	return 0;
}

// The key code of a virtual key: a code of 0x100 or more for a key without a character, else the
// character.
// FUNCTION: STARFLEETOP 0x0069a230
int fn_0069a230( unsigned int key )
{
	if ( key >= VK_F1 && key <= VK_F12 )
		return key + 0x9a;

	switch ( key )
	{
		case VK_PRIOR:		return 0x100;
		case VK_NEXT:		return 0x101;
		case VK_END:		return 0x102;
		case VK_HOME:		return 0x103;
		case VK_LEFT:		return 0x104;
		case VK_UP:			return 0x105;
		case VK_RIGHT:		return 0x106;
		case VK_DOWN:		return 0x107;
		case VK_INSERT:		return 0x108;
		case VK_DELETE:		return 0x109;
		case VK_SHIFT:		return 0x116;
		case VK_CONTROL:	return 0x117;
		case VK_MENU:		return 0x118;
		case VK_CAPITAL:	return 0x119;
		case VK_SCROLL:		return 0x11a;
		case VK_PAUSE:		return 0x11b;
		case VK_NUMPAD0:	return 0x11c;
		case VK_NUMPAD1:	return 0x11d;
		case VK_NUMPAD2:	return 0x11e;
		case VK_NUMPAD3:	return 0x11f;
		case VK_NUMPAD4:	return 0x120;
		case VK_NUMPAD5:	return 0x121;
		case VK_NUMPAD6:	return 0x122;
		case VK_NUMPAD7:	return 0x123;
		case VK_NUMPAD8:	return 0x124;
		case VK_NUMPAD9:	return 0x125;
		case VK_MULTIPLY:	return 0x127;
		case VK_ADD:		return 0x128;
		case VK_SUBTRACT:	return 0x129;
		case VK_DECIMAL:	return 0x12a;
		case VK_DIVIDE:		return 0x12b;
		case VK_NUMLOCK:	return 0x126;
	}
	return MapVirtualKey( key, 2 );
}

// HYPOTHESIS: the key codes of the first 0x2f virtual keys.
extern unsigned short g_00884060[];

// FUNCTION: STARFLEETOP 0x0069a440
int fn_0069a440( unsigned int key )
{
	if ( key >= VK_F1 && key <= VK_F12 )
		return key + 0x9a;
	if ( key >= 0x2f )
		return 0;
	return g_00884060[key];
}

// HYPOTHESIS: the window class's name and the window's title (unsorted/fn_00699000.cpp).
extern char g_00c69e18[];
extern char g_00c69d0c[];

// Brings a window of the same class and title to the front; answers whether there is one.
// FUNCTION: STARFLEETOP 0x0069a470
int fn_0069a470()
{
	HWND window = FindWindow( g_00c69e18, g_00c69d0c );
	if ( window )
	{
		if ( IsWindow( window ) )
		{
			SetForegroundWindow( window );
			if ( IsIconic( window ) )
				ShowWindow( window, SW_RESTORE );
		}
		return 1;
	}
	return 0;
}

extern HINSTANCE g_00c69e10;	// HYPOTHESIS: the program's instance
extern int g_00c69e14;
extern int g_00c69fb4;	// the window's left edge
extern int g_00c69fb8;	// the window's top edge
extern int g_00c69fbc;	// the window's height
extern int g_00c69fc0;	// the client area's width, answered when the window gives none
extern HMENU g_00c69fc4;
extern int g_00c69fc8;	// the client area's height, likewise
extern int g_00c69fcc;	// the window's width
extern int g_00c69fe4;	// HYPOTHESIS: set while the application is active
extern DWORD g_00c69fe8;	// the window's style

bool fn_0040135f();
void fn_006996e0();
void fn_00699770();
void fn_00699b30();
LRESULT CALLBACK fn_00699ba0( HWND window, UINT message, WPARAM wParam, LPARAM lParam );
int fn_006997c0( HINSTANCE instance, char *commandLine, int show );
int fn_0069a4c0( HINSTANCE instance, char *commandLine, int show );

// Makes the application's window and runs its message loop, as 0x006997c0 does.
// HYPOTHESIS: the two hook functions take the window, which they do not use; they are claimed
// without a parameter, so the calls cast them.
// FUNCTION: STARFLEETOP 0x0069a4c0
int fn_0069a4c0( HINSTANCE instance, char *commandLine, int show )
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
		( (fn_0069a170_Object *)fn_0040c28c() )->vfunction4();
		fn_00699b30();
		return 1;
	}
}

// The arguments are WinMain's; the previous instance is not used.
// FUNCTION: STARFLEETOP 0x0069a840
int WINAPI fn_0069a840( HINSTANCE instance, HINSTANCE previous, char *commandLine, int show )
{
	fn_0069a170_Object *object = (fn_0069a170_Object *)fn_0040c28c();
	if ( !object )
		return -1;
	if ( object->vfunction25() == 1 )
		return fn_006997c0( instance, commandLine, show );
	return fn_0069a4c0( instance, commandLine, show );
}

// HYPOTHESIS: set while the application itself changes the window's size.
extern int g_00c69fe0;

// Sizes the window so that its client area is width by height.
// FUNCTION: STARFLEETOP 0x0069a880
unsigned char tApplication::fn_0069a880(int width, int height)
{
	RECT window;
	RECT client;

	if ( width > 0 && height > 0 && GetClientRect( (HWND)g_00c69d08, &client )
		&& GetWindowRect( (HWND)g_00c69d08, &window ) )
	{
		int borderWidth = ( window.right - window.left ) - ( client.right - client.left );
		int borderHeight = ( window.bottom - window.top ) - ( client.bottom - client.top );
		g_00c69fe0 = 1;
		BOOL result = SetWindowPos( (HWND)g_00c69d08, NULL, 0, 0, width + borderWidth, height + borderHeight,
			SWP_NOMOVE | SWP_NOZORDER | SWP_NOREDRAW | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_DEFERERASE );
		g_00c69fe0 = 0;
		return result;
	}
	return 0;
}

// The width of the window's client area.
// FUNCTION: STARFLEETOP 0x0069a940
int tApplication::fn_0069a940()
{
	RECT rect;
	if ( GetClientRect( (HWND)g_00c69d08, &rect ) )
		return rect.right - rect.left;
	return g_00c69fc0;
}

// The height of the window's client area.
// FUNCTION: STARFLEETOP 0x0069a970
int tApplication::fn_0069a970()
{
	RECT rect;
	if ( GetClientRect( (HWND)g_00c69d08, &rect ) )
		return rect.bottom - rect.top;
	return g_00c69fc8;
}

// FUNCTION: STARFLEETOP 0x0069a9a0
unsigned char tApplication::fn_0069a9a0(const char *title)
{
	if ( title && g_00c69d08 && IsWindow( (HWND)g_00c69d08 ) )
		return SetWindowText( (HWND)g_00c69d08, title );
	return 0;
}

// FUNCTION: STARFLEETOP 0x0069aa00
int tApplication::fn_0069aa00()
{
	return g_00c69d08;
}

// HYPOTHESIS: the thrown value is a plain int.
// FUNCTION: STARFLEETOP 0x0069aa10
void fn_0069aa10(int param_1)
{
	throw param_1;
}

// The last argument is not used.
// FUNCTION: STARFLEETOP 0x0069ab80
unsigned char tDMPEvt::mGetLocalMousePos(int *x, int *y, void *a, void *b)
{
	POINT point;

	if (x)
		*x = 0;
	if (y)
		*y = 0;
	if (!a)
		return 0;
	if (!GetCursorPos(&point))
		return 0;
	if (!ScreenToClient((HWND)a, &point))
		return 0;
	if (x)
		*x = point.x;
	if (y)
		*y = point.y;
	return 1;
}

// FUNCTION: STARFLEETOP 0x0069ac10
bool fn_0069ac10()
{
	return GetKeyState(VK_CONTROL) < 0;
}

// FUNCTION: STARFLEETOP 0x0069ac30
bool fn_0069ac30()
{
	return GetKeyState(VK_SHIFT) < 0;
}

// The tangent of every angle, 0x2000 to the full circle.
extern float gTangentTable[];

// The angle of the direction (x, y), 0x2000 to the full circle: a binary search of the quadrant's
// part of the tangent table.
// FUNCTION: STARFLEETOP 0x0069afc0
short ArcTangent(float x, float y)
{
	short start;
	short stop;

	if (x > 0.0f) {
		if (y > 0.0f) {
			start = 1;
			stop = 0x800;
		}
		else if (y < 0.0f) {
			start = 0x1800;
			stop = 0x2000;
		}
		else
			return 0;
	}
	else if (x < 0.0f) {
		if (y > 0.0f) {
			start = 0x800;
			stop = 0x1000;
		}
		else if (y < 0.0f) {
			start = 0x1000;
			stop = 0x1800;
		}
		else
			return 0x1000;
	}
	else {
		if (y > 0.0f)
			return 0x800;
		if (y < 0.0f)
			return 0x1800;
	}

	float tangent = y / x;
	short middle = (start + stop) >> 1;
	do {
		if (gTangentTable[middle] > tangent)
			stop = middle;
		else
			start = middle;
		middle = (start + stop) >> 1;
	} while (middle != start);

	return middle;
}
