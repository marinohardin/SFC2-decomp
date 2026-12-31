// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "dmp3d/dx6/ddraw6.h"
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "dmp3d/dx6/d3denum.h"
#include "unsorted/tParams.h"

// The device records have no name in the evidence: the offsets are d3denum.h's.

// Their bodies are below, in address order; mChooseWindowed inlines them.
inline unsigned char CanWindowAndHardware( D3DEnum_DriverInfo *driver, tParams &params );
inline unsigned char CanWindow( D3DEnum_DriverInfo *driver, tParams &params );

// FUNCTION: STARFLEETOP 0x006aa7a0
unsigned char tD3DViewMgr::mChooseWindowed( HWND__ *hWnd, _GUID **hDriverGUID, _GUID **hDeviceGUID )
{
	LPDIRECTDRAW pDD;
	if ( FAILED( DirectDrawCreate( NULL, &pDD, NULL ) ) )
		return 0;

	DDSURFACEDESC ddsd;
	ddsd.dwSize = sizeof( ddsd );
	pDD->GetDisplayMode( &ddsd );
	pDD->Release();
	if ( ddsd.ddpfPixelFormat.dwRGBBitCount < 16 )
		return 0;

	tParams chosen = { 0, 0, 0, 0, 0, 0 };

	if ( FAILED( D3DEnum_EnumerateDevices( NULL ) ) )
		return 0;

	D3DEnum_DriverInfo *first = D3DEnum_GetFirstDriver();
	if ( first )
	{
		D3DEnum_DriverInfo *driver;
		int index = field_0x774;
		if ( index >= 0 )
		{
			*hDriverGUID = 0;
			*hDeviceGUID = 0;
			for ( driver = first; driver; driver = driver->field_0x368, index-- )
			{
				if ( index == 0 )
				{
					for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
					{
						if ( *(int *)( device + 0x138 ) )
						{
							if ( driver->field_0x010 )
							{
								field_7f68 = *driver->field_0x010;
								*hDriverGUID = &field_7f68;
							}
							if ( *(GUID **)( device + 0x10 ) )
							{
								field_7f78 = **(GUID **)( device + 0x10 );
								*hDeviceGUID = &field_7f78;
							}
						}
					}
					break;
				}
			}
			if ( index == 0 )
			{
				D3DEnum_FreeResources();
				return 1;
			}
		}

		int count = 0;
		for ( driver = first; driver; driver = driver->field_0x368 )
		{
			if ( CanWindowAndHardware( driver, chosen ) )
				count++;
		}
		if ( count > 1 )
			CanWindowAndHardware( ChooseDriver( hWnd, first, CanWindowAndHardware, chosen ), chosen );

		if ( !chosen.field_00 || !chosen.field_04 )
		{
			count = 0;
			for ( driver = first; driver; driver = driver->field_0x368 )
			{
				if ( CanWindow( driver, chosen ) )
					count++;
			}
			if ( count > 1 )
				CanWindow( ChooseDriver( hWnd, first, CanWindow, chosen ), chosen );
		}

		if ( chosen.field_00 && chosen.field_04 )
		{
			if ( chosen.field_00->field_0x010 )
			{
				field_7f68 = *chosen.field_00->field_0x010;
				*hDriverGUID = &field_7f68;
			}
			else
				*hDriverGUID = 0;

			if ( *(GUID **)( chosen.field_04 + 0x10 ) )
			{
				field_7f78 = **(GUID **)( chosen.field_04 + 0x10 );
				*hDeviceGUID = &field_7f78;
			}
			else
				*hDeviceGUID = 0;

			D3DEnum_FreeResources();
			return 1;
		}
	}
	D3DEnum_FreeResources();
	return 0;
}

int __stdcall fn_006aad20( HWND__ *hDlg, unsigned int msg, unsigned int wParam, long lParam );    // 0x006aad20

// Copies a string into a dialog template as wide characters, terminated, and moves past it.
// HYPOTHESIS: the four copies in ChooseDriver may have been written out; no body of it is in the exe.
inline void AddString( WORD *&p, const char *text )
{
	int length = strlen( text );
	length = MultiByteToWideChar( CP_ACP, 0, text, length, (LPWSTR)p, length );
	p[length] = 0;
	p += length + 1;
}

