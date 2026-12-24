//	tClientSettings.h
//
#if !defined( tClientSettings_h )
#define tClientSettings_h

#include "Common/Settings.h"

// HYPOTHESIS: a reduced declaration: the constructor, the destructor and the size only.
class tClientSettings : public tSettings
{
public:
	tClientSettings();
	virtual ~tClientSettings();
	tClientSettings* scalar_deleting_destructor( unsigned char flags );

	// HYPOTHESIS: 0x006072a1 allocates 0x3c bytes, four more than tSettings.
	long field_38;
};

#endif
