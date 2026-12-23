#include "dmp3d/dx6/d3denum.h"

extern D3DEnum_DriverInfo *g_pFirstDriver;    // 0x00c7c624

// The devices and modes are not declared as types; a device's first mode is at +0x148 and the
// next device at +0x14c, and a mode's next one at +0xa4.
// FUNCTION: STARFLEETOP 0x006b7900
void D3DEnum_FreeResources()
{
	D3DEnum_DriverInfo *driver;

	while ((driver = g_pFirstDriver) != 0)
	{
		g_pFirstDriver = driver->field_0x368;

		char *device;
		while ((device = driver->field_0x364) != 0)
		{
			driver->field_0x364 = *(char **)(device + 0x14c);

			char *mode;
			while ((mode = *(char **)(device + 0x148)) != 0)
			{
				*(char **)(device + 0x148) = *(char **)(mode + 0xa4);
				delete mode;
			}
			delete device;
		}
		delete driver;
	}
}
