/**
 *	@file	messages_byname.hpp
 *
 *	@brief	messages_byname の定義
 */

#ifndef HAMON_LOCALE_MESSAGES_BYNAME_HPP
#define HAMON_LOCALE_MESSAGES_BYNAME_HPP

#include <hamon/locale/messages.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.4.8.3 Class template messages_byname[locale.messages.byname]
template <typename charT>
class messages_byname : public messages<charT>
{
public:
	using catalog = messages_base::catalog;
	using string_type = hamon::basic_string<charT>;

	explicit messages_byname(char const*, hamon::size_t refs = 0);
	explicit messages_byname(hamon::string const&, hamon::size_t refs = 0);

protected:
	~messages_byname();
};

}	// namespace hamon

#endif // HAMON_LOCALE_MESSAGES_BYNAME_HPP
