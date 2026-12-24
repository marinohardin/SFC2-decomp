// CryptoPP::Integer, as far as the rebuilt functions need it.
#pragma once

namespace CryptoPP
{
class Integer
{
public:
	Integer &operator=( const Integer &t );

	char	pad00[0xc];
};
}
