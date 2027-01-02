#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
// tBattles: functions of this class (original file unknown).
#include "Common/Database/DatabaseObject.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/tBattles.h"
// The class tBattles is in unsorted/tBattles.h; empty lines keep the line numbers.
#include "unsorted/fn_0053aa7a_find.h"


























// HYPOTHESIS: the function really starts at 0x00547b57 (mov eax, unwind table; call __EH_prolog), so these bytes cannot match until the two addresses are one function; the rest is one for one.
// FUNCTION: STARFLEETOP 0x00547b57
tBattles::tBattles() : m_68( 0 ), m_138( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00547be1
tBattles::tBattles( const tBattles& other ) : m_68( 0 ), m_138( 0 )
{
	*this = other;
}

// HYPOTHESIS: the function really starts at 0x00547c5f (mov eax, unwind table; call
// __EH_prolog), so these bytes cannot match until the two addresses are one function. After
// that stub the original destroys the same members in the same order: m_208, m_138, m_68,
// m_50, then the tDatabaseObject base.
// FUNCTION: STARFLEETOP 0x00547bc5
// FUNCTION: STARFLEETOP 0x00547c5f
tBattles::~tBattles()
{
}

// FUNCTION: STARFLEETOP 0x00547cce
tBattles& tBattles::operator=( const tBattles& other )
{
	if( this != &other )
	{
		// MATCH-ONLY: VC6 rejects the qualified call nDatabase::tDatabaseObject::operator=( other )
		// (C2352), so the base part is assigned through a cast; it is the same call.
		*static_cast<nDatabase::tDatabaseObject*>( this ) = other;
		m_48 = other.m_48;
		m_4c = other.m_4c;
		m_50 = other.m_50;
		m_60 = other.m_60;
		m_68 = other.m_68;
		m_138 = other.m_138;
		m_208 = other.m_208;
	}
	return *this;
}

// MATCH-ONLY: the original's assignment is compiler-generated, emitted here because
// tBattles::operator= uses it; it is written out member by member, which is the same code.
// FUNCTION: STARFLEETOP 0x00547d3b
tMissionCompleteResults& tMissionCompleteResults::operator=( const tMissionCompleteResults& other )
{
	tStreamable::operator=( other );
	m_0c = other.m_0c;
	m_20 = other.m_20;
	return *this;
}

// FUNCTION: STARFLEETOP 0x00547d6e
void tBattles::StreamOut( nDataStore::tOutput& output ) const
{
	tDatabaseObject::StreamOut( output );

	output << m_48 << m_4c << m_50 << m_60 << m_68 << m_138 << m_208;
}

// FUNCTION: STARFLEETOP 0x00547de9
void tBattles::StreamIn( nDataStore::tInput& input )
{
	tDatabaseObject::StreamIn( input );

	input >> m_48 >> m_4c >> m_50 >> m_60 >> m_68 >> m_138 >> m_208;
}

#include <time.h>
#include "Common/Exceptions/BaseException.h"
// HYPOTHESIS: makes the text of a time for the SQL stream; defined after its caller in this
// unit (0x005480e3).
std::string fn_005480e3( time_t value );
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// FUNCTION: STARFLEETOP 0x00547e67
void tBattles::SQLFillInsertStream( std::stringstream* SQL, bool lastOne )
{
	tDatabaseObject::SQLFillInsertStream( SQL );

	// MATCH-ONLY: the casts; the exe writes the two races of each hex as ints, and reads the
	// host's number through a getter it shares with tBaseException.
	fn_00404e8a( fn_00404e8a( *SQL << "'", fn_005480e3( m_48 ) ) << "', " << "'", fn_005480e3( m_4c ) ) << "', "
		<< m_208.m_0c.fn_0055f269() << ", " << m_208.m_0c.fn_005e8f21() << ", "
		<< (int32u)( (nException::tBaseException&)m_50 ).tBaseException::GetFile() << ", " << (int32)m_60 << ", "
		<< m_68.fn_0053a414( 0 ) << ", " << m_68.fn_0053a414( 1 ) << ", "
		<< *(int*)&m_68.fn_0053a2fc().find( 0 )->second << ", "
		<< *(int*)&m_68.fn_0053a2fc().find( 1 )->second << ", "
		<< m_138.fn_0053a414( 0 ) << ", " << m_138.fn_0053a414( 1 ) << ", "
		<< *(int*)&m_138.fn_0053a2fc().find( 0 )->second << ", "
		<< *(int*)&m_138.fn_0053a2fc().find( 1 )->second << " )";
}

// FUNCTION: STARFLEETOP 0x005480e3
std::string fn_005480e3( time_t value )
{
	// HYPOTHESIS: the value is a time_t; the text is a SQL date and time. The format string's
	// text (at 0x0085c880 in the exe) is not confirmed; only its arguments are.
	char buffer[100];
	struct tm* local = localtime( &value );
	sprintf( buffer, "%4.4d-%02.2d-%02.2d %02.2d:%02.2d:%02.2d", local->tm_year + 1900, local->tm_mon + 1,
		local->tm_mday, local->tm_hour, local->tm_min, local->tm_sec );
	return std::string( buffer );
}

// HYPOTHESIS: slot 6 of tBattles' table, after SQLFillInsertStream, is SQLFillUpdateStream; the
// body is empty (ret 8). The linker folded identical empty bodies of other classes onto this
// address, which is why the analysis names it after tEntityControlShip.
// FUNCTION: STARFLEETOP 0x0054814e
void tBattles::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
}

