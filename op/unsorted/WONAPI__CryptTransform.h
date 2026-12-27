//	WONAPI__CryptTransform.h: the message transforms a socket takes.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__CryptTransform_h
#define WONAPI__CryptTransform_h 1

#include "unsorted/WONAPI__SocketOp.h"

// Names of the two classes from the exe's RTTI. HYPOTHESIS: their slots and the member's type.
namespace WONAPI { class MsgTransform
	{
	public:
		virtual ~MsgTransform() {}
	};
}

namespace WONAPI { class CryptTransform : public WONAPI::MsgTransform
	{
	public:
		CryptTransform( fn_0046de63_Object* crypt ) : m_crypt( crypt ) {}

	private:
		SmartPtr< fn_0046de63_Object > m_crypt;
	};
}

#endif
