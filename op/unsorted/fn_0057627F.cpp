// Unit:      unsorted/fn_0057627F.cpp
// Functions: 0x0057627f to 0x00576372, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/FileDatabaseMgr.h"
#include "unsorted/c_auto_ptr.h"
#include "unsorted/fn_00607364_holder.h"

#include <string>
#include "unsorted/g_00c38758_Owner.h"
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00576269 _$E21
fn_004bd431_Object g_00576269_object;

// HYPOTHESIS: a static std::string at 0x00c38758, guarded destructor; its class and name are not
// known.
// FUNCTION: STARFLEETOP 0x005762be
// FUNCTION: STARFLEETOP 0x005762b2
// FUNCTION: STARFLEETOP 0x0057627f
std::string g_00c38758_Owner::g_00c38758 = "camp.info";

// The auto_ptr of the file database manager (0x00576475). MATCH-ONLY: the original calls the shared
// copy of its destructor (0x00607364), claimed on fn_00607364_holder.
class tSFCFileDatabaseMgr;
template<class _Ty> inline c_auto_ptr<_Ty>::~c_auto_ptr() { ( (fn_00607364_holder*)this )->fn_00607364(); }

// HYPOTHESIS: a static member at 0x00c38748, for its destructor is guarded; its class is not known.
class g_00c38748_Owner
{
public:
	static c_auto_ptr<tSFCFileDatabaseMgr> g_00c38748;
};

// FUNCTION: STARFLEETOP 0x00576300
// FUNCTION: STARFLEETOP 0x005762f4
// FUNCTION: STARFLEETOP 0x005762e5
c_auto_ptr<tSFCFileDatabaseMgr> g_00c38748_Owner::g_00c38748;

// MATCH-ONLY: never called; a throw by value makes VC6 emit tDatabaseInfo's implicit
// destructor (0x00576372) out of line.
void fn_00576372_use( const nDatabase::tFileDatabaseMgr::tDatabaseInfo& info )
{
	throw info;
}

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00576372 ??1tDatabaseInfo@tFileDatabaseMgr@nDatabase@@UAE@XZ
