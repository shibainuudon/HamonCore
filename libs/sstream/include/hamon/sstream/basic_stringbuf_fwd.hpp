/**
 *	@file	basic_stringbuf_fwd.hpp
 *
 *	@brief	basic_stringbuf の前方宣言
 */

#ifndef HAMON_SSTREAM_BASIC_STRINGBUF_FWD_HPP
#define HAMON_SSTREAM_BASIC_STRINGBUF_FWD_HPP

#include <hamon/memory/allocator_fwd.hpp>
#include <hamon/string/char_traits_fwd.hpp>

#if 0	// TODO
#include <sstream>
namespace hamon
{
using std::basic_stringbuf;
}	// namespace hamon

#else
namespace hamon
{

// [stringbuf], class template basic_stringbuf
template <typename charT, typename traits = char_traits<charT>, typename Allocator = allocator<charT>>
class basic_stringbuf;

}	// namespace hamon
#endif

#endif // HAMON_SSTREAM_BASIC_STRINGBUF_FWD_HPP
