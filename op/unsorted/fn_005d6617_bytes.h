//	fn_005d6617_bytes.h: tBuffer's byte vector for the units that expand its destructor.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d6617_bytes_h
#define fn_005d6617_bytes_h 1

#include <vector>
#include "Common/BaseTypes.h"
#include "unsorted/fn_005717f7_vector.h"

// MATCH-ONLY: the original's linker folded the vector destructors into 0x00571a7a, which is claimed
// as fn_005717f7_vector's. tBuffer's byte vector is this type in the units that destroy it under that
// name (0x005d6617, 0x00545ad1); everything else is the library's vector.
class fn_005d6617_bytes : public fn_005717f7_vector
{
public:
	std::vector<byte>& bytes() { return *(std::vector<byte>*)this; }
	const std::vector<byte>& bytes() const { return *(const std::vector<byte>*)this; }
	byte* end() { return bytes().end(); }
	void insert( byte* where, const byte* first, const byte* last ) { bytes().insert( where, first, last ); }
	void push_back( byte data ) { bytes().push_back( data ); }
	int32u size() const { return bytes().size(); }
};

#endif	// fn_005d6617_bytes_h
