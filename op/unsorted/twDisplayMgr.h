//	twDisplayMgr.h: twDisplayMgr, the Windows display mode manager (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef twDisplayMgr_h
#define twDisplayMgr_h 1

#include <stddef.h>

#include "unsorted/tOSDisplayMgr.h"

struct _devicemodeA;

// The vtable is 0x007b9874, with the base's five slots and no more. Method names and signatures
// are the SDK's symbols. The constructor (0x006b9000) clears the three members and nothing else.
class twDisplayMgr : public tOSDisplayMgr {
public:
	twDisplayMgr();    // 0x006b9000
	virtual ~twDisplayMgr();    // slot 0, 0x006b9040; 0x006b9020 is its deleting destructor
	virtual unsigned char mInit();    // slot 1, 0x006b90b0 reads the list of modes
	virtual void mDone();    // slot 2, 0x006b9170 frees it and restores the desktop's mode
	virtual unsigned char mSetDispMode(int width, int height, int bits);    // slot 3, 0x006b91b0
	virtual unsigned char mEnumDispModes(unsigned char (*callback)(int, int, int, void *), void *data);    // slot 4, 0x006b9210

protected:
	int				field_0x4;    // 1 once mSetDispMode has changed the mode
	unsigned int	field_0x8;    // the number of entries in field_0xc (compared unsigned)
	_devicemodeA	*field_0xc;    // DEVMODEA records, 0x94 bytes each
};
typedef char twDisplayMgr_size_is_0x10[ sizeof( twDisplayMgr ) == 0x10 ? 1 : -1 ];

#endif
