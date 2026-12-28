//	WONAPI__ParamCompletion.h: the lobby service's completion with a parameter, shared by
//	fn_006D0000.cpp and fn_006D5000.cpp.
// Evidence:  class (RTTI: WONAPI::ParamCompletion<...>; original file unknown)

#ifndef WONAPI__ParamCompletion_h
#define WONAPI__ParamCompletion_h 1

#include <windows.h>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tWONMemberCallback.h"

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
		~SmartPtr()
		{
			if( m_value )
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
		}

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
				reinterpret_cast< fn_0046de63_Object* >( m_value )->fn_0046de63();
		}

	private:
		fn_006dbaf0_Value* m_value;
	};
}

// Names from the exe's RTTI. HYPOTHESIS: the members' names; the second slot's name and arguments.
namespace WONAPI { template< class tnResult > class CompletionBase : public WONAPI::RefCount
	{
	public:
#ifdef WONAPI_COMPLETIONBASE_EXPANDED	// MATCH-ONLY: for a unit where the original expands it
		CompletionBase() : m_count( 0 ) {}
#else
		CompletionBase();	// 0x006d2ac0
#endif
		virtual ~CompletionBase();
		virtual void vfunction2( tnResult result ) = 0;

	private:
		long m_count;
	};
}

namespace WONAPI { template< class tnResult, class tnParam > class ParamCompletion : public WONAPI::CompletionBase< tnResult >
	{
	public:
		typedef void (*iHandler)( tnResult, tnParam );

		ParamCompletion( iHandler handler, const tnParam& param ) :
			m_handler( handler ),
			m_param( reinterpret_cast< const SmartPtr< fn_006dbaf0_Value >& >( param ) )
		{
		}
		virtual ~ParamCompletion();
		virtual void vfunction2( tnResult result );	// 0x006d2870

	private:
		iHandler m_handler;
		SmartPtr< fn_006dbaf0_Value > m_param;	// MATCH-ONLY: tnParam, under the name its copy is claimed with
	};
}

#endif	// WONAPI__ParamCompletion_h
