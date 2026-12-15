/**
 *	@file	unit_test_iterator_ostreambuf_iterator_increment.cpp
 *
 *	@brief	operator++ のテスト
 *
 *	ostreambuf_iterator& operator++();
 *	ostreambuf_iterator& operator++(int);
 */

#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/sstream/basic_stringstream.hpp>
#include <hamon/type_traits.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostreambuf_iterator_test {
namespace increment_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
HAMON_CXX14_CONSTEXPR bool test()
{
	using Iterator = hamon::ostreambuf_iterator<charT>;
	using Stream = hamon::basic_stringstream<charT>;

	static_assert(hamon::is_same_v<Iterator&, decltype(++hamon::declval<Iterator>())>, "");
	static_assert(noexcept(++hamon::declval<Iterator>()), "");

	static_assert(hamon::is_same_v<Iterator&, decltype(hamon::declval<Iterator>()++)>, "");
	static_assert(noexcept(hamon::declval<Iterator>()++), "");

	Stream ss;
	Iterator it(ss);
	Iterator& iref = ++it;
	VERIFY(&iref == &it);
	Iterator& iref2 = it++;
	VERIFY(&iref2 == &it);

	return true;
}

#undef VERIFY

GTEST_TEST(OStreambufIteratorTest, IncrementTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE((test<char>()));
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE((test<wchar_t>()));
}

}	// namespace increment_test
}	// namespace ostreambuf_iterator_test
}	// namespace hamon_iterator_test
