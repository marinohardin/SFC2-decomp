// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "dmp3d/dx6/d3denum.h"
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
