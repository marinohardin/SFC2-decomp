#if !defined( fn_0057abc5_range_h )
#define fn_0057abc5_range_h

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: 0x0057abc5 constructs a two-pointer range from two references, the shape of
// std::pair's constructor held out of line; the range type is not identified.
struct fn_0057abc5_range {
    fn_0057abc5_range(const nDatabase::tID* const &first, const nDatabase::tID* const &second);

    const nDatabase::tID* first;
    const nDatabase::tID* second;
};

#endif
