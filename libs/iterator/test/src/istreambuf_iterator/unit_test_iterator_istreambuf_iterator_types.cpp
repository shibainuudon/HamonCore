/**
 *	@file	unit_test_iterator_istreambuf_iterator_types.cpp
 *
 *	@brief
 *
 *	using iterator_category = input_iterator_tag;
 *	using value_type        = charT;
 *	using difference_type   = traits::off_type;
 *	using pointer           = unspecified;
 *	using reference         = charT;
 *	using char_type         = charT;
 *	using traits_type       = traits;
 *	using int_type          = traits::int_type;
 *	using streambuf_type    = basic_streambuf<charT,traits>;
 *	using istream_type      = basic_istream<charT,traits>;
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/iterator/input_iterator_tag.hpp>
#include <hamon/istream/basic_istream.hpp>
#include <hamon/streambuf/basic_streambuf.hpp>
#include <hamon/string/char_traits.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace types_test {

template <typename charT, typename traits>
void test()
{
	using Iterator = hamon::istreambuf_iterator<charT, traits>;

	static_assert(hamon::is_same_v<typename Iterator::iterator_category, hamon::input_iterator_tag>, "");
	static_assert(hamon::is_same_v<typename Iterator::value_type,        charT>, "");
	static_assert(hamon::is_same_v<typename Iterator::difference_type,   typename traits::off_type>, "");
//	static_assert(hamon::is_same_v<typename Iterator::pointer,           charT*>, "");
	static_assert(hamon::is_same_v<typename Iterator::reference,         charT>, "");
	static_assert(hamon::is_same_v<typename Iterator::char_type,         charT>, "");
	static_assert(hamon::is_same_v<typename Iterator::traits_type,       traits>, "");
	static_assert(hamon::is_same_v<typename Iterator::int_type,          typename traits::int_type>, "");
	static_assert(hamon::is_same_v<typename Iterator::streambuf_type,    hamon::basic_streambuf<charT, traits>>, "");
	static_assert(hamon::is_same_v<typename Iterator::istream_type,      hamon::basic_istream<charT, traits>>, "");
}

GTEST_TEST(IStreambufIteratorTest, TypesTest)
{
	test<char, hamon::char_traits<char>>();
	test<wchar_t, hamon::char_traits<wchar_t>>();
}

}	// namespace types_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
