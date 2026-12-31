#ifndef OP_UNSORTED___NON_RTTI_OBJECT_H
#define OP_UNSORTED___NON_RTTI_OBJECT_H

#include "bad_typeid.h"

// The C runtime's class.
class __non_rtti_object : public bad_typeid
{
public:
	__non_rtti_object(const char* what);
	__non_rtti_object(const __non_rtti_object& that);
};

#endif
