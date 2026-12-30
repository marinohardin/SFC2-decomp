#include "unsorted/tVisObject.h"
#include "Tiger/tsay.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;
// HYPOTHESIS: the release build folds this diagnostic into a shared ret at 0x006c9980.
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message );	// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980)

// 0x006947c9 reads this limit to size the array allocated at 0x006947d4.
// 0x006995b0 uses the same limit for an unsigned index check.
extern unsigned int dc_g_bucketCapacity;	// 0x00884024

// 0x00698f10 initializes the upper mode bound read by 0x006994f0.
extern int dc_g_shiftRegister; // 0x00c69cf8; HYPOTHESIS: the constructor stores a 32-bit 1 here.
extern int dc_g_pointOrderCount;	// 0x00c69d00
unsigned int dc_StepShiftRegister8();
int fn_00695180( void* p ) throw();

// The class is in unsorted/tBucket.h; empty lines keep the line numbers.
#include "unsorted/tBucket.h"
















































// FUNCTION: STARFLEETOP 0x00698f10
tBucket::tBucket()
{
    field_44 = false;
    dc_g_shiftRegister = 1;
    dc_g_pointOrderCount = 8;
    field_08 = 0;
}

// FUNCTION: STARFLEETOP 0x00698f60
tPoint tBucket::dc_GetNextPointByRows()
{
    short x = field_0c;
    short y = field_10;
    if ( ++field_0c == field_2c )
    {
        field_0c = 0;
        if ( ++field_10 >= field_30 )
            field_10 = 0;
    }
    return tPoint( x, y );
}

// FUNCTION: STARFLEETOP 0x00698fb0
tPoint tBucket::dc_GetNextPointByColumns()
{
    short x = field_0c;
    short y = field_10;
    if ( ++field_10 == field_30 )
    {
        field_10 = 0;
        if ( ++field_0c >= field_2c )
            field_0c = 0;
    }
    return tPoint( x, y );
}

// FUNCTION: STARFLEETOP 0x00699000
tPoint tBucket::dc_GetNextPointByRowsBackward()
{
    short x = field_2c - field_0c - 1;
    short y = field_30 - field_10 - 1;
    if ( ++field_0c == field_2c )
    {
        field_0c = 0;
        if ( ++field_10 >= field_30 )
            field_10 = 0;
    }
    return tPoint( x, y );
}

// FUNCTION: STARFLEETOP 0x00699050
tPoint tBucket::dc_GetNextPointByColumnsBackward()
{
    short x = field_2c - field_0c - 1;
    short y = field_30 - field_10 - 1;
    if ( ++field_10 == field_30 )
    {
        field_10 = 0;
        if ( ++field_0c >= field_2c )
            field_0c = 0;
    }
    return tPoint( x, y );
}

// FUNCTION: STARFLEETOP 0x006990a0
void tBucket::dc_StartSpiral( tPoint* point )	// order 5 goes inward, 6 outward
{
    if ( field_40 == 5 )
    {
        ++field_20;
        field_14 = 0;
        field_18 = field_2c - 1;
        field_28 = field_30 - 2;
        field_24 = field_18 - 1;
        field_1c = -1;
    }
    else if ( field_40 == 6 )
    {
        ++field_20;
        if ( field_2c > field_30 )
        {
            field_0c = field_2c / 2 - field_38;
            field_10 = field_30 / 2 - 1;
            field_24 = field_34;
            field_28 = 0;
        }
        else
        {
            field_0c = field_2c / 2;
            field_10 = field_30 / 2 - field_38 - 1;
            field_24 = 0;
            field_28 = field_34;
        }
        point->x = field_0c;
        point->y = field_10;
        field_14 = 0;
        field_1c = 1;
        field_18 = field_24;
    }
}

// FUNCTION: STARFLEETOP 0x00699160
void tBucket::dc_StepSpiralRight()
{
    if ( field_18-- == 0 )
    {
        if ( ++field_10 >= field_30 )
            field_10 = 0;
        field_18 = field_28;
        field_28 += field_1c;
        field_14 = 1;
    }
    else
    {
        if ( ++field_0c >= field_2c )
            field_0c = 0;
    }
}

