/**
 *	@file	unit_test_iterator_ostreambuf_iterator_concepts.cpp
 *
 *	@brief
 */

#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/iterator/concepts.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostreambuf_iterator_test {
namespace concepts_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename charT>
void test()
{
	using Iterator = hamon::ostreambuf_iterator<charT>;
	static_assert(!hamon::indirectly_readable<Iterator>, "");
	static_assert( hamon::indirectly_writable<Iterator, charT>, "");
	static_assert( hamon::weakly_incrementable<Iterator>, "");
	static_assert( hamon::input_or_output_iterator<Iterator>, "");
	static_assert(!hamon::sentinel_for<Iterator, Iterator>, "");
	static_assert(!hamon::sized_sentinel_for<Iterator, Iterator>, "");
	static_assert(!hamon::input_iterator<Iterator>, "");
	static_assert( hamon::indirectly_movable<charT*, Iterator>, "");
	static_assert( hamon::indirectly_movable_storable<charT*, Iterator>, "");
	static_assert( hamon::indirectly_copyable<charT*, Iterator>, "");
	static_assert( hamon::indirectly_copyable_storable<charT*, Iterator>, "");
	static_assert(!hamon::indirectly_swappable<Iterator, Iterator>, "");
}

#undef VERIFY

GTEST_TEST(OStreambufIteratorTest, ConceptsTest)
{
	test<char>();
	test<wchar_t>();
}

}	// namespace concepts_test
}	// namespace ostreambuf_iterator_test
}	// namespace hamon_iterator_test
