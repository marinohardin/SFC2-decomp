// Unit:      unsorted/fn_00576000.cpp
// Functions: 0x00576027 to 0x005760f0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncDatabaseProcedure__tAddNews.h"
#include "unsorted/nAsyncDatabaseProcedure__tGetNews.h"
#include "unsorted/nAsyncDatabaseProcedure__tKillNews.h"

// HYPOTHESIS: the owner holding the database at +0xd0 is unnamed
class fn_00576027_owner
{
public:
	void fn_00576027(nAsyncDatabaseProcedure::tAddNews** out);
	char m_pad[0xd0];
	void* m_d0;
};

// FUNCTION: STARFLEETOP 0x00576027
void fn_00576027_owner::fn_00576027(nAsyncDatabaseProcedure::tAddNews** out)
{
	*out = new nAsyncDatabaseProcedure::tAddNews( (nAsyncDatabaseProcedure::tAsyncDatabase*)m_d0 );
}

// HYPOTHESIS: the owner holding the database at +0xd0 is unnamed
class fn_0057606a_owner
{
public:
	void fn_0057606a(nAsyncDatabaseProcedure::tGetNews** out);
	char m_pad[0xd0];
	void* m_d0;
};

// FUNCTION: STARFLEETOP 0x0057606a
void fn_0057606a_owner::fn_0057606a(nAsyncDatabaseProcedure::tGetNews** out)
{
	*out = new nAsyncDatabaseProcedure::tGetNews( (nAsyncDatabaseProcedure::tAsyncDatabase*)m_d0 );
}

// HYPOTHESIS: the owner holding the database at +0xd0 is unnamed
class fn_005760ad_owner
{
public:
	void fn_005760ad(nAsyncDatabaseProcedure::tKillNews** out);
	char m_pad[0xd0];
	void* m_d0;
};

// FUNCTION: STARFLEETOP 0x005760ad
void fn_005760ad_owner::fn_005760ad(nAsyncDatabaseProcedure::tKillNews** out)
{
	*out = new nAsyncDatabaseProcedure::tKillNews( (nAsyncDatabaseProcedure::tAsyncDatabase*)m_d0 );
}

#include "Common/Callback.h"

namespace nSwitch
{
	class tAsyncProcedure;
}

// The deleting destructor of tCallback<nSwitch::tAsyncProcedure**>.
// ~tCallback is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x005760f0 ??_G?$tCallback@PAPAVtAsyncProcedure@nSwitch@@@@UAEPAXI@Z

// The SDK's template body, which Common/Callback.h leaves to the units that instantiate it.
// FUNCTION: STARFLEETOP 0x005d07c4
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCallback< nSwitch::tAsyncProcedure** >;
