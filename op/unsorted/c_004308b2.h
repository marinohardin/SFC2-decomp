//	c_004308b2.h: the queued network message block and the list entry that holds its queue.

#ifndef c_004308b2_h
#define c_004308b2_h 1

// HYPOTHESIS: the 8-byte entries at 0x008f5b40, one per player from the second on, which is the
// one used when fn_004326a4 returns 8.
class c_004308b2;
struct c_008f5b40_entry
{
	c_004308b2 *field_0;	// the first block
	c_004308b2 *field_4;	// the last block
};
extern c_008f5b40_entry g_008f5b40[];

// HYPOTHESIS: the object fn_004308b2 builds from a streamed buffer; fn_0043080d sends it.
class c_004308b2
{
public:
	void fn_0043080d( c_008f5b40_entry *entry );

	c_004308b2 *mNext;
	c_004308b2 *mPrev;
	unsigned int mSize;	// the bytes in use after this header
	int mAlloc;		// the bytes allocated after this header
};
c_004308b2 *fn_004308b2( int size, unsigned char *buffer );

#endif // c_004308b2_h
