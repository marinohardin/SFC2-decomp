//	tParams.h: the driver, device and mode choice behind tD3DViewMgr's mChooseWindowed
//	(0x006aa7a0) and mChooseFullscreen (0x006aae20). Function and type names are the SDK library's
//	symbols (as ?CanRenderAtMode@@YAEPAUD3DEnum_DriverInfo@@AAUtParams@@@Z at 0x006ab2f0).

#ifndef tParams_h
#define tParams_h 1

struct HWND__;
struct _GUID;

// One Direct3D driver of the enumeration's list. The enumeration callback (0x006b79f0) allocates
// 0x36c bytes, clears them and fills the members up to +0x35c.
struct D3DEnum_DriverInfo
{
	// HYPOTHESIS: the names Mode and Device are this project's own (no symbol names either type),
	// and only the members the choosing functions read are placed.
	struct Mode
	{
		char			field_000[0x8];
		unsigned long	field_008;    // compared with tParams' height
		unsigned long	field_00c;    // compared with tParams' width
		char			field_010[0x54 - 0x10];
		unsigned long	field_054;    // compared with tParams' depth
		char			field_058[0xa4 - 0x58];
		Mode			*field_0a4;    // the next mode
	};

	struct Device
	{
		char			field_000[0x10];
		_GUID			*field_010;
		char			field_014[0x138 - 0x14];
		int				field_138;    // CanRenderAtModeHW skips a device where it is 0
		char			field_13c[0x148 - 0x13c];
		Mode			*field_148;    // the first mode
		Device			*field_14c;    // the next device
	};

	char			field_000[0x10];    // a copy of the callback's GUID, if it got one
	_GUID			*field_010;    // points at field_000, or 0
	char			field_014[0x28];    // text; ChooseDriver labels a button with it
	char			field_03c[0x28];    // text
	char			field_064[0x17c];    // two capability records, each starting with its size, 0x17c
	char			field_1e0[0x17c];
	void			*field_35c;    // the callback's last argument
	int				field_360;
	Device			*field_364;    // the first device
	D3DEnum_DriverInfo	*field_368;    // the next driver
};

typedef char D3DEnum_DriverInfo_size_is_0x36c[ sizeof( D3DEnum_DriverInfo ) == 0x36c ? 1 : -1 ];
typedef char D3DEnum_DriverInfo_field_364_is_0x364[ (int)&((D3DEnum_DriverInfo *)0)->field_364 == 0x364 ? 1 : -1 ];
typedef char D3DEnum_DriverInfo_Device_field_14c_is_0x14c[ (int)&((D3DEnum_DriverInfo::Device *)0)->field_14c == 0x14c ? 1 : -1 ];
typedef char D3DEnum_DriverInfo_Mode_field_0a4_is_0xa4[ (int)&((D3DEnum_DriverInfo::Mode *)0)->field_0a4 == 0xa4 ? 1 : -1 ];

// What is asked for (the last three) and what was found (the first three). mChooseWindowed clears
// six words for one on its stack.
struct tParams
{
	D3DEnum_DriverInfo			*field_00;
	D3DEnum_DriverInfo::Device	*field_04;
	D3DEnum_DriverInfo::Mode	*field_08;
	unsigned long				field_0c;    // width
	unsigned long				field_10;    // height
	unsigned long				field_14;    // bits per pixel
};

typedef char tParams_size_is_0x18[ sizeof( tParams ) == 0x18 ? 1 : -1 ];

D3DEnum_DriverInfo *ChooseDriver( HWND__ *window, D3DEnum_DriverInfo *first,
	unsigned char (*usable)( D3DEnum_DriverInfo *, tParams & ), tParams &params );    // 0x006aab00
unsigned char CanRenderAtModeHW( D3DEnum_DriverInfo *driver, tParams &params );    // 0x006ab280
unsigned char CanRenderAtMode( D3DEnum_DriverInfo *driver, tParams &params );    // 0x006ab2f0

#endif // tParams_h
