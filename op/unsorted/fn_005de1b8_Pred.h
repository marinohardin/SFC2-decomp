//	fn_005de1b8_Pred.h: moved from unsorted/fn_005DE000.cpp so unsorted/fn_005DD3E8.cpp can sort with it.

#ifndef fn_005de1b8_Pred_h
#define fn_005de1b8_Pred_h 1

class tNewsStory;

// HYPOTHESIS: a second ordering predicate on news stories: by the byte fn_0054744c returns
// (higher first), then by text. Like 0x005de0cf it ignores this; std::sort (0x005de987)
// calls it as a function object.
struct fn_005de1b8_Pred
{
	bool operator()( tNewsStory* a, tNewsStory* b ) const;
};

#endif	// fn_005de1b8_Pred_h
