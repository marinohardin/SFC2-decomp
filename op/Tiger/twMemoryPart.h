//	twMemoryPart.h: twMemoryPart, the Windows memory part (name from RTTI; parent tMemoryPart,
//	vftable 0x0079875c), and its block table entry. Defined in Tiger/twmemory.cpp.

#ifndef twMemoryPart_h
#define twMemoryPart_h 1

#include "Tiger/tbasic.h"
#include "Tiger/tpart.h"
#include <windows.h>
#include "Tiger/tpaging.h"
#include "unsorted/tMemoryPart.h"

// HYPOTHESIS: one entry of the block table, 0x20 bytes; the word at +0x1c is nonzero while the
// block is allocated.
class twMemoryPart;
class twMemoryBlock
{
	friend class twMemoryPart;
protected:
	unsigned char	mFree	( unsigned char flag );
	short	mCheckForBoundsError	( void );
	void*	mAllocate	( long a, char* b, unsigned long c );
	void*	mReallocate	( long a, unsigned long b );
	void*	mLock	( void );
	unsigned char	mUnlock	( void );
public:
	int				fPad[ 7 ];
	int				fInUse;
};

typedef char twMemoryBlock_size_is_0x20[ sizeof( twMemoryBlock ) == 0x20 ? 1 : -1 ];

// HYPOTHESIS: declared only as far as twmemory.cpp's functions need; the layout past the part
// header is read from the accesses, and the other virtuals are not recovered.
class twMemoryPart : public tMemoryPart
{
public:
#ifdef PART_GLOBAL_OBJECT
	// MATCH-ONLY: tPart's virtuals, declared only in a unit that defines a global object
	// of the class.
	virtual iTruth mIsValid( void );
	virtual iTruth mIsReady( void );
	virtual void mActivate( void );
#endif
#ifdef TWMEMORYPART_DESTRUCTOR
	// MATCH-ONLY: declared only in the unit that defines it, as one more declaration here
	// changes the load order in twmemory.cpp.
	virtual	~twMemoryPart	( void );
#endif
	virtual	void	mDeactivate	( void );
	virtual	void*	mNewBlock	( long a, long b, char* c );
	virtual	void*	mResizeBlock	( void* a, long b );
	virtual	void*	mDuplicateBlock	( void* a );
	virtual	unsigned char	mDelBlock	( void* a );
	virtual	unsigned char	mCheckForBoundsErrors	( void );
	virtual	long	mLargestBlockAvailable	( void );
	virtual	iTruth	mCheckMemory	( void* a, void* b );
	virtual	long	mNewHandle	( long a, long b, char* c );
	virtual	long	mNewHandleZeroIt	( long a, long b, char* c );
	virtual	long	mResizeHandle	( long a, long b );
	virtual	long	mDuplicateHandle	( long a );
	virtual	long	mResizeHandleZeroIt	( long a, long b );
	virtual	unsigned char	mDelHandle	( long a );
	virtual	void*	mLockHandle	( long a );
	virtual	unsigned char	mUnlockHandle	( long a );
	virtual	unsigned char	mRemoveAllLocksOnHandle	( long a );

	tPagingMechanism	fPaging;
	int					fBlockCount;
	int					fAllocCount;
	int					fPad28;
	HGLOBAL				fHandleA;
	HGLOBAL				fHandleB;
	twMemoryBlock*		fMemoryBlocks;

protected:
	unsigned char	mAddMemory	( void );
	// MATCH-ONLY: the original inlined a helper of this shape (no address, name unknown); going
	// through it makes the size reload ahead of the handle at 0x006397f0 and 0x00639d90. Only
	// a body in the class does that; an out-of-class inline definition leaves the order reversed.
	void*	fn_ReallocateBlock	( long a, long b, unsigned long c ) { return fMemoryBlocks[ a - 1 ].mReallocate( b, c ); }

public:
	// HYPOTHESIS: overrides tMemoryPart's slot 11 (offset 0x2c), which the vftable 0x0079875c
	// points here; slot 12 points to the same code.
	virtual	void*	mCheckMemoryPassThrough	( void* blockPtr, void* dataStart );
};

// HYPOTHESIS: the members' offsets as twmemory.cpp's exact functions read them; no allocation
// of the class is seen, so the size is the end of the last known member.
typedef char twMemoryPart_size_is_0x38[ sizeof( twMemoryPart ) == 0x38 ? 1 : -1 ];

#endif	// twMemoryPart_h
