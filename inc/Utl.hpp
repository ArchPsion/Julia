#ifndef __UTL_HPP__
#define __UTL_HPP__

#include <complex>

namespace utl
{
	using FloatingType = long double;
	using ComplexType = std::complex<FloatingType>;
	
	constexpr auto PI_VALUE = static_cast<FloatingType>(3.141592653589793238462643383279502884L);
}

constexpr utl::FloatingType operator""_f(long double value)
{
	return static_cast<utl::FloatingType>(value);
}

constexpr utl::FloatingType operator""_f(unsigned long long value)
{
	return static_cast<utl::FloatingType>(value);
}

constexpr utl::ComplexType operator""_i(long double value)
{
	return utl::ComplexType( static_cast<utl::FloatingType>(0.L), static_cast<utl::FloatingType>(value) );
}

constexpr utl::ComplexType operator""_i(unsigned long long value)
{
	return utl::ComplexType( static_cast<utl::FloatingType>(0ull), static_cast<utl::FloatingType>(value) );
}

constexpr utl::ComplexType operator""_r(long double value)
{
	return utl::ComplexType( static_cast<utl::FloatingType>(value), static_cast<utl::FloatingType>(0.L) );
}

constexpr utl::ComplexType operator""_r(unsigned long long value)
{
	return utl::ComplexType( static_cast<utl::FloatingType>(value), static_cast<utl::FloatingType>(0ull) );
}

#endif
