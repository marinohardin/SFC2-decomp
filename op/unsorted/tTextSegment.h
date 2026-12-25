//	tTextSegment.h: name from the RTTI; original file unknown.

#ifndef tTextSegment_h
#define tTextSegment_h 1

#include "Tiger/tstring.h"
#include "unsorted/tHTMLSegment.h"

// Object size 0x6c: 0x0068bfd0 allocates it. HYPOTHESIS: the base and the member types; only what
// the units here need is declared.
class tTextSegment : public tHTMLSegment
{
public:
	tTextSegment();	// 0x0068d0a0
	virtual ~tTextSegment();
	virtual void vfunction2( int a, int b );	// 0x0068d110
	tTextSegment *fn_0068ee30( unsigned char flags );

	int field_04;	// HYPOTHESIS: may belong to tHTMLSegment
	tString field_08;	// HYPOTHESIS: the segment's text
	short field_30;
	short field_32;	// HYPOTHESIS: not 0 once the segment takes no more text
	char pad_34[0x6c - 0x34];
};

typedef char tTextSegment_size_is_0x6c[ sizeof( tTextSegment ) == 0x6c ? 1 : -1 ];

#endif	// tTextSegment_h
