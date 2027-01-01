//	fn_004075bf_setters.h: the ship list columns' setters of single fields of a ship's specs.
// Evidence:  calls (original name and file unknown)
// MATCH-ONLY: defined in a header that only unsorted/fn_00406000.cpp includes. After that file's
// own code the listing does not name it again, so the harness would read these as a header's.

#ifndef fn_004075bf_setters_h
#define fn_004075bf_setters_h 1

#define TSHIPSPECS_COLUMN_SETTERS
#include "unsorted/tShipSpecs.h"
#include <string.h>
#include "Tiger/tvectormath.h"
#include "unsorted/tShipSpecManager.h"

extern tMatrix g_008949d0;
extern char g_00894a11;

// HYPOTHESIS: the initializer of the matrix at 0x008949d0 and of the flag that follows it.
// FUNCTION: STARFLEETOP 0x00406a6a
void fn_00406a6a()
{
    g_008949d0.mIdentity();
    g_00894a11 = 1;
}

// HYPOTHESIS: destroys the global at 0x008949a0, the one tShipSpecManager.
// FUNCTION: STARFLEETOP 0x00406a9c
void fn_00406a9c()
{
    ((tShipSpecManager*)&g_008949a0)->tShipSpecManager::~tShipSpecManager();
}

// FUNCTION: STARFLEETOP 0x0040755c
void tShipSpecs::fn_0040755c( const char *value )
{
    strcpy( m_14, value );
}

// FUNCTION: STARFLEETOP 0x0040756e
void tShipSpecs::fn_0040756e( const char *value )
{
    strcpy( m_38, value );
}

// FUNCTION: STARFLEETOP 0x00407580
void tShipSpecs::fn_00407580( const char *value )
{
    strcpy( m_138, value );
}

// FUNCTION: STARFLEETOP 0x00407595
void tShipSpecs::fn_00407595( const char *value )
{
    strcpy( m_238, value );
}

// FUNCTION: STARFLEETOP 0x004075aa
void tShipSpecs::fn_004075aa( const char *value )
{
    strcpy( m_338, value );
}

// FUNCTION: STARFLEETOP 0x004075bf
void tShipSpecs::fn_004075bf( long value )
{
    m_37c = value;
}

// FUNCTION: STARFLEETOP 0x004075cc
void tShipSpecs::fn_004075cc( float value )
{
    m_384 = value;
}

// FUNCTION: STARFLEETOP 0x004075d9
void tShipSpecs::fn_004075d9( long value )
{
    m_388 = value;
}

// FUNCTION: STARFLEETOP 0x004075e6
void tShipSpecs::fn_004075e6( long value )
{
    m_38c = value;
}

// FUNCTION: STARFLEETOP 0x004075f3
void tShipSpecs::fn_004075f3( long value )
{
    m_390 = value;
}

// FUNCTION: STARFLEETOP 0x00407600
void tShipSpecs::fn_00407600( long value )
{
    m_394 = value;
}

// FUNCTION: STARFLEETOP 0x0040760d
void tShipSpecs::fn_0040760d( long value )
{
    m_398 = value;
}

// FUNCTION: STARFLEETOP 0x0040761a
void tShipSpecs::fn_0040761a( long value )
{
    m_39c = value;
}

// FUNCTION: STARFLEETOP 0x00407627
void tShipSpecs::fn_00407627( long value )
{
    m_3a0 = value;
}

// FUNCTION: STARFLEETOP 0x00407634
void tShipSpecs::fn_00407634( long value )
{
    m_3a4 = value;
}

// FUNCTION: STARFLEETOP 0x00407641
void tShipSpecs::fn_00407641( long value )
{
    m_3a8 = value;
}

// FUNCTION: STARFLEETOP 0x0040764e
void tShipSpecs::fn_0040764e( long value )
{
    m_3c4 = value;
}

// FUNCTION: STARFLEETOP 0x0040765b
void tShipSpecs::fn_0040765b( long value )
{
    m_558 = value;
}

// FUNCTION: STARFLEETOP 0x00407668
void tShipSpecs::fn_00407668( long value )
{
    m_55c = value;
}

// FUNCTION: STARFLEETOP 0x00407675
void tShipSpecs::fn_00407675( long value )
{
    m_560 = value;
}

// FUNCTION: STARFLEETOP 0x00407682
void tShipSpecs::fn_00407682( long value )
{
    m_564 = value;
}

// FUNCTION: STARFLEETOP 0x0040768f
void tShipSpecs::fn_0040768f( long value )
{
    m_568 = value;
}

// FUNCTION: STARFLEETOP 0x0040769c
void tShipSpecs::fn_0040769c( long value )
{
    m_570 = value;
}

// FUNCTION: STARFLEETOP 0x004076a9
void tShipSpecs::fn_004076a9( long value )
{
    m_574 = value;
}

// FUNCTION: STARFLEETOP 0x004076b6
void tShipSpecs::fn_004076b6( long value )
{
    m_578 = value;
}

// FUNCTION: STARFLEETOP 0x004076c3
void tShipSpecs::fn_004076c3( long value )
{
    m_57c = value;
}

// FUNCTION: STARFLEETOP 0x004076d0
void tShipSpecs::fn_004076d0( long value )
{
    m_580 = value;
}

// FUNCTION: STARFLEETOP 0x004076dd
void tShipSpecs::fn_004076dd( long value )
{
    m_584 = value;
}

