// Unit:      unsorted/WONAPI__ServerOp.cpp
// Functions: 0x005d90a4 to 0x005d90a4, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/WONAPI__SocketOp.h"

// HYPOTHESIS: the bases and members, from the destructor's calls; only the two smart pointers'
// offsets are recovered.
namespace WONAPI { class AsyncOpWithTracker : public WONAPI::AsyncOp
	{
	public:
		virtual ~AsyncOpWithTracker();	// 0x005d90f6

	private:
		char field_4c[ 0x80 - 0x4c ];
	};
}

namespace WONAPI { class ServerOp : public WONAPI::AsyncOpWithTracker
	{
	private:
		SmartPtr< fn_0046de63_Object > field_80;
		SmartPtr< fn_0046de63_Object > field_84;
	};
}

// The implicit destructor, emitted by the helper at the end.
// FUNCTION: STARFLEETOP 0x005d90a4 ??1ServerOp@WONAPI@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the implicit destructor above, which no source
// line defines; not a function of the original.
void fn_emit_005d90a4( WONAPI::ServerOp* op )
{
	op->ServerOp::~ServerOp();
}
