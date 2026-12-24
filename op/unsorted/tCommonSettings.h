#ifndef tCommonSettings_h
#define tCommonSettings_h 1

#include "Common/Settings.h"

class tCommonSettings : public tSettings
{
public:
	tCommonSettings();
	virtual ~tCommonSettings();

	// HYPOTHESIS: 0x0040c868 allocates 0x3c bytes, four more than tSettings.
	long field_38;
};

#endif	// tCommonSettings_h