// HYPOTHESIS: slot 8 of the table is SQLTableName; the string's text ("Battles", at 0x0085c8ac)
// is read from the exe.
// FUNCTION: STARFLEETOP 0x00548151
const char* tBattles::SQLTableName() const
{
	return "Battles";
}

// FUNCTION: STARFLEETOP 0x00548157
const char* tBattles::SQLFieldNames() const
{
	return " ( ID, Locked, LockID, BeginTime, EndTime, X, Y, HostID, NumParticipants, "
		"HexBeforeEmpireDV, HexBeforeCartelDV, HexBeforeEmpireRace, HexBeforeCartelRace, "
		"HexAfterEmpireDV, HexAfterCartelDV, HexAfterEmpireRace, HexAfterCartelRace ) ";
	// HYPOTHESIS: slot 9 of the table is SQLFieldNames, the virtual that follows SQLTableName
	// in tDatabaseObject (as in tMetaMapDesc). The text (at 0x0085c8b4) is read from the exe.
}

// HYPOTHESIS: sets the field at 0x48 (the begin time, by the SQL field order); the name is not
// known.
// FUNCTION: STARFLEETOP 0x0054815d
void tBattles::fn_0054815d( int32u value )
{
	m_48 = value;
}

// HYPOTHESIS: sets the field at 0x4c (the end time, by the SQL field order); the name is not
// known. The linker folded an identical body of another class onto this address, which is why
// the analysis names it after tCameraMgrEx. It follows the setter of 0x48 above in the exe, as
// the field at 0x4c follows the field at 0x48 in the class and in the SQL field list; both are
// written with the same parameter type. Its bytes are those of the setter above with 0x4c in
// place of 0x48.
// FUNCTION: STARFLEETOP 0x00548167
void tBattles::fn_00548167( int32u value )
{
	m_4c = value;
}

// HYPOTHESIS: sets the tID at 0x50 (the host, by the SQL field order: HostID is written from
// it); the name is not known. The tID is taken by value, so its destructor runs on return.
// FUNCTION: STARFLEETOP 0x00548171
void tBattles::fn_00548171( nDatabase::tID value )
{
	m_50 = value;
}

