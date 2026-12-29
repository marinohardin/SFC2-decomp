//	d3denum.h: the list of DirectDraw drivers and their Direct3D devices.
// Evidence:  names and signatures from the SDK's symbols, whose object is d3denum.obj

#ifndef d3denum_h
#define d3denum_h 1

#include <windows.h>
#include <stddef.h>

struct _DDCAPS_DX7;
struct _D3DDeviceDesc;
struct HMONITOR__;    // <windows.h> has HMONITOR only when WINVER asks for a later Windows

// One driver, 0x36c bytes, zeroed and filled by the enumeration callback (0x006b79f0). The
// devices and modes have no name in the evidence, so their pointers are char *. A device is
// walked by 0x006b7900, 0x006b7f20 and 0x006b80c0: +0x10 its GUID's address, +0x138 set for
// hardware, +0x13c set when it can render at the desktop's depth, +0x140 set when chosen for a
// window, +0x148 its first mode, +0x14c the next device. A mode: +0x54 its bits per pixel, +0xa4
// the next mode.
struct D3DEnum_DriverInfo
{
	GUID				field_0x000;
	GUID				*field_0x010;    // field_0x000's address, null for the primary driver
	char				field_0x014[40];    // the description
	char				field_0x03c[40];    // the name
	unsigned long		field_0x064[0x5f];    // the driver's caps: 0x17c, their size, is stored first
	unsigned long		field_0x1e0[0x5f];    // the emulation layer's caps, likewise
	HMONITOR__			*field_0x35c;    // HYPOTHESIS: the callback's last argument
	char				*field_0x360;    // the chosen device
	char				*field_0x364;    // the first device
	D3DEnum_DriverInfo	*field_0x368;    // the next driver
};
typedef char D3DEnum_DriverInfo_size_is_0x36c[ sizeof( D3DEnum_DriverInfo ) == 0x36c ? 1 : -1 ];
typedef char D3DEnum_DriverInfo_field_0x35c_is_0x35c[ offsetof( D3DEnum_DriverInfo, field_0x35c ) == 0x35c ? 1 : -1 ];

HRESULT D3DEnum_EnumerateDevices(HRESULT (*confirm)(_DDCAPS_DX7 *, _D3DDeviceDesc *));    // 0x006b7980
void D3DEnum_FreeResources();    // 0x006b7900
HRESULT D3DEnum_SelectDefaultDriver(DWORD flags);    // 0x006b7f20
D3DEnum_DriverInfo *D3DEnum_GetFirstDriver();    // 0x006b8160

// Static in the SDK's object; declared here because op/ holds its caller (0x006b7f20) and its
// body in two units, fn_006B7000.cpp and tView3DExt_006B80C0.cpp.
void RefreshListForDesktopCompatibility();    // 0x006b80c0

#endif
