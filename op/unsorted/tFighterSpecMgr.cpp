#include "unsorted/tFighterSpecMgr.h"

// FUNCTION: STARFLEETOP 0x00401c9c
tFighterSpecMgr::tFighterSpecMgr()
    : m20(0), m24(0)
{
    fn_00401ff6();
}

// The destructor of the string list is claimed in fn_00402000.cpp; declared so this unit calls it.
template<>
std::vector<std::string>::~vector();

// FUNCTION: STARFLEETOP 0x00401cf7
// FUNCTION: STARFLEETOP 0x00401d13
tFighterSpecMgr::~tFighterSpecMgr()
{
    delete m0c;
}
