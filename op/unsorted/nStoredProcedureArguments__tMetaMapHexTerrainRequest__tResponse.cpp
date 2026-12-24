// Unit:      unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.cpp
// Functions: 0x005782f3 to 0x005783c9, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#define TMETAMAPHEXTERRAINRESPONSE_TYPED_MEMBERS	// MATCH-ONLY: see the header
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h"

// FUNCTION: STARFLEETOP 0x005782f3
nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse::tResponse() :
	m_10( false )
{
}

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x0057835f ??1tResponse@tMetaMapHexTerrainRequest@nStoredProcedureArguments@@UAE@XZ

// MATCH-ONLY: the compiler's scalar deleting destructor, written out as a member.
// FUNCTION: STARFLEETOP 0x005783c9
nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse* nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
