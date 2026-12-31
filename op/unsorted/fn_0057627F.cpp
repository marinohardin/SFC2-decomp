// Unit:      unsorted/fn_0057627F.cpp
// Functions: 0x0057627f to 0x00576372, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/FileDatabaseMgr.h"
#include "unsorted/c_005cf073_Object.h"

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

// HYPOTHESIS: a static auto_ptr at 0x00c38748, guarded destructor; its name and class are not
// known.
class g_00c38748_Owner
{
public:
	static c_auto_ptr<c_005cf073_Object> g_00c38748;
};

// FUNCTION: STARFLEETOP 0x00576300
// FUNCTION: STARFLEETOP 0x005762f4
// FUNCTION: STARFLEETOP 0x005762e5
c_auto_ptr<c_005cf073_Object> g_00c38748_Owner::g_00c38748;

// MATCH-ONLY: never called; a throw by value makes VC6 emit tDatabaseInfo's implicit
// destructor (0x00576372) out of line.
void fn_00576372_use( const nDatabase::tFileDatabaseMgr::tDatabaseInfo& info )
{
	throw info;
}

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00576372 ??1tDatabaseInfo@tFileDatabaseMgr@nDatabase@@UAE@XZ
