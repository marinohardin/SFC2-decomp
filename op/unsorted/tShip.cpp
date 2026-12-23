//	tShip.cpp

#include "unsorted/tShip.h"

// FUNCTION: STARFLEETOP 0x00545737
tShip::tShip()
	: tDatabaseObject( 0 ),
	  field_0x58( 0 ),
	  field_0x5c( 0 ),
	  field_0x60( 3 ),
	  field_0x64( 0 ),
	  field_0x68( 0 ),
	  field_0x7c( 0 ),
	  field_0x80( "NoName" ),
	  field_0x430( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0054601b
const char* tShip::SQLTableName() const
{
	return "Ship";
}

// FUNCTION: STARFLEETOP 0x00546021
const char* tShip::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, Owner, IsInAuction, Race, ClassType, BPV, EPV, ShipClassName, TurnCreated, Name, DamageSize, Damage, StoresSize, Stores, OfficersSize, Officers, Flags ) ";
}
