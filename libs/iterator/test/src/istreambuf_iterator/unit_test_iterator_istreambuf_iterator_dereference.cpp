/**
 *	@file	unit_test_iterator_istreambuf_iterator_dereference.cpp
 *
 *	@brief	operator* のテスト
 *
 *	charT operator*() const;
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
namespace dereference_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::istreambuf_iterator<char>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<char, decltype(hamon::declval<Iterator>().operator*())>, "");
	static_assert(!noexcept(hamon::declval<Iterator>().operator*()), "");

	Stream str("abc");
	Iterator it(str);
	VERIFY(*it == 'a');
	++it;
	VERIFY(*it == 'b');
	++it;
	VERIFY(*it == 'c');

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::istreambuf_iterator<wchar_t>;
	using Stream = hamon::wistringstream;

	static_assert(hamon::is_same_v<wchar_t, decltype(hamon::declval<Iterator>().operator*())>, "");
	static_assert(!noexcept(hamon::declval<Iterator>().operator*()), "");

	Stream str(L"abc");
	Iterator it(str);
	VERIFY(*it == L'a');
	++it;
	VERIFY(*it == L'b');
	++it;
	VERIFY(*it == L'c');

	return true;
}

#undef VERIFY

GTEST_TEST(IStreambufIteratorTest, DereferenceTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace dereference_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
