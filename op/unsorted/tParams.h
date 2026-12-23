//	tParams.h: the driver, device and mode choice behind tD3DViewMgr's mChooseWindowed
//	(0x006aa7a0) and mChooseFullscreen (0x006aae20). Function and type names are the SDK library's
//	symbols (as ?CanRenderAtMode@@YAEPAUD3DEnum_DriverInfo@@AAUtParams@@@Z at 0x006ab2f0).

#ifndef tParams_h
#define tParams_h 1

struct HWND__;

// One Direct3D driver of the enumeration's list (0x36c bytes, 0x006b79f0 fills it). Not declared here.
struct D3DEnum_DriverInfo;

// What is asked for (the last three) and what was found (the first three). mChooseWindowed clears
// six words for one on its stack. The device and mode records have no name in the evidence, so
// their pointers are char *.
struct tParams
{
	D3DEnum_DriverInfo	*field_00;
	char				*field_04;    // the device
	char				*field_08;    // the mode
	unsigned long		field_0c;    // width
	unsigned long		field_10;    // height
	unsigned long		field_14;    // bits per pixel
};

typedef char tParams_size_is_0x18[ sizeof( tParams ) == 0x18 ? 1 : -1 ];

D3DEnum_DriverInfo *ChooseDriver( HWND__ *window, D3DEnum_DriverInfo *first,
	unsigned char (*usable)( D3DEnum_DriverInfo *, tParams & ), tParams &params );    // 0x006aab00
unsigned char CanRenderAtModeHW( D3DEnum_DriverInfo *driver, tParams &params );    // 0x006ab280
unsigned char CanRenderAtMode( D3DEnum_DriverInfo *driver, tParams &params );    // 0x006ab2f0

#endif // tParams_h
