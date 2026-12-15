/**
 *	@file	unit_test_iterator_ostreambuf_iterator_assign_char_t.cpp
 *
 *	@brief	operator= のテスト
 *
 *	ostreambuf_iterator& operator=(charT c);
 */

#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/sstream/ostringstream.hpp>
#include <hamon/sstream/wostringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostreambuf_iterator_test {
namespace assign_char_t_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::ostreambuf_iterator<char>;
	using Stream = hamon::ostringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(hamon::declval<Iterator>().operator=(hamon::declval<char>()))>, "");
	static_assert(!noexcept(hamon::declval<Iterator>().operator=(hamon::declval<char>())), "");

    Stream ss;
    Iterator it(ss);
    it = 'a';
    VERIFY(ss.str() == "a");
    it = 'b';
    VERIFY(ss.str() == "ab");

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::ostreambuf_iterator<wchar_t>;
	using Stream = hamon::wostringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(hamon::declval<Iterator>().operator=(hamon::declval<wchar_t>()))>, "");
	static_assert(!noexcept(hamon::declval<Iterator>().operator=(hamon::declval<wchar_t>())), "");

    Stream ss;
    Iterator it(ss);
    it = L'a';
    VERIFY(ss.str() == L"a");
    it = L'b';
    VERIFY(ss.str() == L"ab");

	return true;
}

#undef VERIFY

GTEST_TEST(OStreambufIteratorTest, AssignCharTTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace assign_char_t_test
}	// namespace ostreambuf_iterator_test
}	// namespace hamon_iterator_test
