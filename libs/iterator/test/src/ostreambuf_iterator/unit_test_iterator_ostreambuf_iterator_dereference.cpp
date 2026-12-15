/**
 *	@file	unit_test_iterator_ostreambuf_iterator_dereference.cpp
 *
 *	@brief	operator* のテスト
 *
 *	ostreambuf_iterator& operator*();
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
namespace dereference_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::ostreambuf_iterator<char>;
	using Stream = hamon::ostringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(hamon::declval<Iterator>().operator*())>, "");
	static_assert(noexcept(hamon::declval<Iterator>().operator*()), "");

	Stream ss;
	Iterator it(ss);
	Iterator& iref = *it;
	VERIFY(&iref == &it);

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::ostreambuf_iterator<wchar_t>;
	using Stream = hamon::wostringstream;

	static_assert(hamon::is_same_v<Iterator&, decltype(hamon::declval<Iterator>().operator*())>, "");
	static_assert(noexcept(hamon::declval<Iterator>().operator*()), "");

	Stream ss;
	Iterator it(ss);
	Iterator& iref = *it;
	VERIFY(&iref == &it);

	return true;
}

#undef VERIFY

GTEST_TEST(OStreambufIteratorTest, DereferenceTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace dereference_test
}	// namespace ostreambuf_iterator_test
}	// namespace hamon_iterator_test
