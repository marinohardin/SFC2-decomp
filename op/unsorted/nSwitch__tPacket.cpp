// Unit:      unsorted/nSwitch__tPacket.cpp
// Functions: 0x007270c0 to 0x00727170, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <vector>
#include "Common/BaseTypes.h"

// MATCH-ONLY: serves 0x00727170. The original's linker folded the vectors' _Destroy into
// 0x006dfe40, which the symbol table knows by another element type; this names it by that type.
class fn_00727170_words : public std::vector< int16u >
{
	friend class std::vector< byte >;
};

// MATCH-ONLY: the library's assignment of the byte vector, written out so that its last _Destroy
// is called by the name above. It is inline and the packet's constructor expands it.
template<> inline std::vector< byte >& std::vector< byte >::operator=( const std::vector< byte >& _X )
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
		((fn_00727170_words*)this)->_Destroy( (int16u*)_First, (int16u*)_Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = _Ucopy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}

#include "Common/DataStore/DataStoreBuffer.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"

// The SDK's inline constructor and destructor, expanded into the packet's below as in the original.
inline nDataStore::tBuffer::tBuffer( iBufferSize initSize )
{
	fBuffer.reserve( initSize );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

// HYPOTHESIS: the base and the two members with destructors are the ones 0x007270e0 destroys, at
// +0, +8 and +0x54; what lies between them is not known. The class declares no destructor: the
// original's stores no vftable of its own.
namespace nSwitch { class tPacket : public tRefCount
{
public:
	// HYPOTHESIS: the parameter names; the third may be null.
	tPacket( const tAddress& address, int32 param_2, const nDataStore::tBuffer* buffer );
	tPacket* scalar_deleting_destructor( unsigned char flags );

protected:
	tAddress field_8;
	int32 field_50;
	nDataStore::tBuffer field_54;
	bool field_6c;	// true when the constructor was given a buffer to copy
}; }

// FUNCTION: STARFLEETOP 0x007270c0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nSwitch::tPacket* nSwitch::tPacket::scalar_deleting_destructor( unsigned char flags )
{
	this->tPacket::~tPacket();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// The compiler generates this destructor; the symbol table names it for the buffer it expands.
// FUNCTION: STARFLEETOP 0x007270e0 ??1tPacket@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00727170
nSwitch::tPacket::tPacket( const tAddress& address, int32 param_2, const nDataStore::tBuffer* buffer )
	: field_8( address ), field_50( param_2 ), field_6c( false )
{
	if( buffer != NULL )
	{
		field_6c = true;
		field_54 = *buffer;
	}
}
