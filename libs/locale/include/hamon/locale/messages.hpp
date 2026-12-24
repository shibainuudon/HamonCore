/**
 *	@file	messages.hpp
 *
 *	@brief	messages の定義
 */

#ifndef HAMON_LOCALE_MESSAGES_HPP
#define HAMON_LOCALE_MESSAGES_HPP

#include <hamon/locale/messages_base.hpp>
#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>
#include <hamon/config.hpp>

namespace hamon
{

// 28.3.4.8.2 Class template messages[locale.messages]
template <typename charT>
class messages : public locale::facet, public messages_base
{
public:
	using char_type = charT;
	using string_type = hamon::basic_string<charT>;

	explicit HAMON_CXX20_CONSTEXPR
	messages(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

#if 0
	catalog open(hamon::string const& name, locale const& loc) const
	{
		// [locale.messages.members]/1
		return do_open(name, loc);
	}

	string_type get(catalog cat, int set, int msgid, string_type const& dfault) const
	{
		// [locale.messages.members]/2
		return do_get(cat, set, msgid, dfault);
	}

	void close(catalog cat) const
	{
		// [locale.messages.members]/3
		do_close(cat);
	}
#endif

	static constexpr locale::id id()
	{
		return locale::id::get_facet_id<messages>();
	}

protected:
	HAMON_CXX20_CONSTEXPR
	~messages() override
	{}

#if 0
	virtual catalog do_open(hamon::string const&, locale const&) const;
	virtual string_type do_get(catalog, int set, int msgid, string_type const& dfault) const;
	virtual void do_close(catalog) const;
#endif
};

}	// namespace hamon

#endif // HAMON_LOCALE_MESSAGES_HPP
