#include "dmp3d/dx6/d3denum.h"
#include <ddraw.h>
#include <d3d.h>
#include <stdio.h>
#include "dmp3d/dx6/ddraw6.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/fn_006B7000.h"

typedef BOOL (WINAPI *tEnumCallbackEx)(GUID *, char *, char *, void *, HMONITOR__ *);
typedef HRESULT (WINAPI *tDirectDrawEnumerateEx)(tEnumCallbackEx, void *, DWORD);

extern HRESULT (*g_fnAppConfirmFn)(_DDCAPS_DX7 *, _D3DDeviceDesc *);    // 0x00c7c630
extern int g_bRefRastEnumerated;    // 0x00c7c61c
extern D3DEnum_DriverInfo *g_pFirstDriver;    // 0x00c7c624
extern D3DEnum_DriverInfo *g_pCurrentDriver;    // 0x00c7c62c
extern LPDIRECTDRAW2 g_pDD;    // 0x00c7c618
EXTERN_C const GUID IID_IDirectDraw4;    // the toolchain's ddraw.h predates it
EXTERN_C const GUID IID_IDirect3D3;    // likewise d3d.h
EXTERN_C const GUID IID_IDirect3DRefDevice;    // likewise
EXTERN_C const GUID IID_IDirect3DNullDevice;    // likewise
extern int g_bDevicesEnumerated;    // 0x00c7c620

HRESULT WINAPI Enum3DDevicesCallback(GUID *guid, char *description, char *name, _D3DDeviceDesc *halDesc, _D3DDeviceDesc *helDesc, void *context);    // 0x006b7b80
HRESULT WINAPI EnumDisplayModesCallback(DDSURFACEDESC2 *desc, void *context);    // 0x006b7dd0, named in the SDK's d3denum.obj

BOOL WINAPI DirectDrawEnumCallbackEx(GUID *guid, char *description, char *name, void *context, HMONITOR__ *monitor);    // 0x006b79f0
BOOL WINAPI DirectDrawEnumCallback(GUID *guid, char *description, char *name, void *context);    // 0x006b7f00

// HYPOTHESIS: 0x006b70d0 inlines these two clamps, taken to be these members; the out-of-line copies are 0x006a2220 and 0x006a2240.
inline int tGLRectI::mWidth() const
{
	int width = right - left;
	return width < 0 ? 0 : width;
}

inline int tGLRectI::mHeight() const
{
	int height = bottom - top;
	return height < 0 ? 0 : height;
}

// A row is a list of runs. A run's first byte holds its length in the low six bits; 0x80 marks a
// transparent run, 0x40 a run of one repeated pixel, which follows the byte.
// FUNCTION: STARFLEETOP 0x006b70d0
void Draw8BitRunLenSpriteTo8BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows)
{
	tGLRectI srcRect;
	tGLRectI clipSrc;

	x -= srcX;
	y -= srcY;

	srcRect.left = srcX;
	srcRect.right = srcX + width;
	srcRect.top = srcY;
	srcRect.bottom = srcY + height;

	clipSrc.left = clip.left - x;
	clipSrc.top = clip.top - y;
	clipSrc.right = clipSrc.left + clip.mWidth();
	clipSrc.bottom = clipSrc.top + clip.mHeight();

	if (srcRect.left < clipSrc.left)
		srcRect.left = clipSrc.left;
	if (srcRect.top < clipSrc.top)
		srcRect.top = clipSrc.top;
	if (srcRect.right > clipSrc.right)
		srcRect.right = clipSrc.right;
	if (srcRect.bottom > clipSrc.bottom)
		srcRect.bottom = clipSrc.bottom;

	if (srcRect.left < srcRect.right && srcRect.top < srcRect.bottom)
	{
		bits = (unsigned char *)bits + ((srcRect.top + y) * pitch + x);
		const unsigned char *const *row = (const unsigned char *const *)rows + srcRect.top;
		for (int i = srcRect.top; i < srcRect.bottom; i++)
		{
			const unsigned char *data = *row++;
			int pos = 0;
			unsigned char *dst = (unsigned char *)bits;
			while (pos < srcRect.right)
			{
				unsigned char code = *data++;
				bool repeat = (code & 0x40) != 0;
				int length = code & 0x3f;
				bool transparent = (code & 0x80) != 0;
				if (pos + length <= srcRect.left)
				{
					if (!repeat)
						data += length;
					else if (!transparent)
						data++;
					dst += length;
				}
				else if (transparent)
				{
					dst += length;
				}
				else
				{
					int skip;
					if (pos < srcRect.left)
						skip = srcRect.left - pos;
					else
						skip = 0;
					dst += skip;
					int count;
					if (pos + length <= srcRect.right)
						count = length - skip;
					else
						count = srcRect.right - skip - pos;
					if (repeat)
					{
						unsigned char pixel = *data++;
						while (count-- > 0)
							*dst++ = pixel;
					}
					else
					{
						data += skip;
						while (count-- > 0)
							*dst++ = *data++;
					}
				}
				pos += length;
			}
			bits = (unsigned char *)bits + pitch;
		}
	}
}

