/**
 *	@file	unit_test_iterator_ostream_iterator_types.cpp
 *
 *	@brief
 *
 *	using iterator_category = output_iterator_tag;
 *	using value_type        = void;
 *	using difference_type   = ptrdiff_t;
 *	using pointer           = void;
 *	using reference         = void;
 *	using char_type         = charT;
 *	using traits_type       = traits;
 *	using ostream_type      = basic_ostream<charT,traits>;
 */

#include <hamon/iterator/ostream_iterator.hpp>
#include <hamon/iterator/output_iterator_tag.hpp>
#include <hamon/cstddef/ptrdiff_t.hpp>
#include <hamon/ostream/basic_ostream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostream_iterator_test {
namespace types_test {

template <typename T, typename charT, typename traits>
void test()
{
	using Iterator = hamon::ostream_iterator<T, charT, traits>;
	static_assert(hamon::is_same_v<typename Iterator::iterator_category, hamon::output_iterator_tag>, "");
	static_assert(hamon::is_same_v<typename Iterator::value_type,        void>, "");
	static_assert(hamon::is_same_v<typename Iterator::difference_type,   hamon::ptrdiff_t>, "");
	static_assert(hamon::is_same_v<typename Iterator::pointer,           void>, "");
	static_assert(hamon::is_same_v<typename Iterator::reference,         void>, "");
	static_assert(hamon::is_same_v<typename Iterator::char_type,         charT>, "");
	static_assert(hamon::is_same_v<typename Iterator::traits_type,       traits>, "");
	static_assert(hamon::is_same_v<typename Iterator::ostream_type,      hamon::basic_ostream<charT, traits>>, "");
}

GTEST_TEST(OStreamIteratorTest, TypesTest)
{
	test<int, char, hamon::char_traits<char>>();
	test<float, wchar_t, hamon::char_traits<wchar_t>>();
}

}	// namespace types_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
