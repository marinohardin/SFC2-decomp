#include "Common/DataStore/Streamable.h"

namespace nDataStore
{

// FUNCTION: STARFLEETOP 0x00427366
void* tStreamable::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tStreamable::~tStreamable();
	if (flags & 1)
		::operator delete(this);
	return this;
}

}