// The 16-bit form of the same runs: the length is the low fourteen bits, 0x8000 marks a transparent
// run, 0x4000 a repeated pixel.
// FUNCTION: STARFLEETOP 0x006b72c0
void Draw16BitRunLenSpriteTo16BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows)
{
	tGLRectI srcRect;
	tGLRectI clipSrc;

	x -= srcX;
	y -= srcY;

	srcRect.left = srcX;
	srcRect.right = srcX + width;
	srcRect.top = srcY;
	srcRect.bottom = srcY + height;

	clipSrc.left = clip.left - x;
	clipSrc.top = clip.top - y;
	clipSrc.right = clipSrc.left + clip.mWidth();
	clipSrc.bottom = clipSrc.top + clip.mHeight();

	if (srcRect.left < clipSrc.left)
		srcRect.left = clipSrc.left;
	if (srcRect.top < clipSrc.top)
		srcRect.top = clipSrc.top;
	if (srcRect.right > clipSrc.right)
		srcRect.right = clipSrc.right;
	if (srcRect.bottom > clipSrc.bottom)
		srcRect.bottom = clipSrc.bottom;

	if (srcRect.left < srcRect.right && srcRect.top < srcRect.bottom)
	{
		bits = (unsigned char *)bits + ((srcRect.top + y) * pitch + x * 2);
		const unsigned short *const *row = (const unsigned short *const *)rows + srcRect.top;
		for (int i = srcRect.top; i < srcRect.bottom; i++)
		{
			const unsigned short *data = *row++;
			int pos = 0;
			unsigned short *dst = (unsigned short *)bits;
			while (pos < srcRect.right)
			{
				unsigned short code = *data++;
				bool repeat = (code & 0x4000) != 0;
				int length = code & 0x3fff;
				bool transparent = (code & 0x8000) != 0;
				if (pos + length <= srcRect.left)
				{
					if (!repeat)
						data += length;
					else if (!transparent)
						data++;
					dst += length;
				}
				else if (transparent)
				{
					dst += length;
				}
				else
				{
					int skip;
					if (pos < srcRect.left)
						skip = srcRect.left - pos;
					else
						skip = 0;
					dst += skip;
					int count;
					if (pos + length <= srcRect.right)
						count = length - skip;
					else
						count = srcRect.right - skip - pos;
					if (repeat)
					{
						unsigned short pixel = *data++;
						while (count-- > 0)
							*dst++ = pixel;
					}
					else
					{
						data += skip;
						while (count-- > 0)
							*dst++ = *data++;
					}
				}
				pos += length;
			}
			bits = (unsigned char *)bits + pitch;
		}
	}
}

