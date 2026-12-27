//	tBucket.h: tBucket.
// Evidence:  class (RTTI; original file unknown)

#ifndef tBucket_h
#define tBucket_h 1

#include "unsorted/tVisObject.h"

// RTTI names tBucket. 0x00698f10 installs its vtable. In tFader, 0x006946e0 places it at +0xa8 before the next field at +0xf0 (0x48 bytes).
class tBucket
{
public:
    tBucket();
    virtual ~tBucket();
    tPoint fn_00698f60();
    tPoint fn_00698fb0();
    tPoint fn_00699000();
    tPoint fn_00699050();
    void fn_006990a0( tPoint* point );
    void fn_00699160();
    void fn_006991b0();
    void fn_00699200();
    void fn_00699240();
    tPoint fn_00699290();
    tPoint fn_00699320();
    int fn_006993b0( int* remaining ); // HYPOTHESIS: one in/out count pointer and an integer result forwarded by 0x00699440.
    int fn_00699440( int width, int height, int* remaining, tPoint* points );
    int fn_006994b0( int count );
    int fn_006994c0();
    int fn_006994d0( unsigned int count );
    int fn_006994f0( int mode );
    int fn_00699530();
    int fn_00699560(); // HYPOTHESIS: a status; tFader (0x00694790) fills the bucket unless it is 7.
    int fn_00699570( unsigned int index );
    int fn_006995b0( unsigned int index, tPoint point );
    tPoint fn_006995e0( unsigned int index );
    unsigned int fn_00699620();
    void fn_00699630();

private:
    int field_04;
    tPoint* field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    unsigned char field_3c[4];
    int field_40;
    bool field_44;
};

#endif	// tBucket_h
