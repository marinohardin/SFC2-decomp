//	tInitSoundPartInfo.h: what the sound parts are initialized with.
//	Used by Tiger/tgSound.cpp and Tiger/twSound.cpp.

#if !defined( tInitSoundPartInfo_h )
#define tInitSoundPartInfo_h

struct HWND__;

// HYPOTHESIS: only the eight slots that the inits of tgSoundPart and twSoundPart call are known: 3
// gives the window, 5 and 6 the two values twSoundPart::mInit chooses by, 7 and 8 the memory block
// manager's arguments, 12 and 13 the bits per sample and the sample rate of the primary buffer, and 15
// the value tgSoundPart keeps at +0x124. The other slots and all the slots' names are not.
class tInitSoundPartInfo
{
public:
	virtual	void			vfunction0	( void );
	virtual	void			vfunction1	( void );
	virtual	void			vfunction2	( void );
	virtual	HWND__*			vfunction3	( void );
	virtual	void			vfunction4	( void );
	virtual	long			vfunction5	( void );
	virtual	long			vfunction6	( void );
	virtual	unsigned short	vfunction7	( void );
	virtual	long			vfunction8	( void );
	virtual	void			vfunction9	( void );
	virtual	void			vfunction10	( void );
	virtual	void			vfunction11	( void );
	virtual	unsigned short	vfunction12	( void );
	virtual	unsigned long	vfunction13	( void );
	virtual	void			vfunction14	( void );
	virtual	long			vfunction15	( void );
};

#endif
