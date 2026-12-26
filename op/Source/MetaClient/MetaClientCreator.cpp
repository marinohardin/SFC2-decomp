// Unit:      Source/MetaClient/MetaClientCreator.cpp
// Functions: 0x00607460 to 0x00607460, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tObject_0092deb4.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// HYPOTHESIS: the casts on m_0x04: it is a tUniqueName, whose assignment (0x00715500) is declared on
// fn_00715500_Object. MATCH-ONLY: the other cast names the folded operator* (0x00604259).
// FUNCTION: STARFLEETOP 0x00607460
void *tMetaClientCreator::vfunction2()
{
	if( !m_0x34.empty() )
	{
		fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
#line 44
		validate( character );
		( (fn_00715500_Object*)m_0x04 )->fn_00715500( (int32u)&nSwitch::tUniqueName( m_0x34, character->FUN_0042a99a() ) );
	}
	else
	{
		( (fn_00715500_Object*)m_0x04 )->fn_00715500( (int32u)&nSwitch::tUniqueName() );
	}
	// MATCH-ONLY: VC6 takes the qualified call only through an unqualified name.
	typedef nSwitch::tCreateHandler tCreateHandler;
	return tCreateHandler::vfunction2();
}
#line 46 "MetaClientCreator.cpp"
