/**
 *	@file	unit_test_iterator_ostreambuf_iterator_types.cpp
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
 *	using streambuf_type    = basic_streambuf<charT,traits>;
 *	using ostream_type      = basic_ostream<charT,traits>;
 */

#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/iterator/output_iterator_tag.hpp>
#include <hamon/cstddef/ptrdiff_t.hpp>
#include <hamon/ostream/basic_ostream.hpp>
#include <hamon/streambuf/basic_streambuf.hpp>
#include <hamon/string/char_traits.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostreambuf_iterator_test {
namespace types_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT, typename traits>
void test()
{
	using Iterator = hamon::ostreambuf_iterator<charT, traits>;
    static_assert(hamon::is_same_v<typename Iterator::iterator_category, hamon::output_iterator_tag>, "");
    static_assert(hamon::is_same_v<typename Iterator::value_type,        void>, "");
    static_assert(hamon::is_same_v<typename Iterator::difference_type,   hamon::ptrdiff_t>, "");
    static_assert(hamon::is_same_v<typename Iterator::pointer,           void>, "");
    static_assert(hamon::is_same_v<typename Iterator::reference,         void>, "");
    static_assert(hamon::is_same_v<typename Iterator::char_type,         charT>, "");
    static_assert(hamon::is_same_v<typename Iterator::traits_type,       traits>, "");
    static_assert(hamon::is_same_v<typename Iterator::streambuf_type,    hamon::basic_streambuf<charT,traits>>, "");
    static_assert(hamon::is_same_v<typename Iterator::ostream_type,      hamon::basic_ostream<charT,traits>>, "");
}

#undef VERIFY

GTEST_TEST(OStreambufIteratorTest, TypesTest)
{
	test<char, hamon::char_traits<char>>();
	test<wchar_t, hamon::char_traits<wchar_t>>();
}

}	// namespace types_test
}	// namespace ostreambuf_iterator_test
}	// namespace hamon_iterator_test
