// Unit:      unsorted/fn_005D46A1.cpp
// Functions: 0x005d46a1 to 0x005d479b, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tObject_005d27f1.h"

// HYPOTHESIS: an element of the object's list; only the slot 0x005d46d3 calls is known.
class fn_005d46d3_element
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
};

// HYPOTHESIS: the object at +0x30; only its virtual destructor is known.
class fn_005d46d3_object
{
public:
	virtual ~fn_005d46d3_object();
};

// Stops the elements, the switch and the thread pool.
// HYPOTHESIS: the object fn_005d27f1 returns is fn_005d2a41_Object, whose method is called on it.
// FUNCTION: STARFLEETOP 0x005d46d3
void fn_0090e008_class::fn_005d46d3()
{
	m_1c = true;
	nSwitch::tSwitch::fn_00713b20();

	for( std::vector< fn_005d46d3_element* >::iterator i = m_04.begin(); i != m_04.end(); ++i )
	{
		(*i)->vfunction4();
	}

	if( m_30 != NULL )
	{
		if( m_1d )
		{
			nSwitch::tSwitch::fn_00713b20()->fn_00714150( m_34 );
			m_1d = false;
		}
		delete m_30;
	}

	( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2b03();
	nSwitch::tSwitch::fn_00713da0();
	tThreadPool::Instance()->EmptyWorkQue( false );
	tThreadPool::Instance()->Shutdown( 5000 );
}