// The 24-bit form: the run byte of the 8-bit form, with three bytes to a pixel.
// HYPOTHESIS: the repeated pixel is a three-byte struct on the stack; RGBTRIPLE is a guess at its type.
// FUNCTION: STARFLEETOP 0x006b74e0
void Draw24BitRunLenSpriteTo24BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows)
{
	tGLRectI srcRect;
	tGLRectI clipSrc;

	x -= srcX;
	y -= srcY;

	srcRect.left = srcX;
	srcRect.right = srcX + width;
	srcRect.top = srcY;
	srcRect.bottom = srcY + height;

	clipSrc.left = clip.left - x;
	clipSrc.top = clip.top - y;
	clipSrc.right = clipSrc.left + clip.mWidth();
	clipSrc.bottom = clipSrc.top + clip.mHeight();

	if (srcRect.left < clipSrc.left)
		srcRect.left = clipSrc.left;
	if (srcRect.top < clipSrc.top)
		srcRect.top = clipSrc.top;
	if (srcRect.right > clipSrc.right)
		srcRect.right = clipSrc.right;
	if (srcRect.bottom > clipSrc.bottom)
		srcRect.bottom = clipSrc.bottom;

	if (srcRect.left < srcRect.right && srcRect.top < srcRect.bottom)
	{
		bits = (unsigned char *)bits + ((srcRect.top + y) * pitch + x * 3);
		const unsigned char *const *row = (const unsigned char *const *)rows + srcRect.top;
		for (int i = srcRect.top; i < srcRect.bottom; i++)
		{
			const unsigned char *data = *row++;
			int pos = 0;
			unsigned char *dst = (unsigned char *)bits;
			while (pos < srcRect.right)
			{
				unsigned char code = *data++;
				int length = code & 0x3f;
				bool repeat = (code & 0x40) != 0;
				bool transparent = (code & 0x80) != 0;
				if (pos + length <= srcRect.left)
				{
					if (!repeat)
						data += length * 3;
					else if (!transparent)
						data += 3;
					dst += length * 3;
				}
				else if (transparent)
				{
					dst += length * 3;
				}
				else
				{
					int skip;
					if (pos < srcRect.left)
						skip = srcRect.left - pos;
					else
						skip = 0;
					dst += skip * 3;
					int count;
					if (pos + length <= srcRect.right)
						count = length - skip;
					else
						count = srcRect.right - skip - pos;
					if (repeat)
					{
						RGBTRIPLE pixel;
						pixel.rgbtBlue = data[0];
						pixel.rgbtGreen = data[1];
						pixel.rgbtRed = data[2];
						data += 3;
						while (count-- > 0)
						{
							dst[0] = pixel.rgbtBlue;
							dst[1] = pixel.rgbtGreen;
							dst[2] = pixel.rgbtRed;
							dst += 3;
						}
					}
					else
					{
						data += skip * 3;
						while (count-- > 0)
						{
							dst[0] = data[0];
							dst[1] = data[1];
							dst[2] = data[2];
							data += 3;
							dst += 3;
						}
					}
				}
				pos += length;
			}
			bits = (unsigned char *)bits + pitch;
		}
	}
}

