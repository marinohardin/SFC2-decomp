#include <string>
#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtVerifyClient@nAsyncSecurityProcedures@@). Only what the
// destructor needs is declared yet.
namespace nAsyncSecurityProcedures
{
	class tVerifyClient : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tVerifyClient();

	protected:
		// HYPOTHESIS: member types of the two unnamed words are not known; the destructor shows
		// only the lock at +0x48 and the string at +0x60.
		int32u field_44;
		tOptex field_48;
		int32u field_5c;
		std::string field_60;
	};
}

using namespace nAsyncSecurityProcedures;

// The SDK's inline tOptex destructor, as in other units: with its body in view the compiler
// knows it cannot throw and sets no unwind state before the call, as in the original.
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
// MATCH-ONLY: the throw() here; the header's declaration has none.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// FUNCTION: STARFLEETOP 0x005cfa00
// FUNCTION: STARFLEETOP 0x005cfa1c
tVerifyClient::~tVerifyClient()
{
}
