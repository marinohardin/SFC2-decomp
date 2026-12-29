// tMemoryPart.h: Tiger's memory part, as far as its users show it (name from the exe's
// RTTI; its type descriptor is 0x0083c608 and the cache of its binding 0x008e0b54).

#ifndef TMEMORYPART_H
#define TMEMORYPART_H

#include "Tiger/tpart.h"

// HYPOTHESIS: the memory part, bound through the SDK's GenAbstractBinding;
// tPart supplies slots 0 to 5, slot 6 is a placeholder and slot 7 (offset 0x1c) allocates (size, line, file).
class tMemoryPart : public tPart
{
public:
	// GenAbstractBinding( tMemoryPart ) written out: Test_tMemoryPart has its own address in the exe.
	static tMemoryPart *Search_tMemoryPart( void );
	static iTruth Test_tMemoryPart( void );
#ifdef TMEMORYPART_INLINE_DESTRUCTOR
	// MATCH-ONLY: twMemoryPart's destructor (0x00434ffc) holds this body inline.
	virtual ~tMemoryPart( void ) {}
#else
	virtual ~tMemoryPart( void );
#endif
	virtual void vfunction6();
	virtual void *mAllocate(int aSize, int aLine, const char *aFile);
	// HYPOTHESIS: slot 8 (offset 0x20) resizes a block from mAllocate to the new size and
	// returns it; 0x00413c9a grows its ID array through it.
	virtual void *vfunction8(void *aBlock, int aSize);
	virtual void vfunction9();
	// HYPOTHESIS: slot 10 (offset 0x28) frees a block from mAllocate; the destructor
	// 0x00413de0 passes it each ID array before clearing the pointer, and
	// tAudioPriorityManagerPart::mClose (0x00662540) its array's tables.
	virtual void vfunction10(void *aBlock);
	virtual void *mCheckMemoryPassThrough(void *blockPtr, void *dataStart);
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual int vfunction15(long a, long b, char *c);
	virtual int vfunction16(long a, long b, char *c);
	virtual void vfunction17();
	virtual int vfunction18(int handle, long size);
	virtual int vfunction19(int handle);
	virtual char vfunction20(int handle);
	virtual void *vfunction21(int handle);
	virtual char vfunction22(int handle);
	virtual void vfunction23();
	virtual void vfunction24();
	// HYPOTHESIS: slot 25 (offset 0x64) takes a message string.
	virtual void vfunction25(const char *message);
};

// FUNCTION: STARFLEETOP 0x004133d3
inline tMemoryPart *tMemoryPart::Search_tMemoryPart( void )
{
	static	tMemoryPart	*partCachePtr = (tMemoryPart*) NULL;
	if (partCachePtr)	return	partCachePtr;
	else
	{
		for( int idx = 0; idx<tPart::fStaticPartActivateCount; idx++)
		{
			tMemoryPart	*bindResult = dynamic_cast< tMemoryPart *>(tPart::fStaticPartActivateList[idx] );
			if (bindResult)
			{
				tPart::mAddToPartCachePtrList( (tPart**)&partCachePtr );
				partCachePtr = bindResult;
				return bindResult;
			}
		}
		throw	tPartBindingException();
		return (kFalse);
	}
}

#endif // TMEMORYPART_H