// HYPOTHESIS: sets the field at 0x60 (NumParticipants, by the SQL field order); the name is not
// known. It follows the setter of the tID at 0x50 above in the exe.
// FUNCTION: STARFLEETOP 0x00548192
void tBattles::fn_00548192( int32u value )
{
	m_60 = value;
}

// HYPOTHESIS: sets the tMetaMapHex at 0x68 (the hex before the battle, by the SQL field order);
// the name is not known. It follows the setter of the field at 0x60 above in the exe.
// FUNCTION: STARFLEETOP 0x0054819c
void tBattles::fn_0054819c( const tMetaMapHex& value )
{
	m_68 = value;
}

// HYPOTHESIS: sets the tMissionCompleteResults at 0x208 (the exe adds 0x208 to this before the
// call); the name is not known. It follows the setter of the hex at 0x68 above in the exe.
// FUNCTION: STARFLEETOP 0x005481ab
void tBattles::fn_005481ab( const tMissionCompleteResults& value )
{
	m_208 = value;
}

// MATCH-ONLY: declared only; the element's _Construct is a specialization in
// unsorted/fn_0053D000.cpp (0x0053d1bd).
namespace std
{
template<> void _Construct( tObject_0053d20b* _P, const tObject_0053d20b& _V );
}

// MATCH-ONLY: the library's assignment of the vector at 0x20 of tMissionCompleteResults,
// emitted in this unit because tMissionCompleteResults::operator= above uses it. The original
// is the template in the library header; it is written out here, line for line, so that it
// has source lines in this unit.
// FUNCTION: STARFLEETOP 0x005481bd
template<>
std::vector< tObject_0053d20b >& std::vector< tObject_0053d20b >::operator=( const std::vector< tObject_0053d20b >& _X )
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

// MATCH-ONLY: the SDK's template constructor, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// HYPOTHESIS: the function really starts at 0x00548395 (mov eax, unwind table; call
// __EH_prolog), so these bytes cannot match until the two addresses are one function.

// FUNCTION: STARFLEETOP 0x00548395
template<>
tClassAllocator<tBattles>::tClassAllocator()
{
	tDynamicAllocator::Instance()->mAddToAllocList( typeid( tBattles ), this );
}

// HYPOTHESIS: 0x005483d1 (10 bytes, listed as a vfunction1 of this allocator) is not a virtual
// but the opening (mov eax, unwind table; call __EH_prolog) of the function after the
// constructor above, which ends exactly there (0x0054839f + 50 bytes), as at 0x00538fc1 for
// tMetaMapDesc. It has no source of its own. This empty body only claims the address so it is
// built and scored; it is not the original's code and should not be merged as a match.

// MATCH-ONLY: the SDK's template mAllocate, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.
// HYPOTHESIS: the function really starts at 0x005483d1 (mov eax, unwind table; call
// __EH_prolog), so these bytes cannot match until the two addresses are one function.

// FUNCTION: STARFLEETOP 0x005483d1
template<>
tAllocatedClass* tClassAllocator<tBattles>::mAllocate()
{
	tBattles* pClass = new tBattles();

	pClass->mSetAllocatorID( fAllocID );

	return pClass;
}

// MATCH-ONLY: the SDK's template mAssignAllocID, written out as this instance's explicit
// specialization so that its annotation names the one instance; the body is the template's.

// FUNCTION: STARFLEETOP 0x0054841d
template<>
void tClassAllocator<tBattles>::mAssignAllocID( iAllocatorID allocID )
{
	fAllocID = allocID;
}

// Not claimed: 0x00548467, 0x00548473 and 0x0054847f are the compiler's atexit stubs (push the
// destructor at 0x004bd431, call atexit, pop, ret) for library statics, and 0x0054848b is its
// adjustor{8} thunk (sub ecx, 8; jmp 0x00547bc5) for the deleting destructor in the tStreamable
// vtable. None has a source line of its own, so the lift keeps the original's bytes for them.






























