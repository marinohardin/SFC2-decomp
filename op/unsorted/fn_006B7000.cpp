#include "dmp3d/dx6/d3denum.h"
#include <ddraw.h>

typedef BOOL (WINAPI *tEnumCallbackEx)(GUID *, char *, char *, void *, HMONITOR__ *);
typedef HRESULT (WINAPI *tDirectDrawEnumerateEx)(tEnumCallbackEx, void *, DWORD);

extern HRESULT (*g_fnAppConfirmFn)(_DDCAPS_DX7 *, _D3DDeviceDesc *);    // 0x00c7c630
extern int g_bRefRastEnumerated;    // 0x00c7c61c
extern D3DEnum_DriverInfo *g_pFirstDriver;    // 0x00c7c624

BOOL WINAPI DirectDrawEnumCallbackEx(GUID *guid, char *description, char *name, void *context, HMONITOR__ *monitor);    // 0x006b79f0
BOOL WINAPI DirectDrawEnumCallback(GUID *guid, char *description, char *name, void *context);    // 0x006b7f00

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

// HYPOTHESIS: 7 is the three DDENUM_ flags (attached secondary, detached secondary, non-display)
// and 0x81000004 an error code of this module; neither has a name in the evidence.
// FUNCTION: STARFLEETOP 0x006b7980
HRESULT D3DEnum_EnumerateDevices(HRESULT (*confirm)(_DDCAPS_DX7 *, _D3DDeviceDesc *))
{
	g_fnAppConfirmFn = confirm;
	g_bRefRastEnumerated = 0;

	HMODULE library = GetModuleHandleA("DDRAW.DLL");
	if (library == 0)
		return 0x81000004;

	tDirectDrawEnumerateEx enumerateEx = (tDirectDrawEnumerateEx)GetProcAddress(library, "DirectDrawEnumerateExA");
	if (enumerateEx != 0)
		enumerateEx(DirectDrawEnumCallbackEx, 0, 7);
	else
		DirectDrawEnumerateA(DirectDrawEnumCallback, 0);

	return D3DEnum_SelectDefaultDriver(0);
}
