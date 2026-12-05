//	tEntity_Astral_Organian.cpp: tEntity_Astral_Organian, an astral entity.

// HYPOTHESIS: only the members matched code needs are declared; the base classes and
// the earlier virtual slots are not yet declared.
class tEntity_Astral_Organian
{
public:
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
};

// FUNCTION: STARFLEETOP 0x004118b6
int tEntity_Astral_Organian::vfunction18()
{
	return 0x1c;
}
