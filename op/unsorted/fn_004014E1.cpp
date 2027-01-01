#include <windows.h>
#include <string.h>

#include "unsorted/tApp3dBase.h"
#include "unsorted/tGLDC.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tGLSurfMgr.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004014be
void fn_004014be()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008930a8; its name is not known.
// FUNCTION: STARFLEETOP 0x004014cf
tMatrix g_008930a8;

// HYPOTHESIS: the name and return type are not known; clears the window to black and writes the
// text in white at its centre.
// FUNCTION: STARFLEETOP 0x004014e1
void fn_004014e1( HWND window, const char *text )
{
	HDC dc = GetDC( window );
	RECT rect;

	GetClientRect( window, &rect );
	FillRect( dc, &rect, (HBRUSH) GetStockObject( BLACK_BRUSH ) );
	SetTextAlign( dc, TA_CENTER );
	SetBkColor( dc, RGB( 0, 0, 0 ) );
	SetTextColor( dc, RGB( 255, 255, 255 ) );
	TextOut( dc, ( rect.right + rect.left ) / 2, ( rect.bottom + rect.top ) / 2, text, strlen( text ) );
	ReleaseDC( window, dc );
}

class fn_0040163a_Object;
int __fastcall fn_0040163a( fn_0040163a_Object *object );	// a surface's width
int __fastcall fn_0040164c( fn_0040163a_Object *object );	// and its height

// HYPOTHESIS: the text's background and foreground colours; constness is not known.
extern tGLRgbQuad g_00795630;
extern tGLRgbQuad g_00795634;

// Writes the text at the centre of the view's front buffer.
// FUNCTION: STARFLEETOP 0x0040156f
void fn_0040156f( tView3D *view, const char *text )
{
	tGLSurface *surface = view->mGetSurfMgr()->mGetFrontBuffer();
	surface->mLock();

	tGLDC dc;
	dc.mSetSurface( surface );
	dc.mSetTextAlign( 0x3e );
	dc.mSetBgColor( g_00795630 );
	dc.mSetFgColor( g_00795634 );
	dc.mTextOut( fn_0040163a( (fn_0040163a_Object *) surface ) / 2, fn_0040164c( (fn_0040163a_Object *) surface ) / 2, text, -1, 1 );
	surface->mUnlock();
}

// HYPOTHESIS: the class is not known. Only that slot 4 of its vftable returns a rectangle with
// 32-bit sides is shown; slots 0 to 3 are not called here.
class fn_0040163a_Object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual const RECT *vfunction4();
};

// HYPOTHESIS: the rectangle's width, never negative; the object arrives in ecx.
// FUNCTION: STARFLEETOP 0x0040163a
int __fastcall fn_0040163a( fn_0040163a_Object *object )
{
	const RECT *r = object->vfunction4();
	int width = r->right - r->left;
	return width >= 0 ? width : 0;
}

// HYPOTHESIS: the same rectangle's height, never negative; the object arrives in ecx.
// FUNCTION: STARFLEETOP 0x0040164c
int __fastcall fn_0040164c( fn_0040163a_Object *object )
{
	const RECT *r = object->vfunction4();
	int height = r->bottom - r->top;
	return height >= 0 ? height : 0;
}

// HYPOTHESIS: the global's type is not known; only a 32-bit value that is set once is shown.
extern int g_008930ec;

// FUNCTION: STARFLEETOP 0x0040165f
void fn_0040165f( int value )
{
	if( g_008930ec == 0 )
	{
		g_008930ec = value;
	}
}

// HYPOTHESIS: the thread procedure's signature is the one CreateThread requires.
DWORD WINAPI fn_004016a5( LPVOID argument );

// HYPOTHESIS: a flag set before the thread starts, and the thread's handle. The flag is volatile,
// as one shared with a thread: its store stays ahead of the setup of the call's arguments.
extern volatile int g_008930f0;
extern HANDLE g_008930f4;

// FUNCTION: STARFLEETOP 0x00401672
void fn_00401672()
{
	DWORD threadId;

	g_008930f0 = 1;
	g_008930f4 = CreateThread( NULL, 0, fn_004016a5, NULL, 0, &threadId );
}

// HYPOTHESIS: clears the flag that fn_00401672 sets before it starts the thread.
// FUNCTION: STARFLEETOP 0x0040169a
void fn_0040169a()
{
	g_008930f0 = 0;
}

// The thread fn_00401672 starts: until the flag is cleared it blinks a message at the centre of
// the view's front buffer, and adds a second line after about ten seconds.
// HYPOTHESIS: g_008930ec is the view: tApp3dBase::vfunction11 passes its view to fn_0040165f.
// FUNCTION: STARFLEETOP 0x004016a5
DWORD WINAPI fn_004016a5( LPVOID argument )
{
	if( g_008930ec != 0 )
	{
		tGLSurface *surface = ( (tView3D *) g_008930ec )->mGetSurfMgr()->mGetFrontBuffer();
		int ticks = 0;
		int shown = 0;

		while( g_008930f0 )
		{
			surface->mLock();

			tGLDC dc;
			dc.mSetSurface( surface );
			dc.mSetTextAlign( 0x3e );
			dc.mSetBgColor( g_00795630 );
			if( ticks > 6 )
			{
				if( ticks > 20 )
				{
					dc.mSetFgColor( g_00795634 );
					dc.mTextOut( fn_0040163a( (fn_0040163a_Object *) surface ) / 2, fn_0040164c( (fn_0040163a_Object *) surface ) / 2 + 10,
						"It appears that someone lost connection.  This might take a bit...", -1, 1 );
				}
				if( shown )
				{
					dc.mSetFgColor( g_00795634 );
					shown = 0;
				}
				else
				{
					dc.mSetFgColor( g_00795630 );
					shown = 1;
				}
				dc.mTextOut( fn_0040163a( (fn_0040163a_Object *) surface ) / 2, fn_0040164c( (fn_0040163a_Object *) surface ) / 2, "Please Wait", -1, 1 );
			}
			surface->mUnlock();
			Sleep( 500 );
			ticks++;
		}
	}
	return 0;
}
