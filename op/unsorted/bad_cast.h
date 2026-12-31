#ifndef OP_UNSORTED_BAD_CAST_H
#define OP_UNSORTED_BAD_CAST_H

#include "exception.h"

// The C runtime's class.
class bad_cast : public exception
{
public:
	bad_cast(const char* const& what);
	bad_cast(const bad_cast& that);
};

#endif
