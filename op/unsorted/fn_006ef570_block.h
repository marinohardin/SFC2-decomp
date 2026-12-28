//	fn_006ef570_block.h: the byte block 0x006ef570 returns, and the counted pointer to it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006ef570_block_h
#define fn_006ef570_block_h 1

#include "unsorted/fn_0046de63_Object.h"

// HYPOTHESIS: a counted object with its bytes and their number; it may be the class of
// fn_006d43f0_block and fn_0046de63_object.
class fn_006ef570_block : public fn_0046de63_Object
{
public:
	const char* data() const { return field_08; }

	const char* field_08;
	long field_0c;	// the number of bytes
};

namespace WONAPI { template< class T > class SmartPtr; }

// MATCH-ONLY: the counted pointer of WONAPI__SocketOp.h without the cast in its destructor. VC6
// weighs the cast when it chooses which releases to expand, and 0x006d9b20 then expands all of them.
namespace WONAPI { template<> class SmartPtr< fn_006ef570_block >
	{
	public:
#ifdef FN_006EF570_BLOCK_FN_006E3570	// MATCH-ONLY: for 0x006ef570, which returns none or a buffer's block
		SmartPtr( fn_006ef570_block* value ) :
			m_value( value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0 )
		{
		}
		SmartPtr( class tObject_006e3240& buffer );
#endif
		fn_006ef570_block* get() const { return m_value; }
		~SmartPtr()
		{
			if( m_value )
				m_value->fn_0046de63();
		}

	private:
		fn_006ef570_block* m_value;
	};
}

#endif	// fn_006ef570_block_h
