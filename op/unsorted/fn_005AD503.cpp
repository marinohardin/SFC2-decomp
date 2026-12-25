#include "Switch/AsyncProcedure.h"
#include "unsorted/tNotifierAgent.h"

#include "unsorted/fn_005b76c9_class.h"
// The class is in the header above; empty lines keep the line numbers.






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

#include "unsorted/nAsyncMapProcedures__tInitialize.h"
// The class is in unsorted/nAsyncMapProcedures__tInitialize.h; empty lines keep the line numbers.











using namespace nAsyncMapProcedures;

#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest.h"

// FUNCTION: STARFLEETOP 0x005ad503
void nAsyncMapProcedures::tInitialize::fn_005ad503( int32 param_1, int32 param_2 )
{
	field_44->fn_005b75d2( param_1, param_2 );
	fn_00719200( 6 );
	nStoredProcedureArguments::tAllMetaMapHexesRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ) );
	field_1c->fn_00714020( (nSwitch::tAddress*)field_4c.Get(), 0x27, &request );
}

// FUNCTION: STARFLEETOP 0x005adca2
void tInitialize::vfunction5()
{
	tNotifierAgent agent;
	agent.fn_005cc09f( fpMyRelay->vfunction8( 8 ) );
	field_44->fn_005b76c9();
}

#include <vector>
#include "unsorted/tMetaMapHex.h"

// The library's insert (0x0054afd5) and range erase (0x0054af72) for the vector of map hexes,
// whose elements are 0xd0 bytes; the resize below calls them.
template<> void std::vector<tMetaMapHex>::insert( tMetaMapHex* _P, unsigned int _M, const tMetaMapHex& _X );
template<> tMetaMapHex* std::vector<tMetaMapHex>::erase( tMetaMapHex* _F, tMetaMapHex* _L );
// MATCH-ONLY: as in unsorted/fn_0054AD3E.cpp, so that VC6's copy of insert here is the claimed one.
void fn_0054b24c( tMetaMapHex* _P, const tMetaMapHex& _V );
namespace std { template<> inline void _Construct( tMetaMapHex* _P, const tMetaMapHex& _V ) { fn_0054b24c( _P, _V ); } }

// The library's vector::resize for the same vector.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005ade53
template<> void std::vector<tMetaMapHex>::resize( size_type _N, const tMetaMapHex& _X )
{
	if (size() < _N)
		insert( end(), _N - size(), _X );
	else if (_N < size())
		erase( begin() + _N, end() );
}

// MATCH-ONLY: never called; makes VC6 emit the resize above out of line.
void fn_005ade53_use( std::vector<tMetaMapHex> * hexes, const tMetaMapHex& value )
{
	hexes->resize( 0, value );
}
