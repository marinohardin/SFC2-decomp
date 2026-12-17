#include "unsorted/tETrait_Creator.h"
// The class is declared there; empty lines keep the line numbers.










// FUNCTION: STARFLEETOP 0x0040fea0
tETrait_Creator::tETrait_Creator()
{
	mNext = sFirst;
	sFirst = this;
}

// FUNCTION: STARFLEETOP 0x0040feb7
// FUNCTION: STARFLEETOP 0x0040fed3
tETrait_Creator::~tETrait_Creator()
{
	tETrait_Creator* p = sFirst;
	while (p) {
		if (p == this) {
			if (sFirst == this)
				sFirst = mNext;
			return;
		}
		p = p->mNext;
	}
}
