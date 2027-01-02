//	twSoundPart.h
//
//	twSoundPart, the DirectSound sound part.
//
#if !defined( twSoundPart_h )
#define twSoundPart_h

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include "Tiger/tgSound.h"

class tInitSoundPartInfo;

class twSoundPart : public tgSoundPart
{
public:
#ifdef PART_GLOBAL_OBJECT
	// MATCH-ONLY: tPart's virtuals, declared only in a unit that defines a global object
	// of the class.
	virtual iTruth mIsValid( void );
#endif
		void* scalar_deleting_destructor(unsigned char flags);
#ifdef TWSOUNDPART_DESTRUCTOR // MATCH-ONLY: only unsorted/twSoundPart.cpp declares it
	virtual	~twSoundPart					( void );
#endif
					twSoundPart					( void );
	virtual	unsigned char	mDetermineHardwareCaps	( void );
	virtual	iTruth	mInitDirectSound			( tInitSoundPartInfo* initInfo );
	virtual	void	mDone						( void );
	virtual	long	mDuplicateSoundChannel		( long channel );
	virtual	long	mAddActiveSoundChannel		( tSoundChannelFormat* format, tSoundChannel::tFillSelectionFunction& fill, tSoundChannel::tSelectionFunction& next, unsigned long userData );
	virtual	long	mAddSoundChannel			( tSoundChannelFormat* format );
	virtual	unsigned char	mAdjust3DListener			( t3DListenerProfile* profile );
	virtual	unsigned char	mSet3DListener3DPosition	( tPoint3* position );
	virtual	unsigned char	mSet3DListenerOrientation	( tPoint3* forward, tPoint3* up );
	virtual	unsigned char	mSet3DListenerVelocity	( tPoint3* velocity );
	virtual	unsigned char	mSet3DListenerUnitScaleInMeters	( double scale );
	virtual	long	mGetHardwareInformation		( long info );
	virtual	iTruth	mInit						( tInitSoundPartInfo* initInfo );
	// twSoundPart's own virtuals (the SDK library's symbols), vtable order (0x00798a3c, slots 141-160).
	virtual	unsigned char	mCreatePrimaryBuffer	( void );
	virtual	long	mGetMinFrequency			( void );
	virtual	long	mGetMaxFrequency			( void );
	virtual	long	mGetMaxHwBuffers			( void );
	virtual	long	mGetMaxHwStaticBuffers		( void );
	virtual	long	mGetMaxHwStreamingBuffers	( void );
	virtual	long	mGetMaxHw3DBuffers			( void );
	virtual	long	mGetFreeHwBuffers			( void );
	virtual	long	mGetFreeHwStaticBuffers		( void );
	virtual	long	mGetFreeHwStreamingBuffers	( void );
	virtual	long	mGetFreeHw3DBuffers			( void );
	virtual	long	mGetTotalHwMemBytes			( void );
	virtual	long	mGetFreeHwMemBytes			( void );
	virtual	long	mGetMaxContigFreeHwMemBytes	( void );
	virtual	long	mGetPlayCpuOverheadSwBuffers	( void );
	virtual	long	mGetTransferToHardwareRateInKBytesPerSec	( void );
	virtual	unsigned char	mCanWeHandle16BitOutput	( void );
	virtual	unsigned char	mCanWeHandleStereoOutput	( void );
	virtual	unsigned char	mCanWeHandleMono8BitOutput	( void );
	virtual	LPDIRECTSOUND*	mDirectSoundObject	( void );
	// HYPOTHESIS: two DirectSound interfaces mDone releases before the DirectSound object;
	// the primary buffer and the 3D listener by their order, names and types are not known.
	LPDIRECTSOUNDBUFFER		fUnknown_0130;
	LPDIRECTSOUND3DLISTENER	fUnknown_0134;
	LPDIRECTSOUND	fDirectSound;
	// The DirectSound capabilities: mDetermineHardwareCaps (0x00645bb0) clears these 0x60
	// bytes, sets dwSize to 0x60 and passes them to GetCaps. The name is ours.
	DSCAPS			field_0x13c;
};

// HYPOTHESIS: 0x1a0, the last member and the padding to the base's alignment of 8.
typedef char twSoundPart_size_is_0x1a0[ sizeof( twSoundPart ) == 0x1a0 ? 1 : -1 ];

#endif
