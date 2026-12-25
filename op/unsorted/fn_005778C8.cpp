// Unit:      unsorted/fn_005778C8.cpp
// Functions: 0x005778c8 to 0x00577e43, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>

#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/GetPreparedMissionRequest.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"

using nException::tBaseException;

// Defined in unsorted/fn_00404000.cpp, unsorted/fn_0053F000.cpp and unsorted/fn_0042D000.cpp.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<( unsigned long _X );
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// HYPOTHESIS: the callback for the start message: keeps the response it carries and the ID in
// it, makes the prefix of this procedure's log lines, and asks the database for the prepared
// missions of that ID, unless the response's first value (+0x10) is -2. Both branches return:
// with one exit the locals take other places in the frame.
// MATCH-ONLY: the linker folded two getters this calls with others of the same code; the casts
// reach them under the names the symbol table has: tID::GetObjectID is tBaseException::GetFile
// (0x006fd600), tAsyncProcedure::fn_00719490 is tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x005778c8
void nAsyncMissionProcedures::tChooseMission::fn_005778c8( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_4c;
	field_1d4 = field_4c.field_14;

	std::stringstream stream;
	stream << "CM (" << (int32u)( (tBaseException&)field_1d4 ).tBaseException::GetFile() << "): ";
	field_1e4 = stream.str();

	if( field_4c.field_10 == -2 )
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "is ignoring mission (already in draft or just chose a mission)" << nLog::report;
		vfunction3();
		return;
	}
	else
	{
		fn_00404e8a( nLog::info, field_1e4 ) << "Start: Getting matching PreparedMissions package" << nLog::report;
		fn_00719050();
		nStoredProcedureArguments::tGetPreparedMissionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ), field_1d4, false );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x35, &request );
		return;
	}
}
