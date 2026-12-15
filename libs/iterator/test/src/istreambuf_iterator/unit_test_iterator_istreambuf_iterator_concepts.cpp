/**
 *	@file	unit_test_iterator_istreambuf_iterator_concepts.cpp
 *
 *	@brief
 */

#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/iterator/concepts.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace istreambuf_iterator_test {
namespace concepts_test {

template <typename charT>
void test()
{
	using Iterator = hamon::istreambuf_iterator<charT>;

	static_assert( hamon::input_iterator<Iterator>, "");
	static_assert(!hamon::forward_iterator<Iterator>, "");
	static_assert(!hamon::indirectly_writable<Iterator, charT>, "");
	static_assert(!hamon::incrementable<Iterator>, "");
	static_assert( hamon::sentinel_for<Iterator, Iterator>, "");
	static_assert(!hamon::sized_sentinel_for<Iterator, Iterator>, "");
	static_assert( hamon::indirectly_movable<Iterator, charT*>, "");
	static_assert( hamon::indirectly_movable_storable<Iterator, charT*>, "");
	static_assert( hamon::indirectly_copyable<Iterator, charT*>, "");
	static_assert( hamon::indirectly_copyable_storable<Iterator, charT*>, "");
	static_assert(!hamon::indirectly_swappable<Iterator, Iterator>, "");
}

GTEST_TEST(IStreambufIteratorTest, ConceptsTest)
{
	test<char>();
	test<wchar_t>();
}

}	// namespace concepts_test
}	// namespace istreambuf_iterator_test
}	// namespace hamon_iterator_test
