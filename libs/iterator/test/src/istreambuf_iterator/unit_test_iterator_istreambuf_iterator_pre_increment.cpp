/**
 *	@file	unit_test_iterator_istreambuf_iterator_pre_increment.cpp
 *
 *	@brief	operator++ のテスト
 *
 *	istreambuf_iterator& operator++();
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/sstream/wistringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace pre_increment_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(++hamon::declval<Iterator>())>, "");
	static_assert(!noexcept(++hamon::declval<Iterator>()), "");

	Stream str("abc");
	Iterator it(str);
	VERIFY(*it == 'a');
	VERIFY(*++it == 'b');
	VERIFY(*++it == 'c');
	VERIFY(++it == Iterator());

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(++hamon::declval<Iterator>())>, "");
	static_assert(!noexcept(++hamon::declval<Iterator>()), "");

	Stream str(L"abc");
	Iterator it(str);
	VERIFY(*it == L'a');
	VERIFY(*++it == L'b');
	VERIFY(*++it == L'c');
	VERIFY(++it == Iterator());

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, PreIncrementTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace pre_increment_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
