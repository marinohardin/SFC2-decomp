//	tBasicFileCache.h: a tBasicFile kept in memory, in a chain of blocks.
//
//	The class name is the RTTI's (vtable 0x007aaeb8, base tBasicFile). The slot order is
//	tBasicFile's; the overrides are the vtable's entries. Member names are not known.

#if !defined( tBasicFileCache_h )
#define tBasicFileCache_h

#include "Tiger/tbasicfile.h"

// Size 0x18 (the constructor 0x0050b96a clears every member up to +0x16).
//
// The blocks the members point to have no known type: 0x0050bc1d allocates them (0x20 bytes:
// capacity at +0x0, bytes used at +0x4, the data at +0x8, previous block at +0xc, next block at
// +0x10, +0x14, a byte at +0x18, a count at +0x1c) and 0x0050baa5 frees a chain of them.
class tBasicFileCache : public tBasicFile
{
public:
	// MATCH-ONLY: throw() keeps the exception frame out of fn_0050bd71 (0x0050bd71), which
	// allocates one without it in the original.
	tBasicFileCache( void ) throw();
	virtual					~tBasicFileCache( void );

	// Slots 1 and 2 are a body the linker shares with other classes (0x005105f4), answering 0.
	virtual unsigned char	mOpenForRead( const char *name ) { return 0; }
	virtual unsigned char	mOpenForWrite( const char *name ) { return 0; }
	// Slot 3 is a shared body (0x0050b9a2) that answers the byte at +0x14.
	virtual unsigned char	mIsOpen( void ) { return field_0014; }
	// 0x0050ba41: lets go of the chain (clearing the flags field_0015 and field_0016 ask for in
	// the first block) and clears the members.
	virtual unsigned char	mClose( void );
	// 0x0050ba75: frees the blocks after the current one and makes the current offset its end.
	virtual unsigned char	mEOF( void );
	// 0x0050bacb and 0x0050bb75: copy across blocks from the current offset; mWrite adds blocks
	// through 0x0050bc1d.
	virtual unsigned long	mRead( void *buffer, unsigned long size );
	virtual unsigned long	mWrite( const void *buffer, unsigned long size );
	// Slot 8 is a shared body (0x004366ed) that answers the long at +0x10.
	virtual unsigned long	mFilePos( void ) { return field_0010; }
	// 0x0050bc84: the bytes used of every block in the chain.
	virtual unsigned long	mFileSize( void );
	// 0x0050bc96: finds the block and offset of a position.
	virtual unsigned char	mSeekSet( long position );
	// 0x0050b9a6 and 0x0050b9b6 call mSeekSet through the vtable.
	virtual unsigned char	mSeekCur( long offset );
	virtual unsigned char	mSeekEnd( long offset );

	// The first block of the chain (mFileSize, mSeekSet walk it through +0x10).
	void					*field_0004;
	// The current block.
	void					*field_0008;
	// The offset in the current block.
	unsigned long			field_000c;
	// The file position (mSeekSet stores it, mRead and mWrite advance it).
	unsigned long			field_0010;
	// HYPOTHESIS: the file is open (mIsOpen).
	unsigned char			field_0014;
	// HYPOTHESIS: on mClose, decrement the count at +0x1c of the first block.
	unsigned char			field_0015;
	// HYPOTHESIS: on mClose, clear the byte at +0x18 of the first block.
	unsigned char			field_0016;
};

typedef char tBasicFileCache_size_is_0x18[ sizeof( tBasicFileCache ) == 0x18 ? 1 : -1 ];

#endif	// tBasicFileCache_h