// The 32-bit form: the length is the low thirty bits, 0x80000000 marks a transparent run,
// 0x40000000 a repeated pixel.
// FUNCTION: STARFLEETOP 0x006b7700
void Draw32BitRunLenSpriteTo32BitSurface(tGLRectI clip, void *bits, long pitch, int x, int y, int srcX, int srcY, int width, int height, const void *rows)
{
	tGLRectI srcRect;
	tGLRectI clipSrc;

	x -= srcX;
	y -= srcY;

	srcRect.left = srcX;
	srcRect.right = srcX + width;
	srcRect.top = srcY;
	srcRect.bottom = srcY + height;

	clipSrc.left = clip.left - x;
	clipSrc.top = clip.top - y;
	clipSrc.right = clipSrc.left + clip.mWidth();
	clipSrc.bottom = clipSrc.top + clip.mHeight();

	if (srcRect.left < clipSrc.left)
		srcRect.left = clipSrc.left;
	if (srcRect.top < clipSrc.top)
		srcRect.top = clipSrc.top;
	if (srcRect.right > clipSrc.right)
		srcRect.right = clipSrc.right;
	if (srcRect.bottom > clipSrc.bottom)
		srcRect.bottom = clipSrc.bottom;

	if (srcRect.left < srcRect.right && srcRect.top < srcRect.bottom)
	{
		bits = (unsigned char *)bits + ((srcRect.top + y) * pitch + x * 4);
		const unsigned int *const *row = (const unsigned int *const *)rows + srcRect.top;
		for (int i = srcRect.top; i < srcRect.bottom; i++)
		{
			const unsigned int *data = *row++;
			int pos = 0;
			unsigned int *dst = (unsigned int *)bits;
			while (pos < srcRect.right)
			{
				unsigned int code = *data++;
				bool repeat = (code & 0x40000000) != 0;
				int length = code & 0x3fffffff;
				bool transparent = (code & 0x80000000) != 0;
				if (pos + length <= srcRect.left)
				{
					if (!repeat)
						data += length;
					else if (!transparent)
						data++;
					dst += length;
				}
				else if (transparent)
				{
					dst += length;
				}
				else
				{
					int skip;
					if (pos < srcRect.left)
						skip = srcRect.left - pos;
					else
						skip = 0;
					dst += skip;
					int count;
					if (pos + length <= srcRect.right)
						count = length - skip;
					else
						count = srcRect.right - skip - pos;
					if (repeat)
					{
						unsigned int pixel = *data++;
						while (count-- > 0)
							*dst++ = pixel;
					}
					else
					{
						data += skip;
						while (count-- > 0)
							*dst++ = *data++;
					}
				}
				pos += length;
			}
			bits = (unsigned char *)bits + pitch;
		}
	}
}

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

// Adds a driver to the list when it has at least one usable device; the primary driver, which has
// no GUID, becomes the current one.
// HYPOTHESIS: the original asks for the DirectX 6 interfaces, which the toolchain's headers predate;
// the DirectX 5 ones used here have the same methods in the slots called.
// FUNCTION: STARFLEETOP 0x006b79f0
BOOL WINAPI DirectDrawEnumCallbackEx(GUID *guid, char *description, char *name, void *context, HMONITOR__ *monitor)
{
	LPDIRECTDRAW pDD;
	if (FAILED(DirectDrawCreate(guid, &pDD, 0)))
		return 1;

	if (FAILED(pDD->QueryInterface(IID_IDirectDraw4, (void **)&g_pDD)))
	{
		pDD->Release();
		return 1;
	}
	pDD->Release();

	LPDIRECT3D2 pD3D;
	if (FAILED(g_pDD->QueryInterface(IID_IDirect3D3, (void **)&pD3D)))
	{
		g_pDD->Release();
		return 1;
	}

	D3DEnum_DriverInfo *driver = new D3DEnum_DriverInfo;
	if (driver == 0)
		return 0;

	ZeroMemory(driver, sizeof(D3DEnum_DriverInfo));
	if (guid != 0)
	{
		driver->field_0x000 = *guid;
		driver->field_0x010 = &driver->field_0x000;
	}
	strncpy(driver->field_0x014, description, 39);
	strncpy(driver->field_0x03c, name, 39);
	driver->field_0x35c = monitor;

	driver->field_0x064[0] = sizeof(driver->field_0x064);
	driver->field_0x1e0[0] = sizeof(driver->field_0x1e0);
	g_pDD->GetCaps((LPDDCAPS)driver->field_0x064, (LPDDCAPS)driver->field_0x1e0);

	pD3D->EnumDevices(Enum3DDevicesCallback, driver);

	if (driver->field_0x364 != 0)
	{
		D3DEnum_DriverInfo **link = &g_pFirstDriver;
		while (*link != 0)
			link = &(*link)->field_0x368;
		*link = driver;

		if (guid == 0)
			g_pCurrentDriver = driver;
	}
	else
	{
		delete driver;
	}

	pD3D->Release();
	g_pDD->Release();
	return 1;
}

