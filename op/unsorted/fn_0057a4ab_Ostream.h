// unsorted/fn_0057a4ab_Ostream.h

#if !defined( fn_0057a4ab_Ostream_h )
#define fn_0057a4ab_Ostream_h

#include <iostream>

// HYPOTHESIS: stands in for basic_ostream<char>; the evidence is at 0x0057a4ab in
// unsorted/fn_0057A000.cpp.
class fn_0057a4ab_Ostream : public virtual std::ios
{
public:
    typedef std::ostreambuf_iterator<char, std::char_traits<char> > _Iter;
    typedef std::num_put<char, _Iter> _Nput;
    typedef std::basic_ostream<char, std::char_traits<char> >::sentry sentry;
    fn_0057a4ab_Ostream& fn_0057a4ab(unsigned long _X);
};

#endif
