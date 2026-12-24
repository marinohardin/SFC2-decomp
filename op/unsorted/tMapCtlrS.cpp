// Unit:      unsorted/tMapCtlrS.cpp

#include "Meta/Servers/Map/MapCtlrS.h"

// FUNCTION: STARFLEETOP 0x005b72c2
tMapCtlrS* tMapCtlrS::scalar_deleting_destructor( unsigned char flags )
{
	this->tMapCtlrS::~tMapCtlrS();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
