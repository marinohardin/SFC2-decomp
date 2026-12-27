//	unsorted/fn_0058642c_owner.h
//
//	The class whose methods build the mission matcher's procedures. Its functions are in
//	unsorted/fn_0058642C.cpp; tMissionMatcherRelayS's slot 4 (0x00586301) registers them.

#if !defined( fn_0058642c_owner_h )
#define fn_0058642c_owner_h

#include "Common/Thread/Optex.h"

namespace nAsyncMissionProcedures { class tTurnBreak; }
namespace nAsyncMissionProcedures { class tMatchCharacter; }
namespace nAsyncMissionProcedures { class tChooseMission; }
namespace nAsyncMissionProcedures { class tInitialize; }
namespace nAsyncMissionProcedures { class tForfeitCharacter; }

// The names 0x0058642c, 0x00586570 and 0x005865dd were written with before these classes were known.
typedef nAsyncMissionProcedures::tInitialize fn_0057bbb4_callback;
typedef nAsyncMissionProcedures::tChooseMission fn_0057727b_callback;
typedef nAsyncMissionProcedures::tForfeitCharacter fn_0057aec6_callback;

// The other object the methods build; the class is declared in unsorted/fn_0058642C.cpp.
class fn_0057ac8a_callback;

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_0058642c_owner {
public:
	void fn_0058642c( fn_0057bbb4_callback** out );
	void fn_00586496( nAsyncMissionProcedures::tTurnBreak** out );
	void fn_00586503( nAsyncMissionProcedures::tMatchCharacter** out );
	void fn_00586570( fn_0057727b_callback** out );
	void fn_005865dd( fn_0057aec6_callback** out );
	void fn_0058664a( fn_0057ac8a_callback** out );
	void fn_005866b3( void* value );
	unsigned char fn_0058642c_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_0058642c_padcc[ 4 ];
	void* field_d0;
	void* field_d4;
};

#endif
