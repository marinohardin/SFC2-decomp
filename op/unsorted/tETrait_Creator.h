//	tETrait_Creator.h: tETrait_Creator. Its functions are in unsorted/tETrait_Creator.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef tETrait_Creator_h
#define tETrait_Creator_h 1

// HYPOTHESIS: tETrait_Creator links itself into a global list of creators; the
// member and list-head names are guesses.
class tETrait_Creator
{
public:
	tETrait_Creator();
	virtual ~tETrait_Creator();

	tETrait_Creator* mNext;
	static tETrait_Creator* sFirst;
};

#endif	// tETrait_Creator_h
