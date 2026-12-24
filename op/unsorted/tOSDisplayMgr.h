//	tOSDisplayMgr.h: tOSDisplayMgr, the display mode manager's interface (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tOSDisplayMgr_h
#define tOSDisplayMgr_h 1

// The vtable is 0x007b988c: slot 0 is the deleting destructor (0x006b9270), slots 1 to 4 are
// pure. The pure slots take their names and signatures from twDisplayMgr, which overrides them.
class tOSDisplayMgr {
public:
	virtual ~tOSDisplayMgr();
	void* scalar_deleting_destructor(unsigned char flags);
	virtual unsigned char mInit() = 0;
	virtual void mDone() = 0;
	virtual unsigned char mSetDispMode(int width, int height, int bits) = 0;
	virtual unsigned char mEnumDispModes(unsigned char (*callback)(int, int, int, void *), void *data) = 0;
};
typedef char tOSDisplayMgr_size_is_0x4[ sizeof( tOSDisplayMgr ) == 0x4 ? 1 : -1 ];

// Inline: twDisplayMgr's destructor (0x006b9040) ends with only this class's vtable store.
inline tOSDisplayMgr::~tOSDisplayMgr()
{
}

#endif