// FUNCTION: STARFLEETOP 0x006aab00
D3DEnum_DriverInfo *ChooseDriver( HWND__ *hWnd, D3DEnum_DriverInfo *pFirstDriver,
	unsigned char (*func)( D3DEnum_DriverInfo *, tParams & ), tParams &params )
{
	DLGTEMPLATE *dialog = (DLGTEMPLATE *)new char[900];
	if ( !dialog )
		return pFirstDriver;
	memset( dialog, 0, 900 );

	dialog->style = DS_MODALFRAME | DS_NOIDLEMSG |DS_SETFOREGROUND | DS_3DLOOK | DS_SETFONT | DS_CENTER | WS_POPUP | WS_VISIBLE | WS_CAPTION | WS_SYSMENU;
	dialog->dwExtendedStyle = 0;
	dialog->cdit = 0;
	dialog->x = 0;
	dialog->y = 0;
	dialog->cx = 185;
	dialog->cy = 14;

	WORD *p = (WORD *)( dialog + 1 );
	*p++ = 0;
	*p++ = 0;
	AddString( p, "Choose a Display" );
	*p++ = 8;
	AddString( p, "Arial" );

	int y = 7;
	D3DEnum_DriverInfo *pDriver = pFirstDriver;
	for ( int i = 0; pDriver; pDriver = pDriver->field_0x368, i++ )
	{
		if ( func( pDriver, params ) )
		{
			const char *description = pDriver->field_0x014;
			p = (WORD *)( ( (DWORD)p + 3 ) & ~3 );
			DLGITEMTEMPLATE *item = (DLGITEMTEMPLATE *)p;
			item->style = WS_CHILD | WS_VISIBLE | WS_TABSTOP;
			item->dwExtendedStyle = 0;
			item->x = 7;
			item->y = y;
			item->cx = 171;
			item->cy = 14;
			item->id = 10000 + i;
			p = (WORD *)( item + 1 );
			AddString( p, "BUTTON" );
			AddString( p, description );
			p++;    // no creation data

			y += 17;
			dialog->cy += 17;
			dialog->cdit++;
		}
	}

	HINSTANCE hInstance = (HINSTANCE)GetWindowLong( hWnd, GWL_HINSTANCE );
	int result = DialogBoxIndirectParam( hInstance, dialog, NULL, (DLGPROC)fn_006aad20, 0 );
	delete dialog;
	GetLastError();

	pDriver = NULL;
	if ( result >= 10000 )
	{
		pDriver = pFirstDriver;
		for ( int j = 10000; j < result && pDriver; j++ )
			pDriver = pDriver->field_0x368;
	}
	if ( !pDriver )
		pDriver = pFirstDriver;
	return pDriver;
}

// FUNCTION: STARFLEETOP 0x006aad20
int __stdcall fn_006aad20( HWND__ *hDlg, unsigned int msg, unsigned int wParam, long lParam )
{
	if ( msg == WM_INITDIALOG )
	{
		HMENU menu = GetSystemMenu( hDlg, FALSE );
		if ( menu )
			DeleteMenu( menu, SC_CLOSE, MF_BYCOMMAND );
		return 1;
	}
	if ( msg == WM_COMMAND && HIWORD( wParam ) == 0 && LOWORD( wParam ) >= 10000 )
	{
		EndDialog( hDlg, LOWORD( wParam ) );
		return 1;
	}
	return 0;
}

// The body at 0x006aad90, which mChooseWindowed inlines and also passes to ChooseDriver.
// FUNCTION: STARFLEETOP 0x006aad90
inline unsigned char CanWindowAndHardware( D3DEnum_DriverInfo *driver, tParams &params )
{
	for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
	{
		if ( *(int *)( device + 0x138 ) && *(int *)( device + 0x140 ) )
		{
			params.field_00 = driver;
			params.field_04 = device;
			params.field_08 = 0;
			return 1;
		}
	}
	return 0;
}

// The body at 0x006aade0, likewise.
// FUNCTION: STARFLEETOP 0x006aade0
inline unsigned char CanWindow( D3DEnum_DriverInfo *driver, tParams &params )
{
	for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
	{
		if ( *(int *)( device + 0x140 ) )
		{
			params.field_00 = driver;
			params.field_04 = device;
			params.field_08 = 0;
			return 1;
		}
	}
	return 0;
}

// MATCH-ONLY: the original inlines CanRenderAtModeHW (0x006ab280) and CanRenderAtMode (0x006ab2f0)
// in mChooseFullscreen. Their claimed bodies are in fn_006AB000.cpp, so these repeat them for the
// inlined calls alone.
inline unsigned char InlinedCanRenderAtModeHW( D3DEnum_DriverInfo *driver, tParams &params )
{
	for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
	{
		if ( *(int *)( device + 0x138 ) )
		{
			for ( char *mode = *(char **)( device + 0x148 ); mode; mode = *(char **)( mode + 0xa4 ) )
			{
				if ( *(unsigned long *)( mode + 0x54 ) == params.field_14
					&& *(unsigned long *)( mode + 0x0c ) == params.field_0c
					&& *(unsigned long *)( mode + 0x08 ) == params.field_10 )
				{
					params.field_00 = driver;
					params.field_04 = device;
					params.field_08 = mode;
					return 1;
				}
			}
		}
	}
	return 0;
}

