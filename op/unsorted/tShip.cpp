//	tShip.cpp

#include "unsorted/tShip.h"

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
