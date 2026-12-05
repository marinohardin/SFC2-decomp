// Unit:      unsorted/tPlayerInfoPanel.cpp
// Functions: 0x005fe97e to 0x005fec3d, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_005717f7_vector.h"

class tObject_005391b0;

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it at 0x005fe99a.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store (as in Source/MetaClient/MetaClientMap/MetaViewPortHandler.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// HYPOTHESIS: the base is the class whose destructor 0x006075e2 this class's destructor ends in;
// only its size (up to this class's first member) and the optex 0x005fec24 locks are taken from
// these bytes.
class tMetaClientPanel
{
public:
	virtual ~tMetaClientPanel();

protected:
	int8u field_4[0xb8 - 0x4];
	tOptex field_b8;
	int8u field_cc[0xd8 - 0xcc];
};

class tPlayerInfoPanel : public tMetaClientPanel
{
public:
	virtual ~tPlayerInfoPanel();
	// HYPOTHESIS: eight unused argument words (the original pops 0x20 bytes); their types and the
	// slot's place among the base's virtuals are not recovered.
	virtual void fn_005fec24( long, long, long, long, long, long, long, long );

protected:
	fn_005717f7_vector field_d8;
	std::vector< std::string > field_e8;
	fn_005717f7_vector field_f8;
	// HYPOTHESIS: the pointee is the class whose Delete instantiation 0x005ff84a is.
	tSingleAccessWrapper< tObject_005391b0 > field_108;
};

// FUNCTION: STARFLEETOP 0x005fe97e
// FUNCTION: STARFLEETOP 0x005fe99a
tPlayerInfoPanel::~tPlayerInfoPanel()
{
}

// FUNCTION: STARFLEETOP 0x005fec24
void tPlayerInfoPanel::fn_005fec24( long, long, long, long, long, long, long, long )
{
	field_b8.Enter();
	field_b8.Leave();
}
