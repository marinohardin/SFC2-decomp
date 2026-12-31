#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include "unsorted/fn_00404230_open.h"

// MATCH-ONLY: VC6 emits both append instances here. Keep their definitions identical to
// unsorted/fn_00406000.cpp and unsorted/fn_0040D63F.cpp so every copy matches the original.
std::string& std::string::append( const std::string& _X, size_type _P, size_type _M )
{
	if( _X.size() < _P )
		_Xran();
	size_type _N = _X.size() - _P;
	if( _N < _M )
		_M = _N;
	if( npos - _Len <= _M )
		_Xlen();
	if( 0 < _M && _Grow( _N = _Len + _M ) )
	{
		std::char_traits<char>::copy( _Ptr + _Len, &_X.c_str()[_P], _M );
		_Eos( _N );
	}
	return *this;
}

std::string& std::string::append( const char* _S, size_type _M )
{
	if( npos - _Len <= _M )
		_Xlen();
	size_type _N;
	if( 0 < _M && _Grow( _N = _Len + _M ) )
	{
		std::char_traits<char>::copy( _Ptr + _Len, _S, _M );
		_Eos( _N );
	}
	return *this;
}

using nDataStore::tOutput;

// The original appends the campaign-info filename from this shared string.
#include "unsorted/g_00c38758_Owner.h"

inline void nDataStore::tOutput::AddFlags( iOutputFlags flags, bool replace )
{
	fOutputFlags = replace ? flags : ( fOutputFlags | flags );
}

inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

// FUNCTION: STARFLEETOP 0x00576c0e
void tSFCFileDatabaseMgr::fn_00576c0e( tCampaignInfo* campaignInfo, const std::string& path )
{
	std::string filename = path + "\\" + g_00c38758_Owner::g_00c38758;
	std::ofstream campaignInfoFile( filename.c_str(), std::ios::out | std::ios::trunc | std::ios::binary );

	if( campaignInfoFile.fail() )
	{
		nException::tValidationFailed failed(
			"!campaignInfoFile.fail()",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\MetaDatabase\\SFCFileDatabaseMgr.cpp", 261 );
		failed.ReportException();
	}

	nDataStore::tOutput output;
	output.AddFlags( nDataStore::tOutput::kOutputVersion | nDataStore::tOutput::kOutputCRC, true );
	output << *campaignInfo;
	campaignInfoFile << *output.GetBuffer();
}

// FUNCTION: STARFLEETOP 0x00576d28
tOutput::tOutput( int32u initSize )
	: fOutputFlags( fDefaultOutputFlags ), fCleanUpBuffer( true )
{
	fBuffer = new tBuffer( initSize );
	// The inlined SDK assertion retains DataStoreOutput.cpp as its source.
	if( !fBuffer )
	{
		nException::tValidationFailed failed( "fBuffer", "..\\..\\Common\\DataStore\\DataStoreOutput.cpp", 33 );
		failed.ReportException();
	}
}

#include "unsorted/fn_00576da6_owner.h" // empty lines keep the line numbers









// FUNCTION: STARFLEETOP 0x00576da6
int * fn_00576da6_owner::fn_00576da6()
{
	return &m_64;
}

// FUNCTION: STARFLEETOP 0x00576daa
tCampaignInfo& tSFCFileDatabaseMgr::fn_00576daa( int32u dbInfoIndex )
{
	if( !( dbInfoIndex < m_0x1cc.size() ) )
	{
		nException::tValidationFailed failed(
			"dbInfoIndex < fCampaignList.size()",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\MetaDatabase\\SFCFileDatabaseMgr.cpp", 281 );
		failed.ReportException();
	}
	return m_0x1cc[ dbInfoIndex ];
}
