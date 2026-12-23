// Unit:      Source/MetaClient/MetaClientMission/MetaClientMissionPanel.cpp
// Functions: 0x005ecf43 to 0x005ecf43, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/SmartPtr.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"

tMatchedMission *fn_005edc3b();

// FUNCTION: STARFLEETOP 0x005ecf43
tMetaClientMissionPanel::tMetaClientMissionPanel() :
	field_154( false ),
	field_1a4( false ),
	field_1a8( fn_005d27f1()->fn_005d2ff1() )
{
	fn_0042a480_object* character = &*gObject_0092deb4->fn_004d16b2();
#line 99
	validate( character );
	fn_005edc3b()->fn_005ede6f();
}
