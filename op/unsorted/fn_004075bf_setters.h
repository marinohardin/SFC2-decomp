//	fn_004075bf_setters.h: the ship list columns' setters of single fields of a ship's specs.
// Evidence:  calls (original name and file unknown)
// MATCH-ONLY: defined in a header that only unsorted/fn_00406000.cpp includes. After that file's
// own code the listing does not name it again, so the harness would read these as a header's.

#ifndef fn_004075bf_setters_h
#define fn_004075bf_setters_h 1

#define TSHIPSPECS_COLUMN_SETTERS
#include "unsorted/tShipSpecs.h"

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

#endif // fn_004075bf_setters_h
