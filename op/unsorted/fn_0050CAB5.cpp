// Unit:      unsorted/fn_0050CAB5.cpp
// Functions: 0x0050cab5 to 0x0050cef5, 8 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tbasicsoundfilezip.h"

// FUNCTION: STARFLEETOP 0x0050cb19
tSndZipInfoMgr::~tSndZipInfoMgr()
{
	mDone();
}

void __cdecl fn_007364c0(char *aDest, const char *aSource);

// HYPOTHESIS: class and member types are not known; layout from the bytes only.
class fn_0050cec5_Owner
{
public:
	class tMember
	{
	public:
		void fn_0050deb5(const char **, const char *, char *);
	};

	void fn_0050cec5(const char *);

protected:
	char		pad_0[0x24];
	tMember		field_24;
	const char	*field_28;
};

// FUNCTION: STARFLEETOP 0x0050cec5
void fn_0050cec5_Owner::fn_0050cec5(const char *aName)
{
	char buf[16];
	fn_007364c0(buf, aName);
	field_24.fn_0050deb5(&aName, field_28, buf);
}
