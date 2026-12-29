#include "Common/Database/DatabaseID.h"
#include "unsorted/tgPrefsPart.h"

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x006fa440
bool tID::IsValid() const
{
	return fObjectID != 0 ? true : false;
}

}

// tgPrefsPart is declared in unsorted/tgPrefsPart.h; empty lines keep the line numbers.











// FUNCTION: STARFLEETOP 0x006fa450
void tgPrefsPart::mActivate( void )
{
	fField0c = 0;
}

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x006fa460
bool tID::operator==( const tID& compare ) const
{
	return fObjectID == compare.fObjectID ? true : false;
}

// FUNCTION: STARFLEETOP 0x006fa470
bool tID::operator!=( const tID& compare ) const
{
	return fObjectID != compare.fObjectID ? true : false;
}

// FUNCTION: STARFLEETOP 0x006fa480
bool tID::operator<( const tID& compare ) const
{
	return fObjectID < compare.fObjectID ? true : false;
}

}
