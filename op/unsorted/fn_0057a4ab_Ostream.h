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
    class sentry
    {
    public:
        explicit sentry(fn_0057a4ab_Ostream& _O) : _State(_O.fn_0041a652()), _Ostr(_O) {}
        ~sentry() { _Ostr.osfx(); }
        operator bool() const { return _State; }
    private:
        bool _State;
        fn_0057a4ab_Ostream& _Ostr;
    };
    bool fn_0041a652();
    void osfx();
    fn_0057a4ab_Ostream& fn_0057a4ab(unsigned long _X);
};

#endif
