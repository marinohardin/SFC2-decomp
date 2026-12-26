// Unit:      unsorted/fn_0057E000.cpp
// Functions: 0x0057e0d4 to 0x0057e62d, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"
#include "unsorted/nSwitch__tAddress__tStatusChangeInfo.h"
#include "unsorted/tMissionMatcherRelayS.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// MATCH-ONLY: the relay's slot 12 (0x0071b660) with a 16-bit argument: the original pushes field_40
// without extending it, and the slot is declared with an int32u.
class fn_0057e0d4_relay : public nSwitch::tDataHandler
{
public:
	virtual void	fn_slot11( void );
	virtual void	fn_slot12( int16 arg );
};

// HYPOTHESIS: the callback for the address's status changes: when the value at +4 is 1, it
// logs and tells the relay.
// FUNCTION: STARFLEETOP 0x0057e0d4
void nAsyncMissionProcedures::tMatchCharacter::fn_0057e0d4( nSwitch::tAddress::tStatusChangeInfo info )
{
	if( info.field_0 && info.field_0.Get()->fn_00717a90() )
	{
		switch( info.field_4 )
		{
		case 1:
			fn_00404e8a( nLog::info, field_1ac ) << "Has disconnected -> Ending..." << nLog::report;
			( (fn_0057e0d4_relay*)field_48 )->fn_slot12( field_40 );
			break;
		}
	}
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0057e152_owner
{
public:
	int * fn_0057e152();

	char	pad00[0x1c8];
	int	m_1c8;
};

// FUNCTION: STARFLEETOP 0x0057e152
int * fn_0057e152_owner::fn_0057e152()
{
	return &m_1c8;
}

// The class is in unsorted/fn_0057e159_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_0057e159_owner.h"








// FUNCTION: STARFLEETOP 0x0057e159
int fn_0057e159_owner::fn_0057e159()
{
	return m_308;
}

// The class is in unsorted/fn_0057e160_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_0057e160_owner.h"








// FUNCTION: STARFLEETOP 0x0057e160
int * fn_0057e160_owner::fn_0057e160()
{
	return &m_238;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0057e167_owner
{
public:
	int * fn_0057e167();

	char	pad00[0x1ac];
	int	m_1ac;
};

// FUNCTION: STARFLEETOP 0x0057e167
int * fn_0057e167_owner::fn_0057e167()
{
	return &m_1ac;
}

#include <map>
#include <stdlib.h>
#include "unsorted/fn_0043bb8a_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_00585769_owner.h"
#include "unsorted/fn_0058581d_owner.h"
#include "unsorted/fn_00585835_owner.h"
#include "unsorted/fn_00585d4e_owner.h"
#include "unsorted/fn_00585d66_owner.h"
#include "unsorted/fn_00585d7e_owner.h"
#include "unsorted/fn_00585d96_owner.h"
#include "unsorted/fn_00585dae_owner.h"
#include "unsorted/fn_00585dc6_owner.h"
#include "unsorted/fn_00585dde_owner.h"
#include "unsorted/fn_00585df6_owner.h"
#include "unsorted/fn_00598e8d_owner.h"

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// HYPOTHESIS: a roll from 0 to 99 against the chance the settings give the kind; for kind 1 the
// roll gains a bonus that depends on who holds the hex and on the character's rank.
// The casts name the callees by the placeholder classes they are claimed on: the settings are one
// object, and 0x0043bb8a reads the character's dword at +0x140.
// FUNCTION: STARFLEETOP 0x0057e16e
bool nAsyncMissionProcedures::tMatchCharacter::fn_0057e16e( int kind )
{
	bool result = false;
	int roll = rand() % 100;
	int* settings = ( (fn_00598e8d_owner*)field_44 )->fn_00598e8d();
	int holder = *(const int*)&field_238.fn_0053a2fc().find( 0 )->second;

	switch( kind )
	{
	case 1:
		if( holder == 23 )
			roll += ( (fn_00585835_owner*)settings )->fn_00585835();
		else if( holder != ( (fn_005430ad_owner*)&field_4c )->fn_005434a3() )
			roll += ( (fn_0058581d_owner*)settings )->fn_0058581d();
		else
		{
			int bonus = ( 7 - ( (fn_0043bb8a_owner*)&field_4c )->fn_0043bb8a() ) * 10;
			if( bonus < 0 )
				bonus = 0;
			roll += bonus;
		}
		if( field_30c > 0 )
			roll += ( (fn_00585769_owner*)settings )->fn_00585769();
		if( roll > 100 - ( (fn_00585d4e_owner*)settings )->fn_00585d4e() )
			result = true;
		break;

	case 0:
		if( roll > 100 - ( (fn_00585d66_owner*)settings )->fn_00585d66() )
			result = true;
		break;

	case 2:
		if( roll > 100 - ( (fn_00585d7e_owner*)settings )->fn_00585d7e() )
			result = true;
		break;

	case 3:
		if( roll > 100 - ( (fn_00585d96_owner*)settings )->fn_00585d96() )
			result = true;
		break;

	case 4:
		if( roll > 100 - ( (fn_00585dae_owner*)settings )->fn_00585dae() )
			result = true;
		break;

	case 5:
		if( roll > 100 - ( (fn_00585dde_owner*)settings )->fn_00585dde() )
			result = true;
		break;

	case 7:
		if( roll > 100 - ( (fn_00585dc6_owner*)settings )->fn_00585dc6() )
			result = true;
		break;

	case 6:
		if( roll > 100 - ( (fn_00585df6_owner*)settings )->fn_00585df6() )
			result = true;
		break;
	}

	return result;
}

#include "unsorted/fn_00586017_owner.h"

// HYPOTHESIS: true when the tension between the holder of the hex and the character's own empire
// is above the limit the settings give.
// The casts name the callees by the placeholder classes they are claimed on, as above.
// FUNCTION: STARFLEETOP 0x0057e2a1
bool nAsyncMissionProcedures::tMatchCharacter::fn_0057e2a1()
{
	tPoliticalTensionVector::tPoliticalTension tension;
	bool result = false;

	if( field_1c8.fn_0053b478( *(const int*)&field_238.fn_0053a2fc().find( 0 )->second, ( (fn_005430ad_owner*)&field_4c )->fn_005434a3(), tension ) )
	{
		if( ( (fn_00586017_owner*)( (fn_00598e8d_owner*)field_44 )->fn_00598e8d() )->fn_0058609e() < tension.field_0x14 )
			result = true;
	}

	return result;
}

#include <vector>
#include "unsorted/tServCharacter.h"

// The library's vector::insert( iterator, size_type, const T& ) for characters (0x0054091e).
template<> void std::vector< tServCharacter >::insert( iterator _P, size_type _M, const tServCharacter& _X );

// The game's out-of-line copy of the library's single-element vector::insert (<vector>) for
// characters.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as other
// units instantiate the same member, and the function below emits it out of line.
// FUNCTION: STARFLEETOP 0x0057e4e5
template<> inline std::vector< tServCharacter >::iterator std::vector< tServCharacter >::insert( iterator _P, const tServCharacter& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return ( begin() + _O );
}

// MATCH-ONLY: never called; it makes VC6 emit 0x0057e4e5 out of line.
void fn_0057e4e5_user( std::vector< tServCharacter >* characters, const tServCharacter& character )
{
	std::vector< tServCharacter >::iterator (std::vector< tServCharacter >::*add)( std::vector< tServCharacter >::iterator, const tServCharacter& ) = &std::vector< tServCharacter >::insert;
	(characters->*add)( characters->begin(), character );
}

// HYPOTHESIS: the out-of-line element copy construction 0x005501ee (the library's _Construct); the
// element type its other caller uses is declared in unsorted/fn_00550000.cpp.
struct fn_00550092_elem;
void fn_005501ee( fn_00550092_elem* dst, const fn_00550092_elem& src );

#include "unsorted/fn_005505f1_Record.h"

// HYPOTHESIS: the element of the vector assigned below: 0x20 bytes with a virtual destructor first
// in its vtable, as the assignment strides and destroys; its real type is not known. It is likely
// fn_00550092_elem, whose copy construction it shares.
struct fn_0057e338_elem
{
	virtual ~fn_0057e338_elem();
	// MATCH-ONLY: the original assigns the element through 0x005505f1, which the casts name.
	fn_0057e338_elem& operator=( const fn_0057e338_elem& other )
	{
		((fn_005505f1_Record*)this)->fn_005505f1( (const fn_005505f1_Record*)&other );
		return *this;
	}

	char	pad04[0x1c];
};

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x005501ee as this element's _Construct.
template<> inline void _Construct( fn_0057e338_elem* _P, const fn_0057e338_elem& _V )
{
	fn_005501ee( (fn_00550092_elem*)_P, *(const fn_00550092_elem*)&_V );
}
};

// MATCH-ONLY: the library's vector assignment for this element type, written out as the
// instance's explicit specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x0057e338
template<>
std::vector< fn_0057e338_elem >& std::vector< fn_0057e338_elem >::operator=( const std::vector< fn_0057e338_elem >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		_Ucopy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

// MATCH-ONLY: never called; it makes the compiler emit the assignment above out of line.
void fn_0057e338_use( std::vector< fn_0057e338_elem >& a, const std::vector< fn_0057e338_elem >& b )
{
	a = b;
}

// HYPOTHESIS: the analysis names 0x0057e517 and 0x0057e577 slots of
// tMemberCallback<nAsyncMissionProcedures::tMatchCharacter,nSwitch::tAddress::tStatusChangeInfo>;
// fn_0057e517_owner stands in for tMatchCharacter and fn_0057a96e_info for tStatusChangeInfo.
#include "unsorted/fn_0057a96e_info.h"
#include "Common/MemberCallback.h"

class fn_0057e517_owner {
};

// FUNCTION: STARFLEETOP 0x0057e517
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::operator()( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

// HYPOTHESIS: the bodies are identical, so which of 0x0057e517 and 0x0057e577 is operator() and which Callback is a guess from their order.
// FUNCTION: STARFLEETOP 0x0057e577
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::Callback( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

template class tMemberCallback<fn_0057e517_owner, fn_0057a96e_info>;
