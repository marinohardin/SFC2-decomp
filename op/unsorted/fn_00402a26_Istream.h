#ifndef FN_00402A26_ISTREAM_H
#define FN_00402A26_ISTREAM_H

#include <istream>
#include <locale>

// HYPOTHESIS: the class stands in for basic_istream<char>.
class fn_00402a26_Istream : public virtual std::ios
{
public:
    typedef std::istreambuf_iterator<char, std::char_traits<char> > _Iter;
    typedef std::num_get<char, _Iter> _Nget;
    bool fn_00403eda(bool noskip);
    fn_00402a26_Istream& fn_00402a26(long& x);
};

#endif
