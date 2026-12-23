#include "dmp3d/dx6/d3denum.h"
#include <ddraw.h>

extern D3DEnum_DriverInfo *g_pFirstDriver;    // 0x00c7c624

// Marks each device that has a mode at the desktop's depth. The devices and modes are not
// declared as types (see d3denum.h).
// FUNCTION: STARFLEETOP 0x006b80c0
void RefreshListForDesktopCompatibility()
{
	LPDIRECTDRAW pDD;
	if (SUCCEEDED(DirectDrawCreate(0, &pDD, 0)))
	{
		DDSURFACEDESC ddsd;
		ddsd.dwSize = sizeof(ddsd);
		pDD->GetDisplayMode(&ddsd);
		pDD->Release();
		DWORD bitCount = ddsd.ddpfPixelFormat.dwRGBBitCount;

		for (D3DEnum_DriverInfo *driver = g_pFirstDriver; driver != 0; driver = driver->field_0x368)
		{
			for (char *device = driver->field_0x364; device != 0; device = *(char **)(device + 0x14c))
			{
				*(int *)(device + 0x13c) = 0;

				for (char *mode = *(char **)(device + 0x148); mode != 0; mode = *(char **)(mode + 0xa4))
				{
					if (*(DWORD *)(mode + 0x54) == bitCount)
						*(int *)(device + 0x13c) = 1;
				}
			}
		}
	}
}
