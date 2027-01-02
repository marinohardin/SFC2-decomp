//	tMapObject.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

// MATCH-ONLY: see unsorted/fn_005298A6.h.
#define FN_005298A6_NOTHROW 1
#include "unsorted/tMapObject.h"

// FUNCTION: STARFLEETOP 0x00529952
tMapObject::tMapObject()
	: m28(false)
{
}

// FUNCTION: STARFLEETOP 0x0052998f
tMapObject::tMapObject( int param1, int param2, int param3, bool param4, int param5, int param6, std::string param7 )
	: m04((eMapObjectType)param1, param5, (eMapObjectType)param6, param7), m28(param4)
{
	m20.m_field0 = param2;
	m20.m_field4 = param3;
}

// FUNCTION: STARFLEETOP 0x00529973
// FUNCTION: STARFLEETOP 0x00529a1d
tMapObject::~tMapObject()
{
}
