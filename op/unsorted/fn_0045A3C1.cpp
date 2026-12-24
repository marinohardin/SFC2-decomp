// Unit:      unsorted/fn_0045A3C1.cpp
// Functions: 0x0045a3c1 to 0x0045ad95, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tgthread.h"

#include "Tiger/tstring.h"

// HYPOTHESIS: the class is not known; its destructor destroys the two strings.
class fn_0045a3c1_owner
{
public:
	~fn_0045a3c1_owner();

	char	pad00[0x10];
	tString	field_10;
	tString	field_38;
};

// FUNCTION: STARFLEETOP 0x0045a3c1
fn_0045a3c1_owner::~fn_0045a3c1_owner()
{
	// The body is empty in the original: the compiler destroys the two members.
}

struct fn_0045a7c2_Object;

// MATCH-ONLY: access declarations, so that a free function reaches tPart's protected list.
struct fn_0045a7c2_access : public tPart
{
	tPart::fStaticPartActivateCount;
	tPart::fStaticPartActivateList;
};

// HYPOTHESIS: the body is GenAbstractBinding's Search_ for tCoopThreadPart (the type descriptor
// at 0x0083f288); the callers know it as a free function. Short of exact only in the name of the
// cached pointer: the symbol table knows 0x0090bf7c as the static of
// tCoopThreadPart::Search_tCoopThreadPart.
// FUNCTION: STARFLEETOP 0x0045a7c2
fn_0045a7c2_Object* fn_0045a7c2()
{
	static	tCoopThreadPart	*partCachePtr = (tCoopThreadPart*) NULL;
	if (partCachePtr)	return	(fn_0045a7c2_Object*)partCachePtr;
	else
	{
		for( int idx = 0; idx<fn_0045a7c2_access::fStaticPartActivateCount; idx++)
		{
			tCoopThreadPart	*bindResult = dynamic_cast< tCoopThreadPart *>(fn_0045a7c2_access::fStaticPartActivateList[idx] );
			if (bindResult)
			{
				tPart::mAddToPartCachePtrList( (tPart**)&partCachePtr );
				partCachePtr = bindResult;
				return (fn_0045a7c2_Object*)bindResult;
			}
		}
		throw	tPart::tPartBindingException();
		return (kFalse);
	}
}
