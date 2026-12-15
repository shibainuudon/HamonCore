/**
 *	@file	unit_test_iterator_concepts_permutable.cpp
 *
 *	@brief	permutable のテスト
 */

#include <hamon/iterator/concepts/permutable.hpp>
#include <hamon/iterator/istreambuf_iterator.hpp>
#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/array.hpp>
#include <hamon/deque.hpp>
#include <hamon/forward_list.hpp>
#include <hamon/list.hpp>
#include <hamon/memory.hpp>
#include <hamon/string.hpp>
#include <hamon/string_view.hpp>
#include <hamon/vector.hpp>
#include <hamon/config.hpp>

#define HAMON_PERMUTABLE_TEST(B, ...)	\
	static_assert(B == hamon::permutable<__VA_ARGS__>, "")

namespace hamon_iterator_test
{

namespace permutable_test
{

HAMON_PERMUTABLE_TEST(true,  int      *);
HAMON_PERMUTABLE_TEST(false, int const*);
HAMON_PERMUTABLE_TEST(false, int      * const);
HAMON_PERMUTABLE_TEST(false, int const* const);
HAMON_PERMUTABLE_TEST(false, void*);
HAMON_PERMUTABLE_TEST(false, void* const);

HAMON_PERMUTABLE_TEST(true,  hamon::array<int, 1>::iterator);
HAMON_PERMUTABLE_TEST(false, hamon::array<int, 1>::const_iterator);
HAMON_PERMUTABLE_TEST(true,  hamon::deque<int>::iterator);
HAMON_PERMUTABLE_TEST(false, hamon::deque<int>::const_iterator);
HAMON_PERMUTABLE_TEST(true,  hamon::forward_list<int>::iterator);
HAMON_PERMUTABLE_TEST(false, hamon::forward_list<int>::const_iterator);
HAMON_PERMUTABLE_TEST(true,  hamon::list<int>::iterator);
HAMON_PERMUTABLE_TEST(false, hamon::list<int>::const_iterator);
HAMON_PERMUTABLE_TEST(true,  hamon::string::iterator);
HAMON_PERMUTABLE_TEST(false, hamon::string::const_iterator);
HAMON_PERMUTABLE_TEST(false, hamon::string_view::iterator);
HAMON_PERMUTABLE_TEST(false, hamon::string_view::const_iterator);
HAMON_PERMUTABLE_TEST(true,  hamon::vector<int>::iterator);
HAMON_PERMUTABLE_TEST(false, hamon::vector<int>::const_iterator);
HAMON_PERMUTABLE_TEST(false, hamon::istreambuf_iterator<char>);
HAMON_PERMUTABLE_TEST(false, hamon::ostreambuf_iterator<char>);
HAMON_PERMUTABLE_TEST(false, hamon::shared_ptr<int>);
HAMON_PERMUTABLE_TEST(false, hamon::unique_ptr<int>);

}	// namespace permutable_test

}	// namespace hamon_iterator_test

#undef HAMON_PERMUTABLE_TEST
