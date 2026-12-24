// Unit:      unsorted/fn_0045A3C1.cpp
// Functions: 0x0045a3c1 to 0x0045ad95, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tgthread.h"

#include "Tiger/tstring.h"

#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_00426e9b_Class.h"
#include "unsorted/fn_0045a7c2_Object.h"
#include "unsorted/fn_0045d459_Object.h"
#include "Source/shipsys/tractor.h"

extern tEntityMgr g_008e1060;
extern char g_00917e74;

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

// HYPOTHESIS: calls slot 2 of every entity in the list.
// FUNCTION: STARFLEETOP 0x0045a4f9
void fn_004587a5_Object::fn_0045a4f9()
{
	tEntity *entity = g_008e1060.fn_0055f269();
	while (entity)
	{
		tEntity *next = entity->fPrev;
		entity->vfunction3();
		entity = next;
	}
}

// MATCH-ONLY: an access declaration, so that the function below reaches tEntityMgr's protected
// host flag.
struct fn_0045a51a_access : public tEntityMgr
{
	tEntityMgr::fHost;
};

// FUNCTION: STARFLEETOP 0x0045a51a
void fn_004587a5_Object::fn_0045a51a()
{
	g_00917e74 = 0;
	fn_0045a580();
	int state = gNetControl.fn_004317bd();
	if (state == 0)
	{
		gNetControl.fn_00431917();
		state = gNetControl.fn_004317bd();
	}
	if (state == 1)
	{
		gNetControl.fn_004325a9(8);
		state = gNetControl.fn_004317bd();
	}
	if (state & 2)
	{
		gNetControl.fn_004319c0();
		g_008e1060.mSetPlayerNumber(gNetControl.fn_00431c79());
		static_cast<fn_0045a51a_access &>(g_008e1060).fHost = kTrue;
	}
}

extern fn_00426e9b_Class *g_0090be60;
extern tObject_00455897 *g_0090be5c;	// the tractor clumps
extern fn_0045d459_Object g_0090bed8;
extern int g_008e0824;
extern int g_00c7c140;

fn_0045a7c2_Object* fn_0045a7c2();

// FUNCTION: STARFLEETOP 0x0045a720
void fn_004587a5_Object::fn_0045a720()
{
	if (g_0090be60)
	{
		gObject_0092deb4->fn_004d16ec();
		if (g_0090be60)
			g_0090be60->fn_00426ee2();
	}
	if (g_0090be5c)
	{
		tObject_00455897 *clumps = g_0090be5c;
		if (clumps)
		{
			clumps->fn_00455897();
			operator delete(clumps);
		}
		g_0090be5c = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0045a76a
void fn_004587a5_Object::fn_0045a76a()
{
	g_0090bed8.fn_0045d459();
	g_008e0824 = g_00c7c140;
	fn_0045a7c2()->v44();
	fn_00458b0c();
	fn_0045a7c2()->v44();
	if (m01)
		fn_004589a0();
	else
		fn_0045a3f7();
	fn_0045a7c2()->v44();
}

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
