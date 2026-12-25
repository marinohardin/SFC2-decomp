//	tHTMLSegment.h: name from the RTTI; original file unknown.

#ifndef tHTMLSegment_h
#define tHTMLSegment_h 1

// HYPOTHESIS: only what the deleting destructor needs is declared; the layout is not recovered.
class tHTMLSegment
{
public:
	virtual ~tHTMLSegment();
	tHTMLSegment *fn_0068ee10( unsigned char flags );
};

#endif	// tHTMLSegment_h
