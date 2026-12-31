// Unit:      unsorted/fn_005B6BD9.cpp
// Functions: 0x005b6bd9 to 0x005b6f26, 17 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/Log/LogStream.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b6bc3
void fn_005b6bc3()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: six static std::string members, as their guarded destructors show; their classes and
// names are not known.
class g_00c388a0_Owner
{
public:
	static std::string g_00c388a0;
};

// FUNCTION: STARFLEETOP 0x005b6c18
// FUNCTION: STARFLEETOP 0x005b6c0c
// FUNCTION: STARFLEETOP 0x005b6bd9
std::string g_00c388a0_Owner::g_00c388a0 = "ListeningPost";

class g_00c38888_Owner
{
public:
	static std::string g_00c38888;
};

// FUNCTION: STARFLEETOP 0x005b6c7e
// FUNCTION: STARFLEETOP 0x005b6c72
// FUNCTION: STARFLEETOP 0x005b6c3f
std::string g_00c38888_Owner::g_00c38888 = "BaseStation";

class g_00c38878_Owner
{
public:
	static std::string g_00c38878;
};

// FUNCTION: STARFLEETOP 0x005b6ce4
// FUNCTION: STARFLEETOP 0x005b6cd8
// FUNCTION: STARFLEETOP 0x005b6ca5
std::string g_00c38878_Owner::g_00c38878 = "BattleStation";

class g_00c38868_Owner
{
public:
	static std::string g_00c38868;
};

// FUNCTION: STARFLEETOP 0x005b6d4a
// FUNCTION: STARFLEETOP 0x005b6d3e
// FUNCTION: STARFLEETOP 0x005b6d0b
std::string g_00c38868_Owner::g_00c38868 = "StarBase";

class g_00c38858_Owner
{
public:
	static std::string g_00c38858;
};

// FUNCTION: STARFLEETOP 0x005b6db0
// FUNCTION: STARFLEETOP 0x005b6da4
// FUNCTION: STARFLEETOP 0x005b6d71
std::string g_00c38858_Owner::g_00c38858 = "Weapons Platform";

class g_00c38848_Owner
{
public:
	static std::string g_00c38848;
};

// FUNCTION: STARFLEETOP 0x005b6e16
// FUNCTION: STARFLEETOP 0x005b6e0a
// FUNCTION: STARFLEETOP 0x005b6dd7
std::string g_00c38848_Owner::g_00c38848 = "Unknown Base Type";

#include "unsorted/c_005cf073_Object.h"
#include "unsorted/c_auto_ptr.h"

class g_00c38840_Owner
{
public:
	static c_auto_ptr<c_005cf073_Object> g_00c38840;
};

// HYPOTHESIS: a static member, as its guarded destructor shows; its class is not known. The
// compiler emits its initializer, its atexit registration and its destructor.
// FUNCTION: STARFLEETOP 0x005b6e58
// FUNCTION: STARFLEETOP 0x005b6e4c
// FUNCTION: STARFLEETOP 0x005b6e3d
c_auto_ptr<c_005cf073_Object> g_00c38840_Owner::g_00c38840;

// FUNCTION: STARFLEETOP 0x005b6e73
c_005cf073_Object *fn_005b6e73()
{
	if ( g_00c38840_Owner::g_00c38840.get() == 0 )
		g_00c38840_Owner::g_00c38840 = c_auto_ptr<c_005cf073_Object>( new c_005cf073_Object );
	return g_00c38840_Owner::g_00c38840.get();
}

// FUNCTION: STARFLEETOP 0x005b6edd
// HYPOTHESIS: maps a ship class type to its bit flag; names of the types are not recovered.
long __stdcall fn_005b6edd( long classType )
{
	switch( classType )
	{
	case 0xd:
		return 0x10;
	case 0xe:
		return 4;
	case 0xf:
		return 2;
	case 0x10:
		return 1;
	case 0x13:
		return 8;
	default:
		nLog::error << "Unknown class type" << nLog::report;
		return 0;
	}
}

// FUNCTION: STARFLEETOP 0x005b6f26
// HYPOTHESIS: the argument is a ship class bit flag as fn_005b6edd returns it.
void* __stdcall fn_005b6f26( long classFlag )
{
	switch( classFlag )
	{
	case 1:
		return &g_00c38868_Owner::g_00c38868;
	case 2:
		return &g_00c38878_Owner::g_00c38878;
	case 4:
		return &g_00c38888_Owner::g_00c38888;
	case 8:
		return &g_00c38858_Owner::g_00c38858;
	case 0x10:
		return &g_00c388a0_Owner::g_00c388a0;
	default:
		return &g_00c38848_Owner::g_00c38848;
	}
}
