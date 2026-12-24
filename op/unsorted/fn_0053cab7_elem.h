//	fn_0053cab7_elem.h
#ifndef fn_0053cab7_elem_h
#define fn_0053cab7_elem_h 1

#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: the element of the vector 0x0053cab7 writes: 0x58 bytes with a tStreamable at
// offset 0. Its class is not recovered.
class fn_0053cab7_elem : public nDataStore::tStreamable
{
public:
	char	pad[0x58 - sizeof( nDataStore::tStreamable )];
};

typedef char fn_0053cab7_elem_size_is_0x58[ sizeof( fn_0053cab7_elem ) == 0x58 ? 1 : -1 ];

#endif
