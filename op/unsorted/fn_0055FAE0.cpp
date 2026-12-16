// Unit:      unsorted/fn_0055FAE0.cpp
// Functions of the 0x0055f000 and 0x0055fxxx pages with no unit or class evidence.
#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the string write is the out-of-line copy in tClientCharacter.cpp (0x0042a116)
#include "unsorted/nStoredProcedureArguments__tVerifyClientRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0055f9e2
// FUNCTION: STARFLEETOP 0x0055fb9a
tVerifyClientRequest::~tVerifyClientRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055fc09
void tVerifyClientRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << m18 << m43c << m44c << m544;
}

}

// HYPOTHESIS: one object owns the three accessors (adjacent bodies). Its class is not known: no
// symbol, RTTI or caller names it. The member sizes are only the gaps between the offsets.
class fn_0055fc9d_Object
{
public:
	void* fn_0055fc9d();
	void* fn_0055fca4();
	void* fn_0055fcab();

private:
	char m000[0x43c];
	char m43c[0x10];
	char m44c[0xf8];
	char m544[1];
};

// FUNCTION: STARFLEETOP 0x0055fc9d
void* fn_0055fc9d_Object::fn_0055fc9d()
{
	return m43c;
}

// FUNCTION: STARFLEETOP 0x0055fca4
void* fn_0055fc9d_Object::fn_0055fca4()
{
	return m44c;
}

// FUNCTION: STARFLEETOP 0x0055fcab
void* fn_0055fc9d_Object::fn_0055fcab()
{
	return m544;
}
