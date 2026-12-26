// Unit:      unsorted/fn_0068E3F0.cpp
// Functions: 0x0068e3f0 to 0x0068edd0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <vector>
#include "unsorted/tHtmlParser.h"
#include "unsorted/tImageSegment.h"
#include "unsorted/tTextLine.h"

// HYPOTHESIS: a vector of 0x54-byte elements whose destructor is 0x0068e4e0; not identified.
class fn_0068e4e0
{
public:
	~fn_0068e4e0();
	char pad[0x54];
};

class fn_0068ed40_Vec
{
public:
	void fn_0068ed40();
	int m0;
	fn_0068e4e0* m4;
	fn_0068e4e0* m8;
	fn_0068e4e0* mc;
};

// FUNCTION: STARFLEETOP 0x0068e560
void fn_0068d830_Item::fn_0068e560( tString &src, int align, tDir dir )
{
	tImageSegment *segment = fn_0068d480( src, align, dir );
	if ( segment )
	{
		segment->field_04 = f_2c;
		if ( f_30.mStrLen() )
		{
			segment->field_08 = f_30;
			f_30 = "";
		}
		tTextLine *line = (tTextLine *)f_04.back();
		if ( segment->field_32 + line->field_08
			> (unsigned short)( line->field_22 - line->field_24.field_05 - line->field_24.field_04 ) )
		{
			line = line->fn_0068c0f0( 0 );
			// MATCH-ONLY: the casts name the vectors' folded members by the element types the symbol
			// table knows them under.
			( (std::vector<unsigned long> *)&f_04 )->push_back( (unsigned long)(tHTMLLine *)line );
		}
		( (std::vector<tCoopThread*> *)&line->field_10 )->push_back( (tCoopThread *)segment );
		line->fn_0068bd70();
	}
}

// FUNCTION: STARFLEETOP 0x0068ed40
void fn_0068ed40_Vec::fn_0068ed40()
{
	fn_0068e4e0* end = m8;
	for (fn_0068e4e0* p = m4; p != end; ++p)
		p->~fn_0068e4e0();
	operator delete(m4);
	mc = m8 = m4 = 0;
}

#include "unsorted/fn_0068edd0_owner.h"
// The class is in the header; the empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x0068edd0
int * fn_0068edd0_owner::fn_0068edd0()
{
	return &m_28;
}
