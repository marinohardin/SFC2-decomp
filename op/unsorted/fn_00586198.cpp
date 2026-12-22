// Unit:      unsorted/fn_00586198.cpp
// Functions: 0x00586198 to 0x00586198, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"

// HYPOTHESIS: the two parts the constructor builds are unknown; only their constructors (0x00582a19,
// 0x005829e7) and the 0x23c bytes the first one takes are evidence.
class fn_00586198_part
{
public:
	fn_00586198_part();
	char m_00[0x23c];
};

class fn_00586198_other
{
public:
	fn_00586198_other();
	char m_00[4];
};

// HYPOTHESIS: a relay (it builds tRelay and sets its own vftable last); the owner's name is not recovered.
class fn_00586198_owner : public tRelay
{
public:
	fn_00586198_owner();
	virtual ~fn_00586198_owner();

	fn_00586198_part *m_d0;
	int m_d4;
	fn_00586198_other m_d8;
};

// FUNCTION: STARFLEETOP 0x00586198
fn_00586198_owner::fn_00586198_owner() : m_d0( new fn_00586198_part )
{
}