// Adds a device to the driver passed as the context, unless it has no display mode it can use. The
// null device is passed over, and so is a software device of any driver but the primary one.
// A device is 0x150 bytes: +0x14 its name, +0x3c its description, 0xfc bytes in DirectX 6.
// FUNCTION: STARFLEETOP 0x006b7b80
HRESULT WINAPI Enum3DDevicesCallback(GUID *guid, char *description, char *name, _D3DDeviceDesc *halDesc, _D3DDeviceDesc *helDesc, void *context)
{
	D3DEnum_DriverInfo *driver = (D3DEnum_DriverInfo *)context;

	if (guid == 0 || halDesc == 0 || helDesc == 0 || driver == 0)
		return 0;

	if (*guid == IID_IDirect3DNullDevice)
		return 1;

	g_bDevicesEnumerated = 1;

	BOOL hardware = halDesc->dwFlags != 0;
	_D3DDeviceDesc *desc = hardware ? halDesc : helDesc;

	if (driver->field_0x010 != 0 && !hardware)
		return 1;

	if (g_fnAppConfirmFn != 0 && FAILED(g_fnAppConfirmFn((_DDCAPS_DX7 *)driver->field_0x064, desc)))
		return 1;

	char *device = new char[0x150];
	if (device == 0)
		return 0;

	ZeroMemory(device, 0x150);
	*(GUID *)device = *guid;
	*(GUID **)(device + 0x10) = (GUID *)device;
	strncpy(device + 0x14, name, 39);
	memcpy(device + 0x3c, desc, 0xfc);
	*(BOOL *)(device + 0x138) = hardware;

	if (hardware)
		driver->field_0x360 = device;
	else if (driver->field_0x360 == 0 && (helDesc->dcmColorModel & D3DCOLOR_RGB))
		driver->field_0x360 = device;

	g_pDD->EnumDisplayModes(0, 0, device, (LPDDENUMMODESCALLBACK)EnumDisplayModesCallback);

	DDSURFACEDESC2 desktop;
	desktop.dwSize = sizeof(desktop);
	g_pDD->GetDisplayMode((LPDDSURFACEDESC)&desktop);
	DWORD desktopDepth = desktop.ddpfPixelFormat.dwRGBBitCount;

	if (driver->field_0x064[2] & 0x80000)
	{
		for (char *mode = *(char **)(device + 0x148); mode != 0; mode = *(char **)(mode + 0xa4))
		{
			if (((DDSURFACEDESC2 *)mode)->ddpfPixelFormat.dwRGBBitCount == desktopDepth)
			{
				*(BOOL *)(device + 0x13c) = TRUE;
				if (driver->field_0x010 == 0)
					*(BOOL *)(device + 0x140) = TRUE;
			}
		}
	}

	if (*(char **)(device + 0x148) != 0)
	{
		char **link = &driver->field_0x364;
		while (*link != 0)
			link = (char **)(*link + 0x14c);
		*link = device;
	}
	else
	{
		delete device;
	}

	if (*guid == IID_IDirect3DRefDevice)
		g_bRefRastEnumerated = 1;

	return 1;
}

