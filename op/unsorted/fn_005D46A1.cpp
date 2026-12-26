// Unit:      unsorted/fn_005D46A1.cpp
// Functions: 0x005d46a1 to 0x005d479b, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "Common/Thread/ResourceGuard.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/tObject_005d27f1.h"

// HYPOTHESIS: an element of the object's list; only the slots 0x005d46d3 and 0x005d46a1 call are
// known, and 0x005d46a1 compares the last one's result as a name.
class fn_005d46d3_element
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual const std::string& vfunction5();
};

// HYPOTHESIS: the object at +0x30; only its virtual destructor is known.
class fn_005d46d3_object
{
public:
	virtual ~fn_005d46d3_object();
};

// FUNCTION: STARFLEETOP 0x005d46a1
fn_005d46d3_element* fn_0090e008_class::fn_005d46a1( const std::string& name )
{
	for( std::vector< fn_005d46d3_element* >::iterator i = m_04.begin(); i != m_04.end(); ++i )
	{
		const std::string& elementName = (*i)->vfunction5();
		if( elementName.compare( name ) == 0 )
		{
			return *i;
		}
	}
	return NULL;
}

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

// HYPOTHESIS: whether the switch and the thread pool have both finished; the name is not known.
// FUNCTION: STARFLEETOP 0x005d4753
int fn_005d4753()
{
	if( nSwitch::tSwitch::fn_00713b20()->fn_00713de0() && tThreadPool::Instance()->ShutdownComplete() )
	{
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x005d4778
void fn_0090e008_class::fn_005d4778( void* )
{
	nLog::error << "Lost connection to central switch!" << nLog::report;
	m_1c = true;
}

// HYPOTHESIS: the class is not known; a resource guard at +4 protects the value at +0x1c.
class fn_005d479b_owner
{
public:
	int fn_005d479b();

	char	pad00[0x4];
	tResourceGuard	m_04;
	int		m_1c;
};

// FUNCTION: STARFLEETOP 0x005d479b
int fn_005d479b_owner::fn_005d479b()
{
	tResourceGuard::tGuard guard( m_04 );
	return m_1c;
}
