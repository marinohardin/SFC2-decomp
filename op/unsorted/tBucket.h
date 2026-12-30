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
    tPoint dc_GetNextPointByRows();
    tPoint dc_GetNextPointByColumns();
    tPoint dc_GetNextPointByRowsBackward();
    tPoint dc_GetNextPointByColumnsBackward();
    void dc_StartSpiral( tPoint* point );
    void dc_StepSpiralRight();
    void dc_StepSpiralDown();
    void dc_StepSpiralLeft();
    void dc_StepSpiralUp();
    tPoint dc_GetNextPointInSpiral();
    tPoint dc_GetNextPoint();
    int dc_Fill( int* remaining ); // HYPOTHESIS: one in/out count pointer and an integer result forwarded by 0x00699440.
    int dc_Initialize( int width, int height, int* remaining, tPoint* points );
    int dc_SetPointCount( int count );
    int dc_RemoveLastPoint();
    int dc_SetCapacity( unsigned int count );
    int dc_SetPointOrder( int order );
    int dc_SetRandomPointOrder();
    int dc_GetPointOrder(); // the order points come in; tFader (0x00694790) fills the bucket unless it is 7.
    int dc_ReplacePoint( unsigned int index );
    int dc_SetPoint( unsigned int index, tPoint point );
    tPoint dc_GetPoint( unsigned int index );
    unsigned int dc_GetCapacity();
    void dc_FreePoints();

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