// FUNCTION: STARFLEETOP 0x004076ea
void tShipSpecs::fn_004076ea( long value )
{
    m_588 = value;
}

// FUNCTION: STARFLEETOP 0x004076f7
void tShipSpecs::fn_004076f7( long value )
{
    m_58c = value;
}

// FUNCTION: STARFLEETOP 0x00407704
void tShipSpecs::fn_00407704( long value )
{
    m_590 = value;
}

// FUNCTION: STARFLEETOP 0x00407711
void tShipSpecs::fn_00407711( long value )
{
    m_594 = value;
}

// FUNCTION: STARFLEETOP 0x0040771e
void tShipSpecs::fn_0040771e( long value )
{
    m_598 = value;
}

// FUNCTION: STARFLEETOP 0x0040772b
void tShipSpecs::fn_0040772b( long value )
{
    m_59c = value;
}

// FUNCTION: STARFLEETOP 0x00407738
void tShipSpecs::fn_00407738( long value )
{
    m_5b4 = value;
}

// FUNCTION: STARFLEETOP 0x00407745
void tShipSpecs::fn_00407745( long value )
{
    m_5b8 = value;
}

// FUNCTION: STARFLEETOP 0x00407752
void tShipSpecs::fn_00407752( long value )
{
    m_5bc = value;
}

// FUNCTION: STARFLEETOP 0x0040775f
void tShipSpecs::fn_0040775f( long value )
{
    m_5c0 = value;
}

// FUNCTION: STARFLEETOP 0x0040776c
void tShipSpecs::fn_0040776c( long value )
{
    m_5c4 = value;
}

// FUNCTION: STARFLEETOP 0x00407779
void tShipSpecs::fn_00407779( long value )
{
    m_5c8 = value;
}

// FUNCTION: STARFLEETOP 0x00407786
void tShipSpecs::fn_00407786( long value )
{
    m_5cc = value;
}

// FUNCTION: STARFLEETOP 0x00407793
void tShipSpecs::fn_00407793( long value )
{
    m_5d8 = value;
}

// FUNCTION: STARFLEETOP 0x004077a0
void tShipSpecs::fn_004077a0( int value )
{
    m_5dc = value;
}

// FUNCTION: STARFLEETOP 0x004077ad
void tShipSpecs::fn_004077ad( long value )
{
    m_5e0 = value;
}

// FUNCTION: STARFLEETOP 0x004077ba
void tShipSpecs::fn_004077ba( long value )
{
    m_5e4 = value;
}

// FUNCTION: STARFLEETOP 0x004077c7
void tShipSpecs::fn_004077c7( long value )
{
    m_5e8 = value;
}

// FUNCTION: STARFLEETOP 0x004077d4
void tShipSpecs::fn_004077d4( long value )
{
    m_5ec = value;
}

// FUNCTION: STARFLEETOP 0x004077e1
void tShipSpecs::fn_004077e1( long value )
{
    m_5f0 = value;
}

// FUNCTION: STARFLEETOP 0x004077ee
void tShipSpecs::fn_004077ee( long value )
{
    m_5f4 = value;
}

// FUNCTION: STARFLEETOP 0x004077fb
void tShipSpecs::fn_004077fb( long value )
{
    m_5f8 = value;
}

// FUNCTION: STARFLEETOP 0x00407808
void tShipSpecs::fn_00407808( long value )
{
    m_5fc = value;
}

// FUNCTION: STARFLEETOP 0x00407815
void tShipSpecs::fn_00407815( long value )
{
    m_600 = value;
}

// FUNCTION: STARFLEETOP 0x00407822
void tShipSpecs::fn_00407822( long value )
{
    m_604 = value;
}

// FUNCTION: STARFLEETOP 0x0040782f
void tShipSpecs::fn_0040782f( long value )
{
    m_608 = value;
}

// FUNCTION: STARFLEETOP 0x0040783c
void tShipSpecs::fn_0040783c( long value )
{
    m_60c = value;
}

// FUNCTION: STARFLEETOP 0x00407849
void tShipSpecs::fn_00407849( long value )
{
    m_610 = value;
}

// FUNCTION: STARFLEETOP 0x00407856
void tShipSpecs::fn_00407856( long value )
{
    m_614 = value;
}

// FUNCTION: STARFLEETOP 0x00407863
void tShipSpecs::fn_00407863( long value )
{
    m_618 = value;
}

// FUNCTION: STARFLEETOP 0x00407870
void tShipSpecs::fn_00407870( long value )
{
    m_61c = value;
}

// FUNCTION: STARFLEETOP 0x0040787d
void tShipSpecs::fn_0040787d( long value )
{
    m_620 = value;
}

// FUNCTION: STARFLEETOP 0x0040788a
void tShipSpecs::fn_0040788a( long value )
{
    m_624 = value;
}

// FUNCTION: STARFLEETOP 0x00407897
void tShipSpecs::fn_00407897( long value )
{
    m_628 = value;
}

// FUNCTION: STARFLEETOP 0x004078a4
void tShipSpecs::fn_004078a4( float value )
{
    m_62c = value;
}

// FUNCTION: STARFLEETOP 0x004078b1
void tShipSpecs::fn_004078b1( const char *value )
{
    strcpy( m_630, value );
}

#endif // fn_004075bf_setters_h
