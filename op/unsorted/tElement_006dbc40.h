#ifndef tElement_006dbc40_h
#define tElement_006dbc40_h 1

// HYPOTHESIS: the element of the list and the set of unsorted/fn_006D2000.cpp. Only its
// destructor (0x006dbc40) is known.
class tElement_006dbc40
{
public:
#ifdef TELEMENT_006DBC40_COPY	// MATCH-ONLY: only the unit of 0x006dcd00 expands the copy constructor
	tElement_006dbc40( const tElement_006dbc40& other );
#endif
	~tElement_006dbc40();

	int	field_0;	// HYPOTHESIS: the set below keeps its colour byte 4 bytes into the value
};

#endif	// tElement_006dbc40_h
