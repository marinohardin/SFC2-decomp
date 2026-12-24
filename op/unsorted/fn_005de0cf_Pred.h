//	fn_005de0cf_Pred.h: moved from unsorted/fn_005DE000.cpp so unsorted/fn_005DD3E8.cpp can sort with it.

#ifndef fn_005de0cf_Pred_h
#define fn_005de0cf_Pred_h 1

class tNewsStory;

// HYPOTHESIS: an ordering predicate on news stories: by detail time, then by text. It pops
// its two arguments and ignores this; std::sort (0x005de905) calls it as a function object.
struct fn_005de0cf_Pred
{
	bool operator()( tNewsStory* a, tNewsStory* b ) const;
};

#endif	// fn_005de0cf_Pred_h
