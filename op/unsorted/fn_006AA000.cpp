// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "dmp3d/dx6/ddraw6.h"
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "dmp3d/dx6/d3denum.h"
#include "unsorted/tParams.h"

// The device records have no name in the evidence: the offsets are d3denum.h's.

// The body at 0x006aad90, which mChooseWindowed inlines and also passes to ChooseDriver.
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
