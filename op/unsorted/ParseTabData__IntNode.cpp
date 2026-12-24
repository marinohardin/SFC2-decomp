// Unit:      unsorted/ParseTabData__IntNode.cpp
// Functions: 0x0050e1bb to 0x0050e1bb, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/ParseSFCSoundTable.h"

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member. The original calls the base's
// destructor out of line, so the inline one is not expanded here.
#pragma inline_depth( 0 )
// FUNCTION: STARFLEETOP 0x0050e1bb
ParseTabData::IntNode* ParseTabData::IntNode::scalar_deleting_destructor( unsigned char flags )
{
	this->RowColNode::~RowColNode();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()
