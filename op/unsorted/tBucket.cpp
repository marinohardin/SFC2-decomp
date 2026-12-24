#include "unsorted/tVisObject.h"
#include "Tiger/tsay.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;
// HYPOTHESIS: the release build folds this diagnostic into a shared ret at 0x006c9980.
void fn_006c9980( const char *message );

// 0x006947c9 reads this limit to size the array allocated at 0x006947d4.
// 0x006995b0 uses the same limit for an unsigned index check.
extern unsigned int g_00884024;

// 0x00698f10 initializes the upper mode bound read by 0x006994f0.
extern int g_00c69cf8; // HYPOTHESIS: the constructor stores a 32-bit 1 here.
extern int g_00c69d00;
unsigned int fn_00698e70();
void fn_00695180( void* p ) throw();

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

// FUNCTION: STARFLEETOP 0x00698f10
tBucket::tBucket()
{
    field_44 = false;
    g_00c69cf8 = 1;
    g_00c69d00 = 8;
    field_08 = 0;
}

// FUNCTION: STARFLEETOP 0x00698f60
tPoint tBucket::fn_00698f60()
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
tPoint tBucket::fn_00698fb0()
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
tPoint tBucket::fn_00699000()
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
tPoint tBucket::fn_00699050()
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
void tBucket::fn_006990a0( tPoint* point )
{
    if ( field_40 == 5 )
    {
        ++field_20;
        field_14 = 0;
        field_18 = field_2c - 1;
        field_28 = field_30 - 2;
        field_24 = field_2c - 2;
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
void tBucket::fn_00699160()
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
void tBucket::fn_006991b0()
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
void tBucket::fn_00699200()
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
void tBucket::fn_00699240()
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
tPoint tBucket::fn_00699290()
{
    tPoint point( field_0c, field_10 );
    if ( field_20 == 0 )
        fn_006990a0( &point );

    switch ( field_14 )
    {
    case 0: fn_00699160(); break;
    case 1: fn_006991b0(); break;
    case 2: fn_00699200(); break;
    case 3: fn_00699240(); break;
    }
    return point;
}

// FUNCTION: STARFLEETOP 0x00699320
tPoint tBucket::fn_00699320()
{
    tPoint point;
    switch ( field_40 )
    {
    case 0: point = fn_00698f60(); break;
    case 1:
    case 2: point = fn_00698fb0(); break;
    case 3: point = fn_00699000(); break;
    case 4: point = fn_00699050(); break;
    case 5:
    case 6: point = fn_00699290(); break;
    }
    return point;
}

// FUNCTION: STARFLEETOP 0x006993b0
int tBucket::fn_006993b0( int* remaining )
{
    if ( !field_08 )
    {
        if ( !g_00c69414 )
        {
            const char* message = "bucket was not allocated\n";
            fn_006c9980( message );
            g_00c693a0.mSay( message );
        }
        return 0;
    }

    field_04 = 0;
    unsigned int i = 0;
    while ( i < g_00884024 && *remaining > 0 )
    {
        field_08[field_04] = fn_00699320();
        ++field_04;
        ++i;
        --*remaining;
    }
    return 2;
}

// FUNCTION: STARFLEETOP 0x00699440
int tBucket::fn_00699440( int width, int height, int* remaining, tPoint* points )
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
    return fn_006993b0( remaining );
}

// FUNCTION: STARFLEETOP 0x006994b0
int tBucket::fn_006994b0( int count )
{
    field_04 = count;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006994c0
int tBucket::fn_006994c0()
{
    --field_04;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006994d0
int tBucket::fn_006994d0( unsigned int count )
{
    g_00884024 = count;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006994f0
int tBucket::fn_006994f0( int mode )
{
    if ( mode < -1 || mode >= g_00c69d00 )
        return 1;
    if ( mode != -1 )
    {
        field_40 = mode;
        field_44 = true;
        return 2;
    }
    fn_00699530();
    return 2;
}

// FUNCTION: STARFLEETOP 0x00699530
int tBucket::fn_00699530()
{
    fn_006994f0( (fn_00698e70() & 0xfff) % static_cast<unsigned int>( g_00c69d00 ) );
    field_44 = false;
    return 2;
}

// FUNCTION: STARFLEETOP 0x00699570
int tBucket::fn_00699570( unsigned int index )
{
    if ( index >= g_00884024 )
        return 1;
    field_08[index] = fn_00699320();
    return 2;
}

// FUNCTION: STARFLEETOP 0x006995b0
int tBucket::fn_006995b0( unsigned int index, tPoint point )
{
    if ( index >= g_00884024 )
        return 1;
    field_08[index] = point;
    return 2;
}

// FUNCTION: STARFLEETOP 0x006995e0
tPoint tBucket::fn_006995e0( unsigned int index )
{
    if ( index < g_00884024 )
        return field_08[index];
    return tPoint( 0, 0 );
}

// FUNCTION: STARFLEETOP 0x00699620
unsigned int tBucket::fn_00699620()
{
    return g_00884024;
}

// FUNCTION: STARFLEETOP 0x00699630
void tBucket::fn_00699630()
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
