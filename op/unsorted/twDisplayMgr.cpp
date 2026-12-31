// Unit:      unsorted/twDisplayMgr.cpp
// Functions: 0x006b9000 to 0x006b9210, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <new>    // declares operator delete as throw(): the destructor has no unwind frame

#include "unsorted/twDisplayMgr.h"

// FUNCTION: STARFLEETOP 0x006b9000
twDisplayMgr::twDisplayMgr()
{
	field_0x4 = 0;
	field_0x8 = 0;
	field_0xc = 0;
}

// FUNCTION: STARFLEETOP 0x006b9020
// FUNCTION: STARFLEETOP 0x006b9040
twDisplayMgr::~twDisplayMgr()
{
	if (field_0xc) {
		delete [] field_0xc;
		field_0xc = 0;
	}
	field_0x8 = 0;

	if (field_0x4) {
		field_0x4 = 0;
		ChangeDisplaySettings(NULL, 0);
	}
}

// HYPOTHESIS: the display mode manager, a global at 0x00c7c688; its name is not known.
// FUNCTION: STARFLEETOP 0x006b9090 _$E2
twDisplayMgr g_00c7c688;

// FUNCTION: STARFLEETOP 0x006b90a0
tOSDisplayMgr &gOSDisplayMgr = g_00c7c688;

// FUNCTION: STARFLEETOP 0x006b90b0
unsigned char twDisplayMgr::mInit()
{
	if (field_0x8 > 0)
		return 1;

	DEVMODE mode;

	field_0x8 = 0;
	while (EnumDisplaySettings(NULL, field_0x8, &mode))
		field_0x8++;

	if (field_0x8 <= 0)
		return 0;

	field_0xc = new DEVMODE[field_0x8];
	if (!field_0xc)
		return 0;

	for (unsigned int i = 0; i < field_0x8; i++) {
		if (!EnumDisplaySettings(NULL, i, &field_0xc[i])) {
			field_0x8 = i;
			break;
		}
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x006b9170
void twDisplayMgr::mDone()
{
	if (field_0xc) {
		delete [] field_0xc;
		field_0xc = 0;
	}
	field_0x8 = 0;

	if (field_0x4) {
		field_0x4 = 0;
		ChangeDisplaySettings(NULL, 0);
	}
}

// FUNCTION: STARFLEETOP 0x006b91b0
unsigned char twDisplayMgr::mSetDispMode(int width, int height, int bits)
{
	for (unsigned int i = 0; i < field_0x8; i++) {
		DEVMODE *mode = &field_0xc[i];
		if (mode->dmPelsWidth == width && mode->dmPelsHeight == height && mode->dmBitsPerPel == bits) {
			if (ChangeDisplaySettings(mode, 0) == DISP_CHANGE_SUCCESSFUL) {
				field_0x4 = 1;
				return 1;
			}
			break;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006b9210
unsigned char twDisplayMgr::mEnumDispModes(unsigned char (*callback)(int, int, int, void *), void *data)
{
	if (field_0x8 <= 0)
		return 0;

	for (unsigned int i = 0; i < field_0x8; i++) {
		DEVMODE *mode = &field_0xc[i];
		if (ChangeDisplaySettings(mode, CDS_TEST) == DISP_CHANGE_SUCCESSFUL) {
			if (!callback(mode->dmPelsWidth, mode->dmPelsHeight, mode->dmBitsPerPel, data))
				break;
		}
	}
	return 1;
}
