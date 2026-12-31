//	WONAPI__ParamCompletion.h: the lobby service's completion with a parameter, shared by
//	fn_006CF000.cpp, fn_006D0000.cpp, fn_006D4000.cpp and fn_006D5000.cpp.
// Evidence:  class (RTTI: WONAPI::ParamCompletion<...>; original file unknown)

#ifndef WONAPI__ParamCompletion_h
#define WONAPI__ParamCompletion_h 1

#include <windows.h>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tWONMemberCallback.h"
#ifdef WONAPI_PARAMCOMPLETION_POINTER
#include "unsorted/tElement_006dbc40.h"
#endif

// MATCH-ONLY: the template's instance for these units: the original calls the copy constructor
// (0x006dbaf0) and takes a plain pointer's reference without a test for null.
namespace WONAPI { template<> class SmartPtr< RefCount >
	{
	public:
		SmartPtr( RefCount* value )
		{
			::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 );
			m_value = value;
		}
		SmartPtr( const SmartPtr& other );	// 0x006dbaf0
#ifdef WONAPI_PARAMCOMPLETION_POINTER	// MATCH-ONLY: that unit calls the release's copy at 0x006dbc40
		~SmartPtr() { reinterpret_cast< tElement_006dbc40* >( this )->tElement_006dbc40::~tElement_006dbc40(); }
		RefCount* get() const { return m_value; }
#else
		~SmartPtr()
		{
			if( m_value )
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
		}
#endif

	private:
		RefCount* m_value;
	};
}

// The counted pointer whose copy constructor (0x006dbaf0) is claimed in unsorted/fn_006DB000.cpp.
// MATCH-ONLY: a specialization that only declares it, so that these units emit no copy.
class fn_006dbaf0_Value;
namespace WONAPI { template<> class SmartPtr< fn_006dbaf0_Value >
	{
	public:
		SmartPtr( const SmartPtr& other );	// 0x006dbaf0
		~SmartPtr()
		{
			if( m_value )
#ifdef FN_0046DE63_CALLED	// MATCH-ONLY: for unsorted/fn_006D2000.cpp: the const one is expanded, the other called
				reinterpret_cast< const fn_0046de63_Object* >( m_value )->fn_0046de63();
#else
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
#endif
		}

	private:
		fn_006dbaf0_Value* m_value;
	};
}

#ifdef WONAPI_PARAMCOMPLETION_POINTER
// MATCH-ONLY: for unsorted/fn_006D4000.cpp alone: 0x006d4ee0 builds the parameter from the plain
// pointer, by the constructor 0x006dc760, which is claimed in unsorted/fn_006DC000.cpp under this
// value; a specialization that only declares it, so that the unit emits no copy.
class fn_006dc760_Value;
namespace WONAPI { template<> class SmartPtr< fn_006dc760_Value >
	{
	public:
		SmartPtr( fn_006dc760_Value* value );	// 0x006dc760
		~SmartPtr()
		{
			if( m_value )
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
		}

	private:
		fn_006dc760_Value* m_value;
	};
}

// HYPOTHESIS: the parameter's copy, expanded down to the constructor from the plain pointer.
class fn_006dc760_copy : public WONAPI::SmartPtr< fn_006dc760_Value >
{
public:
	fn_006dc760_copy( const WONAPI::SmartPtr< WONAPI::RefCount >& other ) :
		WONAPI::SmartPtr< fn_006dc760_Value >( reinterpret_cast< fn_006dc760_Value* >( other.get() ) )
	{
	}
};
#endif

// Names from the exe's RTTI. HYPOTHESIS: the members' names; the second slot's name and arguments.
namespace WONAPI { template< class tnResult > class CompletionBase : public WONAPI::RefCount
	{
	public:
#ifdef WONAPI_COMPLETIONBASE_EXPANDED	// MATCH-ONLY: for a unit where the original expands it
		CompletionBase();	// defined below
#else
		CompletionBase();	// 0x006d2ac0
#endif
		virtual ~CompletionBase();
		virtual void vfunction2( tnResult result ) = 0;

	private:
		long m_count;
	};
}

#ifdef WONAPI_COMPLETIONBASE_EXPANDED
// FUNCTION: STARFLEETOP 0x006d2ac0
template< class tnResult > inline WONAPI::CompletionBase< tnResult >::CompletionBase() : m_count( 0 ) {}
#endif

#ifdef WONAPI_PARAMCOMPLETION_EXPANDED	// MATCH-ONLY: the unit of 0x006d2ad0 expands the base's destructor
// MATCH-ONLY: the empty body is what the deleting destructor expands.
// FUNCTION: STARFLEETOP 0x006d2a80
template< class tnResult > inline WONAPI::CompletionBase< tnResult >::~CompletionBase() {}
#endif

namespace WONAPI { template< class tnResult, class tnParam > class ParamCompletion : public WONAPI::CompletionBase< tnResult >
	{
	public:
		typedef void (*iHandler)( tnResult, tnParam );

#ifdef WONAPI_PARAMCOMPLETION_POINTER
		// HYPOTHESIS: the parameter by value; its release is the last thing the constructor does.
		ParamCompletion( iHandler handler, tnParam param ) :
			m_handler( handler ),
			m_param( param )
		{
		}
#elif defined( WONAPI_PARAMCOMPLETION_BY_VALUE )	// MATCH-ONLY: the same for unsorted/fn_006CF000.cpp, which calls the copy's constructor
		ParamCompletion( iHandler handler, tnParam param ) :
			m_handler( handler ),
			m_param( reinterpret_cast< const SmartPtr< fn_006dbaf0_Value >& >( param ) )
		{
		}
#else
		ParamCompletion( iHandler handler, const tnParam& param ) :
			m_handler( handler ),
			m_param( reinterpret_cast< const SmartPtr< fn_006dbaf0_Value >& >( param ) )
		{
		}
#endif
#ifndef WONAPI_PARAMCOMPLETION_EXPANDED	// MATCH-ONLY: the destructor of 0x006d2ad0 is the compiler's own
		virtual ~ParamCompletion();
#endif
		virtual void vfunction2( tnResult result );	// 0x006d2870

	private:
		iHandler m_handler;
#ifdef WONAPI_PARAMCOMPLETION_POINTER
		fn_006dc760_copy m_param;
#else
		SmartPtr< fn_006dbaf0_Value > m_param;	// MATCH-ONLY: tnParam, under the name its copy is claimed with
#endif
	};
}

#endif	// WONAPI__ParamCompletion_h