// Adds a display mode to the device passed as the context, when the device can render at the
// mode's depth. A mode is 0xa8 bytes: the surface description, +0x7c its text, +0xa4 the next.
// The device's mode at +0x144 is 640 x 480 x 16, or else the first one.
// FUNCTION: STARFLEETOP 0x006b7dd0
HRESULT WINAPI EnumDisplayModesCallback(DDSURFACEDESC2 *desc, void *context)
{
	char *device = (char *)context;

	if (desc == 0 || device == 0)
		return 0;

	DWORD depths = *(DWORD *)(device + 0xd8);    // the description's dwDeviceRenderBitDepth
	DWORD bitCount = desc->ddpfPixelFormat.dwRGBBitCount;

	if (bitCount == 32 && !(depths & DDBD_32))
		return 1;
	if (bitCount == 24 && !(depths & DDBD_24))
		return 1;
	if (bitCount == 16 && !(depths & DDBD_16))
		return 1;
	if (bitCount == 8)
		return 1;

	char *mode = new char[0xa8];
	if (mode == 0)
		return 0;

	ZeroMemory(mode, 0xa8);
	memcpy(mode, desc, sizeof(DDSURFACEDESC2));
	sprintf(mode + 0x7c, "%ld x %ld x %ld", desc->dwWidth, desc->dwHeight, bitCount);

	char **link = (char **)(device + 0x148);
	while (*link != 0)
		link = (char **)(*link + 0xa4);
	*link = mode;

	if (desc->dwWidth == 640 && desc->dwHeight == 480 && desc->ddpfPixelFormat.dwRGBBitCount == 16)
		*(char **)(device + 0x144) = mode;
	if (*(char **)(device + 0x144) == 0)
		*(char **)(device + 0x144) = mode;

	return 1;
}

// The enumeration without a monitor, which passes on no context.
// FUNCTION: STARFLEETOP 0x006b7f00
BOOL WINAPI DirectDrawEnumCallback(GUID *guid, char *description, char *name, void *context)
{
	return DirectDrawEnumCallbackEx(guid, description, name, 0, 0);
}

// Makes a device current. Flags 4, 8, 0x10 and 0x20 ask for the RGB emulation, the reference
// rasterizer, the first driver's hardware or another driver's; without them the search tries
// hardware before software and windowed before full screen, where 1 skips hardware and 2 windowed.
// HYPOTHESIS: 0x81000001, 0x81000002, 0x81000003 and 0x81000005 are error codes of this module;
// 0x80000 is the driver's "can render windowed" capability.
// FUNCTION: STARFLEETOP 0x006b7f20
HRESULT D3DEnum_SelectDefaultDriver(DWORD flags)
{
	RefreshListForDesktopCompatibility();

	D3DEnum_DriverInfo *driver;
	char *device;

	if (flags & 0x3c)
	{
		for (driver = g_pFirstDriver; driver != 0; driver = driver->field_0x368)
		{
			for (device = driver->field_0x364; device != 0; device = *(char **)(device + 0x14c))
			{
				BOOL found = FALSE;

				if (**(GUID **)(device + 0x10) == IID_IDirect3DRGBDevice)
				{
					if (flags & 4)
						found = TRUE;
				}
				else if (**(GUID **)(device + 0x10) == IID_IDirect3DRefDevice)
				{
					if (flags & 8)
						found = TRUE;
				}
				else
				{
					if ((flags & 0x10) && driver == g_pFirstDriver)
						found = TRUE;
					if ((flags & 0x20) && driver != g_pFirstDriver)
						found = TRUE;
				}

				if (found)
				{
					g_pCurrentDriver = driver;
					driver->field_0x360 = device;
					return 0;
				}
			}
		}
		return 0x81000005;
	}

	for (WORD i = 0; i < 4; i++)
	{
		WORD wanted = ~i;
		BOOL hardware = wanted & 1;
		BOOL windowed = (wanted >> 1) & 1;

		if (hardware == 1 && (flags & 1))
			continue;
		if (windowed == 1 && (flags & 2))
			continue;

		for (driver = g_pFirstDriver; driver != 0; driver = driver->field_0x368)
		{
			if (windowed && !(driver->field_0x064[2] & 0x80000))
				continue;

			for (device = driver->field_0x364; device != 0; device = *(char **)(device + 0x14c))
			{
				if (hardware != *(BOOL *)(device + 0x138))
					continue;

				if (windowed && !*(BOOL *)(device + 0x13c))
					continue;

				*(BOOL *)(device + 0x140) = windowed;
				g_pCurrentDriver = driver;
				driver->field_0x360 = device;
				return 0;
			}
		}
	}

	if (g_bDevicesEnumerated == 0)
		return 0x81000001;
	if (g_bRefRastEnumerated == 0)
		return 0x81000002;
	return 0x81000003;
}
