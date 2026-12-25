//	tTextSegment.h: name from the RTTI; original file unknown.

#ifndef tTextSegment_h
#define tTextSegment_h 1

// HYPOTHESIS: only what the deleting destructor needs is declared; the layout is not recovered.
class tTextSegment
{
public:
	virtual ~tTextSegment();
	tTextSegment *fn_0068ee30( unsigned char flags );
};

#endif	// tTextSegment_h
