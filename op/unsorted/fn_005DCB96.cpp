// Unit:      unsorted/fn_005DCB96.cpp
// Functions: 0x005dcb69 to 0x005dd09d; original file unknown.
// The strings' destructors are guarded, so each is a static member; their classes are stand-ins.

#include <string>

#include "Tiger/tvectormath.h"
#include "unsorted/g_00c389b0_Owner.h"
#include "unsorted/g_00c389a0_Owner.h"
#include "unsorted/g_00c38990_Owner.h"
#include "unsorted/g_00c38980_Owner.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005dcb69
void fn_005dcb69()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c38aa0; its name is not known.
// FUNCTION: STARFLEETOP 0x005dcb7a
tMatrix g_00c38aa0;

// HYPOTHESIS: a static std::string member at 0x00c38a90; its class and name are not known.
class g_00c38a90_Owner
{
public:
	static std::string g_00c38a90;
};

// FUNCTION: STARFLEETOP 0x005dcbd5
// FUNCTION: STARFLEETOP 0x005dcbc9
// FUNCTION: STARFLEETOP 0x005dcb96
std::string g_00c38a90_Owner::g_00c38a90 = "MetaNewsText";

// HYPOTHESIS: a static std::string member at 0x00c38a78; its class and name are not known.
class g_00c38a78_Owner
{
public:
	static std::string g_00c38a78;
};

// FUNCTION: STARFLEETOP 0x005dcc3b
// FUNCTION: STARFLEETOP 0x005dcc2f
// FUNCTION: STARFLEETOP 0x005dcbfc
std::string g_00c38a78_Owner::g_00c38a78 = "Sorted By Time";

// HYPOTHESIS: a static std::string member at 0x00c38a68; its class and name are not known.
class g_00c38a68_Owner
{
public:
	static std::string g_00c38a68;
};

// FUNCTION: STARFLEETOP 0x005dcca1
// FUNCTION: STARFLEETOP 0x005dcc95
// FUNCTION: STARFLEETOP 0x005dcc62
std::string g_00c38a68_Owner::g_00c38a68 = "Sorted By Category";

// HYPOTHESIS: a static std::string member at 0x00c38a58; its class and name are not known.
class g_00c38a58_Owner
{
public:
	static std::string g_00c38a58;
};

// FUNCTION: STARFLEETOP 0x005dcd07
// FUNCTION: STARFLEETOP 0x005dccfb
// FUNCTION: STARFLEETOP 0x005dccc8
std::string g_00c38a58_Owner::g_00c38a58 = "Sorted By Urgency";

// HYPOTHESIS: a static std::string member at 0x00c38a48; its class and name are not known.
class g_00c38a48_Owner
{
public:
	static std::string g_00c38a48;
};

// FUNCTION: STARFLEETOP 0x005dcd6d
// FUNCTION: STARFLEETOP 0x005dcd61
// FUNCTION: STARFLEETOP 0x005dcd2e
std::string g_00c38a48_Owner::g_00c38a48 = " -- ON";

// HYPOTHESIS: a static std::string member at 0x00c38a38; its class and name are not known.
class g_00c38a38_Owner
{
public:
	static std::string g_00c38a38;
};

// FUNCTION: STARFLEETOP 0x005dcdd3
// FUNCTION: STARFLEETOP 0x005dcdc7
// FUNCTION: STARFLEETOP 0x005dcd94
std::string g_00c38a38_Owner::g_00c38a38 = " -- OFF";

// HYPOTHESIS: a static std::string member at 0x00c38a28; its class and name are not known.
class g_00c38a28_Owner
{
public:
	static std::string g_00c38a28;
};

// FUNCTION: STARFLEETOP 0x005dce39
// FUNCTION: STARFLEETOP 0x005dce2d
// FUNCTION: STARFLEETOP 0x005dcdfa
std::string g_00c38a28_Owner::g_00c38a28 = "Universal";

// HYPOTHESIS: a static std::string member at 0x00c38a18; its class and name are not known.
class g_00c38a18_Owner
{
public:
	static std::string g_00c38a18;
};

// FUNCTION: STARFLEETOP 0x005dce9f
// FUNCTION: STARFLEETOP 0x005dce93
// FUNCTION: STARFLEETOP 0x005dce60
std::string g_00c38a18_Owner::g_00c38a18 = "Personal";

// HYPOTHESIS: a static std::string member at 0x00c38a08; its class and name are not known.
class g_00c38a08_Owner
{
public:
	static std::string g_00c38a08;
};

// FUNCTION: STARFLEETOP 0x005dcf05
// FUNCTION: STARFLEETOP 0x005dcef9
// FUNCTION: STARFLEETOP 0x005dcec6
std::string g_00c38a08_Owner::g_00c38a08 = "Empire";

// HYPOTHESIS: a static std::string member at 0x00c389f0; its class and name are not known.
class g_00c389f0_Owner
{
public:
	static std::string g_00c389f0;
};

// FUNCTION: STARFLEETOP 0x005dcf6b
// FUNCTION: STARFLEETOP 0x005dcf5f
// FUNCTION: STARFLEETOP 0x005dcf2c
std::string g_00c389f0_Owner::g_00c389f0 = "Zeit";

// HYPOTHESIS: a static std::string member at 0x00c389e0; its class and name are not known.
class g_00c389e0_Owner
{
public:
	static std::string g_00c389e0;
};

// FUNCTION: STARFLEETOP 0x005dcfd1
// FUNCTION: STARFLEETOP 0x005dcfc5
// FUNCTION: STARFLEETOP 0x005dcf92
std::string g_00c389e0_Owner::g_00c389e0 = "Kategorie";

// HYPOTHESIS: a static std::string member at 0x00c389d0; its class and name are not known.
class g_00c389d0_Owner
{
public:
	static std::string g_00c389d0;
};

// FUNCTION: STARFLEETOP 0x005dd037
// FUNCTION: STARFLEETOP 0x005dd02b
// FUNCTION: STARFLEETOP 0x005dcff8
std::string g_00c389d0_Owner::g_00c389d0 = "Dringlichkeit";

// HYPOTHESIS: a static std::string member at 0x00c389c0; its class and name are not known.
class g_00c389c0_Owner
{
public:
	static std::string g_00c389c0;
};

// FUNCTION: STARFLEETOP 0x005dd09d
// FUNCTION: STARFLEETOP 0x005dd091
// FUNCTION: STARFLEETOP 0x005dd05e
std::string g_00c389c0_Owner::g_00c389c0 = " -- Ein";

// FUNCTION: STARFLEETOP 0x005dd103
// FUNCTION: STARFLEETOP 0x005dd0f7
// FUNCTION: STARFLEETOP 0x005dd0c4
std::string g_00c389b0_Owner::g_00c389b0 = " -- Aus";

// FUNCTION: STARFLEETOP 0x005dd169
// FUNCTION: STARFLEETOP 0x005dd15d
// FUNCTION: STARFLEETOP 0x005dd12a
std::string g_00c389a0_Owner::g_00c389a0 = "Universal";

// FUNCTION: STARFLEETOP 0x005dd1cf
// FUNCTION: STARFLEETOP 0x005dd1c3
// FUNCTION: STARFLEETOP 0x005dd190
std::string g_00c38990_Owner::g_00c38990 = "Pers\xf6nlich";

// FUNCTION: STARFLEETOP 0x005dd235
// FUNCTION: STARFLEETOP 0x005dd229
// FUNCTION: STARFLEETOP 0x005dd1f6
std::string g_00c38980_Owner::g_00c38980 = "Imperium";
