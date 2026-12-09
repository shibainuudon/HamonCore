/**
 *	@file	locale.hpp
 *
 *	@brief	locale の定義
 */

#ifndef HAMON_LOCALE_LOCALE_HPP
#define HAMON_LOCALE_LOCALE_HPP

#include <hamon/cstddef/size_t.hpp>
#include <hamon/memory/shared_ptr.hpp>
#include <hamon/stdexcept/runtime_error.hpp>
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
	constexpr locale() noexcept;

	constexpr locale(locale const& other) noexcept;

	constexpr explicit
	locale(char const* std_name);

	constexpr explicit
	locale(hamon::string const& std_name);

	locale(locale const& other, char const* std_name, category);

	locale(locale const& other, hamon::string const& std_name, category);

	template <typename Facet>
	locale(locale const& other, Facet* f);

	locale(locale const& other, locale const& one, category);

	constexpr ~locale();                  // not virtual

	constexpr locale const& operator=(locale const& other) noexcept;

	// [locale.members], locale operations
	template <typename Facet>
	locale combine(locale const& other) const;

	HAMON_CXX20_CONSTEXPR hamon::string name() const;

#if 0	// TODO
	text_encoding encoding() const;
#endif

	constexpr bool operator==(locale const& other) const;

	template <typename charT, typename traits, typename Allocator>
	bool operator()(
		hamon::basic_string<charT, traits, Allocator> const& s1,
		hamon::basic_string<charT, traits, Allocator> const& s2) const;

	// [locale.statics], global locale objects
	static locale global(locale const&);
	static constexpr locale const& classic();

private:
	struct impl;

	hamon::shared_ptr<impl>	m_pimpl;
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

struct locale::impl
{
	constexpr impl()
		: m_name("C")
	{}

	constexpr ~impl()
	{}

	hamon::string m_name;
};

inline constexpr
locale::locale() noexcept
	: m_pimpl(new impl())	// 
{}

inline constexpr
locale::locale(locale const& other) noexcept
	: m_pimpl(other.m_pimpl)
{}

#if 0
inline constexpr
locale::locale(char const* std_name)
	// [locale.cons]/2, 3
	: m_pimpl(std_name ? new impl(std_name) : (hamon::detail::throw_runtime_error("locale constructed with null"), nullptr))
{}

inline constexpr
locale::locale(hamon::string const& std_name)
	// [locale.cons]/5
	: locale(std_name.c_str())
{}
#endif

inline constexpr
locale::~locale()
{}

inline constexpr
locale const& locale::operator=(locale const& other) noexcept
{
	m_pimpl = other.m_pimpl;
	return *this;
}

inline constexpr
hamon::string locale::name() const
{
	return m_pimpl->m_name;
}

inline constexpr
bool locale::operator==(locale const& other) const
{
	// [locale.operators]/1
	return (m_pimpl == other.m_pimpl) || (this->name() != "*" && this->name() == other.name());
}

//inline constexpr
//locale const& locale::classic()
//{
//	static locale instance("C");
//	return instance;
//}

}	// namespace hamon

#endif // HAMON_LOCALE_LOCALE_HPP
