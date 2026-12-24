// Unit:      unsorted/nStoredProcedureArguments__tRepairShipsRequest.cpp
// Functions: 0x00559449 to 0x005596b2, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/RepairShipsRequest.h"

// FUNCTION: STARFLEETOP 0x005594ad
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nStoredProcedureArguments::tRepairShipsRequest* nStoredProcedureArguments::tRepairShipsRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tRepairShipsRequest::~tRepairShipsRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
