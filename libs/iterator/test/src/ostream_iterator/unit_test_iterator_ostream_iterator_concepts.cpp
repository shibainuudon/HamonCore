/**
 *	@file	unit_test_iterator_ostream_iterator_concepts.cpp
 *
 *	@brief
 */

#include <hamon/iterator/ostream_iterator.hpp>
#include <hamon/iterator/concepts.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostream_iterator_test {
namespace concepts_test {

template <typename T>
void test()
{
	using Iterator = hamon::ostream_iterator<T>;
	static_assert(!hamon::indirectly_readable<Iterator>, "");
	static_assert( hamon::indirectly_writable<Iterator, T>, "");
	static_assert( hamon::weakly_incrementable<Iterator>, "");
	static_assert( hamon::input_or_output_iterator<Iterator>, "");
	static_assert(!hamon::sentinel_for<Iterator, Iterator>, "");
	static_assert(!hamon::sized_sentinel_for<Iterator, Iterator>, "");
	static_assert(!hamon::input_iterator<Iterator>, "");
	static_assert( hamon::indirectly_movable<T*, Iterator>, "");
	static_assert( hamon::indirectly_movable_storable<T*, Iterator>, "");
	static_assert( hamon::indirectly_copyable<T*, Iterator>, "");
	static_assert( hamon::indirectly_copyable_storable<T*, Iterator>, "");
	static_assert(!hamon::indirectly_swappable<Iterator, Iterator>, "");
}

GTEST_TEST(OStreamIteratorTest, ConceptsTest)
{
	test<int>();
	test<double>();
}

}	// namespace concepts_test
}	// namespace ostream_iterator_test
}	// namespace hamon_iterator_test
