#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tSFCFileDatabaseMgr.h"
#include <fstream>

using nDataStore::tOutput;

// The original appends the campaign-info filename from this shared string.
extern std::string g_00c38758;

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
	std::string filename = path + "\\" + g_00c38758;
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
