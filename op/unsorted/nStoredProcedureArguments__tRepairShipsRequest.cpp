// Unit:      unsorted/nStoredProcedureArguments__tRepairShipsRequest.cpp
// Functions: 0x00559449 to 0x005596b2, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/RepairShipsRequest.h"
#include "unsorted/fn_00558fc6_Tree.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x005594ad
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tRepairShipsRequest* tRepairShipsRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tRepairShipsRequest::~tRepairShipsRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005594c9
tRepairShipsRequest::tRepairShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  m_18( param_3 ),
	  m_28( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0055956e
tRepairShipsRequest::tRepairShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const std::vector<nDatabase::tID>& param_4, const std::map< std::string, double >& param_5 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  m_18( param_3 ),
	  m_28( param_4 ),
	  m_38( param_5 )
{
}

// FUNCTION: STARFLEETOP 0x00559625
tRepairShipsRequest::~tRepairShipsRequest()
{
}

}
