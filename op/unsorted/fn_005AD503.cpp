#include "Switch/AsyncProcedure.h"
#include "unsorted/tNotifierAgent.h"

// HYPOTHESIS: the object the map initialize procedure calls 0x005b76c9 on at the end of its slot
// 4 override; not recovered.
class fn_005b76c9_class
{
public:
	void fn_005b76c9();
};

// HYPOTHESIS: the relay the map initialize procedure is built with; only the virtual its slot 4
// override calls, slot 8, is known. Its class name is not recovered.
class fn_005adca2_class
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual int32 vfunction8( int32 param_1 );
};

namespace nAsyncMapProcedures
{

	// Name from the exe's RTTI (.?AVtInitialize@nAsyncMapProcedures@@). Only the members the
	// rebuilt functions touch are declared; the destructor (0x005acd32) is not rebuilt yet.
	class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		virtual void vfunction5();
	protected:
		fn_005b76c9_class* field_44;
		fn_005adca2_class* fpMyRelay;
	};

};

using namespace nAsyncMapProcedures;

// FUNCTION: STARFLEETOP 0x005adca2
void tInitialize::vfunction5()
{
	tNotifierAgent agent;
	agent.fn_005cc09f( fpMyRelay->vfunction8( 8 ) );
	field_44->fn_005b76c9();
}
