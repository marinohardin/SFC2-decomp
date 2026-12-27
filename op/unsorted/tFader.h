//	tFader.h: tFader, shared by unsorted/tFader.cpp and unsorted/fn_006945C0.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef tFader_h
#define tFader_h 1

#include "unsorted/tVisObject.h"
#include "unsorted/tBucket.h"

// RTTI names tFader at 0x00883e60. The constructor at 0x006946e0 calls tObjBase's
// constructor and installs tFader's vftable, 0x007b8a84. The caller at 0x00674529
// allocates 0x108 bytes and uses the resulting object as the receiver of these methods.
class tFader : public tObjBase
{
public:
	tFader();
	virtual ~tFader();
	virtual void vfunction8( const tRect *area );	// 0x00694d60: one step of the dissolve
	int fn_00694c30(); // HYPOTHESIS: no stack arguments and a status in EAX, 5 when it went well.
	int fn_00694610(); // HYPOTHESIS: no stack arguments and a status value of 5 in EAX.
	int fn_00694650( unsigned short *pixels, int width, int height );
	int fn_00694790();
	int fn_00694910( tPoint point, int *offset );
	int fn_00694980( tPoint point );
	int fn_00694a00();
	int fn_00694ac0();
	int fn_00694e00(); // HYPOTHESIS: member call with no stack arguments. The callee returns 5 in EAX.
	int fn_00694e90( int value );
	int fn_00694eb0( int value );
	int fn_00694ed0( unsigned int count );
	int fn_00694f20( int mode );
	int fn_00694f60( int mode );
	int fn_00694fb0( void (*first)(int, int), int second, int third, int mode );
	int fn_00694ff0( short x, short y );
	void fn_00695040();
	int fn_00694880();
	void fn_006948c0();

	void (*field_60)(int, int);
	int field_64;	// HYPOTHESIS: 0x00694fb0 sets +0x60 to +0x68 together; types unknown
	int field_68;
	bool field_6C;
	unsigned char padding_6D[0x84 - 0x6d];
	int field_84;
	int field_88;
	int field_8C;	// field_84 * field_88 (0x00694650)
	short field_90;
	short field_92;
	unsigned short *field_94;
	unsigned short *field_98;	// HYPOTHESIS: 0x00694650 stores the same pointer here and in field_9C
	unsigned short *field_9C;
	int field_A0;	// HYPOTHESIS: a count that starts at field_8C (0x00694650, 0x00694790)
	bool field_A4;
	unsigned char padding_A5[0xa8 - 0xa5];
	tBucket field_A8;
	int field_F0;
	int field_F4;
	int field_F8;
	int field_FC;
	unsigned short *field_100;
	bool field_104;
};

typedef char tFader_size_check[ sizeof( tFader ) == 0x108 ? 1 : -1 ];

#endif	// tFader_h
