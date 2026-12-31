// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "dmp3d/dx6/d3denum.h"
#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tParams.h"

// The device and mode records have no name in the evidence: the offsets are d3denum.h's. A mode's
// +0x08 and +0x0c are its height and width.

// FUNCTION: STARFLEETOP 0x006ab280
unsigned char CanRenderAtModeHW( D3DEnum_DriverInfo *driver, tParams &params )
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
					params.field_08 = mode;
					params.field_04 = device;
					return 1;
				}
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006ab2f0
unsigned char CanRenderAtMode( D3DEnum_DriverInfo *driver, tParams &params )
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
				params.field_08 = mode;
				params.field_04 = device;
				return 1;
			}
		}
	}
	return 0;
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global tMatrix at 0x00c7c2a8, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006ab360
tMatrix g_00c7c2a8;

// FUNCTION: STARFLEETOP 0x006ab380
void tD3DViewMgr::tD3DBatch::mRealFlush()
{
	if ( field_1cc0 )
	{
		switch ( field_1cbc )
		{
		case 4:
			field_1cc0->vtbl->DrawIndexedPrimitive( field_1cc0, 4, 0x1c4, field_0000, field_1cb0, field_1b00, field_1cb4 * 3, 0x1c );
			break;
		case 1:
			field_1cc0->vtbl->DrawPrimitive( field_1cc0, 1, 0x1c4, field_0000, field_1cb0, 0x1c );
			break;
		}
	}
	field_1cb0 = 0;
	field_1cb4 = 0;
	field_1cb8 = field_0000;
	field_1cbc = -1;
}

// HYPOTHESIS: a global tMatrix at 0x00c7c2f0, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006abdc0
tMatrix g_00c7c2f0;

// HYPOTHESIS: a global tMatrix at 0x00c7c338, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x006abde0
tMatrix g_00c7c338;
