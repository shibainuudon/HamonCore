/**
 *	@file	unit_test_iterator_ostreambuf_iterator_failed.cpp
 *
 *	@brief	failed のテスト
 *
 *	bool failed() const noexcept;
 */

#include <hamon/iterator/ostreambuf_iterator.hpp>
#include <hamon/sstream/ostringstream.hpp>
#include <hamon/sstream/wostringstream.hpp>
#include <hamon/streambuf/basic_streambuf.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/declval.hpp>
#include <gtest/gtest.h>
#include "constexpr_test.hpp"

namespace hamon_iterator_test {
namespace ostreambuf_iterator_test {
namespace failed_test {

#define VERIFY(...)	if (!(__VA_ARGS__)) { return false; }

template <typename Char, typename Traits = std::char_traits<Char> >
struct my_streambuf : public hamon::basic_streambuf<Char, Traits>
{
	typedef typename hamon::basic_streambuf<Char, Traits>::int_type  int_type;
	typedef typename hamon::basic_streambuf<Char, Traits>::char_type char_type;

	my_streambuf() {}
	int_type sputc(char_type) { return Traits::eof(); }
};

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test1()
{
	using Iterator = hamon::ostreambuf_iterator<char>;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>().failed())>, "");
	static_assert(noexcept(hamon::declval<Iterator>().failed()), "");

	my_streambuf<char> buf;
	Iterator it(&buf);
	it = 'a';
	VERIFY(it.failed());

	return true;
}

// TODO
/*HAMON_CXX14_CONSTEXPR*/ bool test2()
{
	using Iterator = hamon::ostreambuf_iterator<wchar_t>;

	static_assert(hamon::is_same_v<bool, decltype(hamon::declval<Iterator>().failed())>, "");
	static_assert(noexcept(hamon::declval<Iterator>().failed()), "");

	my_streambuf<wchar_t> buf;
	Iterator it(&buf);
	it = L'a';
	VERIFY(it.failed());

	return true;
}

#undef VERIFY

GTEST_TEST(OStreambufIteratorTest, FailedTest)
{
	// TODO
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test1());
	/*HAMON_CXX14_CONSTEXPR_*/EXPECT_TRUE(test2());
}

}	// namespace failed_test
}	// namespace ostreambuf_iterator_test
}	// namespace hamon_iterator_test
