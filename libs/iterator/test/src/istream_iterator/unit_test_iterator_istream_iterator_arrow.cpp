/**
 *	@file	unit_test_iterator_istream_iterator_arrow.cpp
 *
 *	@brief	operator-> のテスト
 *
 *	const T* operator->() const;
 */

#include <hamon/iterator/istream_iterator.hpp>
#include <hamon/istream/istream.hpp>
#include <hamon/sstream/istringstream.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istream_iterator_test {
namespace arrow_test {

struct S
{
	double d;
	int i;
};

// addressofを使っていることを確認
void operator&(S const&) {}

hamon::istream& operator>>(hamon::istream& is, S& s)
{
    return is >> s.d >> s.i;
}

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test()
{
	using Iterator = hamon::istream_iterator<S>;
	using Stream = hamon::istringstream;

	static_assert(hamon::is_same_v<S const*, decltype(hamon::declval<Iterator>().operator->())>, "");
	static_assert(noexcept(hamon::declval<Iterator>().operator->()), "");

	Stream ss("1.5 23 ");
	Iterator it(ss);
	VERIFY(it->d == 1.5);
	VERIFY(it->i == 23);

	return true;
}

#undef VERIFY

GTEST_TEST(IStreamIteratorTest, ArrowTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test());
}

}	// namespace arrow_test
}	// namespace istream_iterator_test
}	// namespace hamon_iterator_test
