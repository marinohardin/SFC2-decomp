#include <string>

#include "Common/Settings.h"

namespace std {
// MATCH-ONLY: the definition is the one in unsorted/fn_0057A000.cpp (0x0057aa2e); declared here so
// this unit does not instantiate a second, different copy from the library header's template.
string operator+( const char* _L, const string& _R );
}

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// HYPOTHESIS: 0x00739f20 takes and returns a double (an exponential, from its use here).
double fn_00739f20(double x);

// HYPOTHESIS: 0x0059e496 turns a rank into the last part of a settings key (from the key it is
// appended to); its argument type is not known.
std::string __stdcall fn_0059e496(long rank);

// FUNCTION: STARFLEETOP 0x0059e71f
long __stdcall fn_0059e71f(long rank)
{
    long value;
    std::string key = "Score/RankBonusPrestige/" + fn_0059e496(rank);
    fn_005d481f()->GetValue(key, &value);
    return value;
}

// HYPOTHESIS: parameter names and meaning; the shape is a logistic curve of x / scale.
// FUNCTION: STARFLEETOP 0x0059e7f6
double __stdcall fn_0059e7f6(double x, double scale)
{
    return 1.0 / (fn_00739f20(-(x / scale)) + 1.0);
}