// FUNCTION: STARFLEETOP 0x006991b0
void tBucket::dc_StepSpiralDown()
{
    if ( field_18-- == 0 )
    {
        if ( --field_0c < 0 )
            field_0c = 0;
        field_18 = field_24;
        field_24 += field_1c;
        field_14 = 2;
    }
    else
    {
        if ( ++field_10 >= field_30 )
            field_10 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x00699200
void tBucket::dc_StepSpiralLeft()
{
    if ( field_18-- == 0 )
    {
        if ( --field_10 < 0 )
            field_10 = 0;
        field_18 = field_28;
        field_28 += field_1c;
        field_14 = 3;
    }
    else
    {
        if ( --field_0c < 0 )
            field_0c = 0;
    }
}

// FUNCTION: STARFLEETOP 0x00699240
void tBucket::dc_StepSpiralUp()
{
    if ( field_18-- == 0 )
    {
        if ( ++field_0c >= field_2c )
            field_0c = 0;
        field_18 = field_24;
        field_24 += field_1c;
        field_14 = 0;
    }
    else
    {
        if ( --field_10 < 0 )
            field_10 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x00699290
tPoint tBucket::dc_GetNextPointInSpiral()
{
    tPoint point( field_0c, field_10 );
    if ( field_20 == 0 )
        dc_StartSpiral( &point );

    switch ( field_14 )
    {
    case 0: dc_StepSpiralRight(); break;
    case 1: dc_StepSpiralDown(); break;
    case 2: dc_StepSpiralLeft(); break;
    case 3: dc_StepSpiralUp(); break;
    }
    return point;
}

// FUNCTION: STARFLEETOP 0x00699320
tPoint tBucket::dc_GetNextPoint()
{
    tPoint point;
    switch ( field_40 )
    {
    case 0: point = dc_GetNextPointByRows(); break;
    case 1:
    case 2: point = dc_GetNextPointByColumns(); break;
    case 3: point = dc_GetNextPointByRowsBackward(); break;
    case 4: point = dc_GetNextPointByColumnsBackward(); break;
    case 5:
    case 6: point = dc_GetNextPointInSpiral(); break;
    }
    return point;
}

// FUNCTION: STARFLEETOP 0x006993b0
int tBucket::dc_Fill( int* remaining )
{
    if ( !field_08 )
    {
        if ( !g_00c69414 )
        {
            const char* message = "bucket was not allocated\n";
            ( (fn_006c9980_Message)LogThreadEvent )( message );
            g_00c693a0.mSay( message );
        }
        return 0;
    }

    field_04 = 0;
    unsigned int i = 0;
    while ( i < dc_g_bucketCapacity && *remaining > 0 )
    {
        field_08[field_04] = dc_GetNextPoint();
        ++field_04;
        ++i;
        --*remaining;
    }
    return 2;
}

// FUNCTION: STARFLEETOP 0x00699440
int tBucket::dc_Initialize( int width, int height, int* remaining, tPoint* points )
{
    field_20 = 0;
    field_0c = 0;
    field_10 = 0;
    field_18 = 0;
    field_14 = 0;
    field_2c = width;
    field_30 = height;
    if ( width > height )
        field_34 = width - height;
    else
        field_34 = height - width;
    field_38 = field_34 / 2;

    if ( field_08 )
        fn_00695180( field_08 );
    field_08 = points;
    return dc_Fill( remaining );
}

// FUNCTION: STARFLEETOP 0x006994b0
int tBucket::dc_SetPointCount( int count )
{
    field_04 = count;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006994c0
int tBucket::dc_RemoveLastPoint()
{
    --field_04;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006994d0
int tBucket::dc_SetCapacity( unsigned int count )
{
    dc_g_bucketCapacity = count;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006994f0
int tBucket::dc_SetPointOrder( int order )
{
    if ( order < -1 || order >= dc_g_pointOrderCount )
        return 1;
    if ( order != -1 )
    {
        field_40 = order;
        field_44 = true;
        return 2;
    }
    dc_SetRandomPointOrder();
    return 2;
}

// FUNCTION: STARFLEETOP 0x00699530
int tBucket::dc_SetRandomPointOrder()
{
    dc_SetPointOrder( (dc_StepShiftRegister8() & 0xfff) % static_cast<unsigned int>( dc_g_pointOrderCount ) );
    field_44 = false;
    return 2;
}

// FUNCTION: STARFLEETOP 0x00699560
int tBucket::dc_GetPointOrder()
{
	return field_40;
}

// FUNCTION: STARFLEETOP 0x00699570
int tBucket::dc_ReplacePoint( unsigned int index )
{
    if ( index >= dc_g_bucketCapacity )
        return 1;
    field_08[index] = dc_GetNextPoint();
    return 2;
}

// FUNCTION: STARFLEETOP 0x006995b0
int tBucket::dc_SetPoint( unsigned int index, tPoint point )
{
    if ( index >= dc_g_bucketCapacity )
        return 1;
    field_08[index] = point;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006995e0
tPoint tBucket::dc_GetPoint( unsigned int index )
{
    if ( index < dc_g_bucketCapacity )
        return field_08[index];
    return tPoint( 0, 0 );
}

// FUNCTION: STARFLEETOP 0x00699620
unsigned int tBucket::dc_GetCapacity()
{
    return dc_g_bucketCapacity;
}

// FUNCTION: STARFLEETOP 0x00699630
void tBucket::dc_FreePoints()
{
    if ( field_08 )
    {
        fn_00695180( field_08 );
        field_08 = 0;
    }
}

// FUNCTION: STARFLEETOP 0x00698f40
// FUNCTION: STARFLEETOP 0x00699650
tBucket::~tBucket()
{
}
