/**
 *	@file	locale.hpp
 *
 *	@brief	locale の定義
 */

#ifndef HAMON_LOCALE_LOCALE_HPP
#define HAMON_LOCALE_LOCALE_HPP

#include <hamon/cstddef/size_t.hpp>
#include <hamon/string.hpp>

namespace hamon
{

// 28.3.3.1 Class locale[locale]
class locale
{
public:
	// [locale.types], types
	// [locale.facet], class locale​::​facet
	class facet;

	// [locale.id], class locale​::​id
	class id;

	// [locale.category], type locale​::​category
	using category = int;

	static const category   // values assigned here are for exposition only
		none     = 0,
		collate  = 0x010,
		ctype    = 0x020,
		monetary = 0x040,
		numeric  = 0x080,
		time     = 0x100,
		messages = 0x200,
		all = collate | ctype | monetary | numeric | time | messages;

	// [locale.cons], construct/copy/destroy
	constexpr locale() noexcept {}

	locale(locale const& other) noexcept;

	explicit
	locale(char const* std_name);

	explicit
	locale(hamon::string const& std_name);

	locale(locale const& other, char const* std_name, category);

	locale(locale const& other, hamon::string const& std_name, category);

	template <typename Facet>
	locale(locale const& other, Facet* f);

	locale(locale const& other, locale const& one, category);

	//~locale();                  // not virtual

	locale const& operator=(locale const& other) noexcept;

	// [locale.members], locale operations
	template <typename Facet>
	locale combine(locale const& other) const;

	HAMON_CXX20_CONSTEXPR hamon::string name() const { return "C"; }

#if 0	// TODO
	text_encoding encoding() const;
#endif

	bool operator==(locale const& other) const;

	template <typename charT, typename traits, typename Allocator>
	bool operator()(
		hamon::basic_string<charT, traits, Allocator> const& s1,
		hamon::basic_string<charT, traits, Allocator> const& s2) const;

	// [locale.statics], global locale objects
	static locale global(locale const&);
	static locale const& classic();
};

// 28.3.3.1.2.2 Class locale​::​facet[locale.facet]
class locale::facet
{
protected:
	explicit facet(hamon::size_t refs = 0);
	virtual ~facet();
	facet(facet const&) = delete;
	void operator=(facet const&) = delete;
};

// 28.3.3.1.2.3 Class locale​::​id[locale.id]
class locale::id
{
public:
	id();
	void operator=(id const&) = delete;
	id(id const&) = delete;
};

}	// namespace hamon

#endif // HAMON_LOCALE_LOCALE_HPP
