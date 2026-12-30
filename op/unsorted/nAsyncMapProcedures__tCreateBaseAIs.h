//	nAsyncMapProcedures__tCreateBaseAIs.h
//
//	Name from the exe's RTTI (.?AVtCreateBaseAIs@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b3d20; scalar deleting destructor 0x005aaf64,
//	destructor 0x005aaf80.
//
#if !defined( nAsyncMapProcedures__tCreateBaseAIs_h )
#define nAsyncMapProcedures__tCreateBaseAIs_h

#include "Switch/AsyncProcedure.h"

struct fn_005bc938_elem;

// HYPOTHESIS: stands for the vectors' std::allocator, an empty class.
struct fn_005aae14_allocator {};

// HYPOTHESIS: the two 16-byte members are STL vectors (an allocator byte, then first, last and
// end). Known are the inline constructor, from 0x005aaeae, and the destructors (0x005aae14 and
// 0x005521be); the second one's element is not recovered.
struct fn_005aae14_vector
{
	fn_005aae14_vector( const fn_005aae14_allocator& al = fn_005aae14_allocator() )
		: m_allocator( al ), m_first( 0 ), m_last( 0 ), m_end( 0 ) {}
#if defined( FN_005AAE14_VECTOR_COPY )	// MATCH-ONLY: for the one unit that copies it (0x005b9727)
	fn_005aae14_vector( const fn_005aae14_vector& other );
#endif
	~fn_005aae14_vector();
	// HYPOTHESIS: the vector's assignment (0x005aafca passes it a returned vector); not recovered.
	fn_005aae14_vector& fn_005ab2e7( const fn_005aae14_vector& other );
	// HYPOTHESIS: the vector's push_back (0x005b9610 passes it a new element); not recovered.
	void fn_005bbeaa( const fn_005bc938_elem& value );

	fn_005aae14_allocator m_allocator;
	fn_005bc938_elem* m_first;
	fn_005bc938_elem* m_last;
	fn_005bc938_elem* m_end;
};

struct fn_005521be_vector
{
	fn_005521be_vector( const fn_005aae14_allocator& al = fn_005aae14_allocator() )
		: m_allocator( al ), m_first( 0 ), m_last( 0 ), m_end( 0 ) {}
	~fn_005521be_vector();

	fn_005aae14_allocator m_allocator;
	void* m_first;
	void* m_last;
	void* m_end;
};

namespace nAsyncMapProcedures { class tCreateBaseAIs : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the argument is the relay's field at +0xd4 (unsorted/tMapRelayS_005C11CB.cpp).
	tCreateBaseAIs( void* arg );
	virtual ~tCreateBaseAIs();

	// The handlers of message kinds 0x18 and 0x19, which the constructor registers.
	void fn_005aafca( const nDataStore::tBuffer* buffer );
	void fn_005ab2df( const nDataStore::tBuffer* buffer );

	// HYPOTHESIS: 0x005aafca passes the address of its iterator over field_48; the return type is
	// not known.
	void fn_005ab111( fn_005bc938_elem*& element );

protected:
	// The constructor's argument.
	void* field_44;
	fn_005aae14_vector field_48;
	fn_005521be_vector field_58;
}; }

// 0x68: the relay allocates 0x68 bytes for it (unsorted/tMapRelayS_005C11CB.cpp).
typedef char nAsyncMapProcedures_tCreateBaseAIs_size_is_0x68[ sizeof( nAsyncMapProcedures::tCreateBaseAIs ) == 0x68 ? 1 : -1 ];

#endif
