/**
 *	@file	unit_test_iterator_istream_iterator_types.cpp
 *
 *	@brief
 *
 *	using iterator_category = input_iterator_tag;
 *	using value_type        = T;
 *	using difference_type   = Distance;
 *	using pointer           = const T*;
 *	using reference         = const T&;
 *	using char_type         = charT;
 *	using traits_type       = traits;
 *	using istream_type      = basic_istream<charT,traits>;
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/iterator/input_iterator_tag.hpp>
#include <hamon/cstddef/ptrdiff_t.hpp>
#include <hamon/istream/basic_istream.hpp>
#include <hamon/string/char_traits.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace types_test {

template <typename T, typename charT, typename traits, typename Distance>
void test()
{
	using Iterator = hamon::istream_iterator<T, charT, traits, Distance>;
	static_assert(hamon::is_same_v<typename Iterator::iterator_category, hamon::input_iterator_tag>, "");
	static_assert(hamon::is_same_v<typename Iterator::value_type,        T>, "");
	static_assert(hamon::is_same_v<typename Iterator::difference_type,   Distance>, "");
	static_assert(hamon::is_same_v<typename Iterator::pointer,           const T*>, "");
	static_assert(hamon::is_same_v<typename Iterator::reference,         const T&>, "");
	static_assert(hamon::is_same_v<typename Iterator::char_type,         charT>, "");
	static_assert(hamon::is_same_v<typename Iterator::traits_type,       traits>, "");
	static_assert(hamon::is_same_v<typename Iterator::istream_type,      hamon::basic_istream<charT, traits>>, "");
}

GTEST_TEST(IStreamIteratorTest,TypesTest)
{
	test<int, char, hamon::char_traits<char>, hamon::ptrdiff_t>();
	test<double, wchar_t, hamon::char_traits<wchar_t>, int>();
}

}	// namespace types_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
