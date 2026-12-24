//	tServerSettings.h: tServerSettings.

#ifndef tServerSettings_h
#define tServerSettings_h 1

#include "Common/Settings.h"

// HYPOTHESIS: only what 0x005d481f needs; 0x005d4889 is its constructor.
class tServerSettings : public tSettings
{
public:
	tServerSettings();
	virtual ~tServerSettings();

	// HYPOTHESIS: 0x005d481f allocates 0x3c bytes, four more than tSettings.
	long field_38;
};

#endif
