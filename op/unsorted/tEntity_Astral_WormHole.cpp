//	tEntity_Astral_WormHole.cpp: tEntity_Astral_WormHole, an astral entity.

// HYPOTHESIS: only the members matched code needs are declared; the base classes and
// the earlier virtual slots are not yet declared.
class tEntity_Astral_WormHole
{
public:
	virtual int vfunction18();	// HYPOTHESIS: overrides tEntity's slot 18, which returns an int
};

// FUNCTION: STARFLEETOP 0x0041163c
int tEntity_Astral_WormHole::vfunction18()
{
	return 0x1a;
}
