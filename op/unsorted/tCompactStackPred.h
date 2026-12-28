//	tCompactStackPred.h: the predicate of tCallStack::CompactStack.
// Evidence:  the symbol of its static member at 0x00c7fce8
#if !defined( tCompactStackPred_h )
#define tCompactStackPred_h 1

#include <string>
#include <vector>
#include "Common/Thread/Thread.h"

// Tells which lines of a stack CompactStack drops.
struct tCallStack::tCompactStackPred
{
	bool operator()( const std::string& line );

	static std::vector<std::string> fSkipLinePhraseList;	// 0x00c7fce8
};

#endif