inline unsigned char InlinedCanRenderAtMode( D3DEnum_DriverInfo *driver, tParams &params )
{
	for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
	{
		for ( char *mode = *(char **)( device + 0x148 ); mode; mode = *(char **)( mode + 0xa4 ) )
		{
			if ( *(unsigned long *)( mode + 0x54 ) == params.field_14
				&& *(unsigned long *)( mode + 0x0c ) == params.field_0c
				&& *(unsigned long *)( mode + 0x08 ) == params.field_10 )
			{
				params.field_00 = driver;
				params.field_04 = device;
				params.field_08 = mode;
				return 1;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006aae20
unsigned char tD3DViewMgr::mChooseFullscreen( HWND__ *hWnd, _GUID **hDriverGUID, _GUID **hDeviceGUID,
	_DDSURFACEDESC2 **hMode, unsigned long width, unsigned long height, unsigned long bpp )
{
	tParams chosen;
	// MATCH-ONLY: this store is dead and leaves no instruction. It makes the compiler meet field_14
	// first, which gives the inlined loops below the original's registers.
	chosen.field_14 = 0;
	chosen.field_00 = 0;
	chosen.field_04 = 0;
	chosen.field_08 = 0;
	chosen.field_0c = width;
	chosen.field_10 = height;
	chosen.field_14 = bpp;

	if ( FAILED( D3DEnum_EnumerateDevices( NULL ) ) )
		return 0;

	D3DEnum_DriverInfo *first = D3DEnum_GetFirstDriver();
	if ( first )
	{
		D3DEnum_DriverInfo *driver;
		int index = field_0x774;
		if ( index >= 0 )
		{
			*hDriverGUID = 0;
			*hDeviceGUID = 0;
			*hMode = 0;
			for ( driver = first; driver; driver = driver->field_0x368, index-- )
			{
				if ( index == 0 )
				{
					for ( char *device = driver->field_0x364; device; device = *(char **)( device + 0x14c ) )
					{
						if ( *(int *)( device + 0x138 ) )
						{
							if ( driver->field_0x010 )
							{
								field_7f68 = *driver->field_0x010;
								*hDriverGUID = &field_7f68;
							}
							if ( *(GUID **)( device + 0x10 ) )
							{
								field_7f78 = **(GUID **)( device + 0x10 );
								*hDeviceGUID = &field_7f78;
							}
							for ( char *mode = *(char **)( device + 0x148 ); mode; mode = *(char **)( mode + 0xa4 ) )
							{
								if ( *(unsigned long *)( mode + 0x0c ) == width
									&& *(unsigned long *)( mode + 0x08 ) == height
									&& *(unsigned long *)( mode + 0x54 ) == bpp )
								{
									*(DDSURFACEDESC2 *)field_7f88 = *(DDSURFACEDESC2 *)mode;
									*hMode = (DDSURFACEDESC2 *)field_7f88;
								}
							}
						}
					}
					break;
				}
			}
			if ( index == 0 )
			{
				D3DEnum_FreeResources();
				return 1;
			}
		}

		int count = 0;
		for ( driver = first; driver; driver = driver->field_0x368 )
		{
			if ( InlinedCanRenderAtModeHW( driver, chosen ) )
				count++;
		}
		if ( count > 1 )
			InlinedCanRenderAtModeHW( ChooseDriver( hWnd, first, CanRenderAtModeHW, chosen ), chosen );

		if ( !chosen.field_00 || !chosen.field_04 )
		{
			count = 0;
			for ( driver = first; driver; driver = driver->field_0x368 )
			{
				if ( InlinedCanRenderAtMode( driver, chosen ) )
					count++;
			}
			if ( count > 1 )
				InlinedCanRenderAtMode( ChooseDriver( hWnd, first, CanRenderAtMode, chosen ), chosen );
		}

		if ( chosen.field_00 && chosen.field_04 )
		{
			if ( chosen.field_00->field_0x010 )
			{
				field_7f68 = *chosen.field_00->field_0x010;
				*hDriverGUID = &field_7f68;
			}
			else
				*hDriverGUID = 0;

			if ( *(GUID **)( chosen.field_04 + 0x10 ) )
			{
				field_7f78 = **(GUID **)( chosen.field_04 + 0x10 );
				*hDeviceGUID = &field_7f78;
			}
			else
				*hDeviceGUID = 0;

			if ( chosen.field_08 )
			{
				*(DDSURFACEDESC2 *)field_7f88 = *(DDSURFACEDESC2 *)chosen.field_08;
				*hMode = (DDSURFACEDESC2 *)field_7f88;
			}
			else
				*hMode = 0;

			D3DEnum_FreeResources();
			return 1;
		}
	}
	D3DEnum_FreeResources();
	return 0;
}
