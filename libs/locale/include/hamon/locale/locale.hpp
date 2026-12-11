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
	HAMON_CXX20_CONSTEXPR
	locale() noexcept;

	HAMON_CXX20_CONSTEXPR
	locale(locale const& other) noexcept;

	HAMON_CXX20_CONSTEXPR explicit
	locale(char const* std_name);

	HAMON_CXX20_CONSTEXPR explicit
	locale(hamon::string const& std_name);

	locale(locale const& other, char const* std_name, category);

	locale(locale const& other, hamon::string const& std_name, category);

	template <typename Facet>
	locale(locale const& other, Facet* f);

	locale(locale const& other, locale const& one, category);

	HAMON_CXX20_CONSTEXPR
	~locale();                  // not virtual

	HAMON_CXX20_CONSTEXPR locale const&
	operator=(locale const& other) noexcept;

	// [locale.members], locale operations
	template <typename Facet>
	locale combine(locale const& other) const;

	HAMON_CXX20_CONSTEXPR hamon::string
	name() const;

#if 0	// TODO
	text_encoding encoding() const;
#endif

	HAMON_CXX20_CONSTEXPR bool
	operator==(locale const& other) const;

	template <typename charT, typename traits, typename Allocator>
	bool operator()(
		hamon::basic_string<charT, traits, Allocator> const& s1,
		hamon::basic_string<charT, traits, Allocator> const& s2) const;

	// [locale.statics], global locale objects
#if 0
	// constexpr化するため、global関数は提供しない
	static locale global(locale const&);
#endif
	static locale const& classic();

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
	HAMON_CXX20_CONSTEXPR
	impl(char const* name)
	{
		if (name == nullptr)
		{
			hamon::detail::throw_runtime_error("locale constructed with null");
		}

		if (!(name[0] == 'C' && name[1] == '\0'))
		{
			hamon::detail::throw_runtime_error("locale constructed with other than \"C\"");
		}

		m_name = name;
	}

	//constexpr ~impl()
	//{}

	hamon::string m_name;
};

inline HAMON_CXX20_CONSTEXPR
locale::locale() noexcept
	: m_pimpl(new impl("C"))	// 標準ではグローバルロケールのコピーだが、"C"ロケールを構築するように変更
{}

inline HAMON_CXX20_CONSTEXPR
locale::locale(locale const& other) noexcept
	: m_pimpl(other.m_pimpl)
{}

inline HAMON_CXX20_CONSTEXPR
locale::locale(char const* std_name)
	// [locale.cons]/2, 3
	: m_pimpl(new impl(std_name))
{}

inline HAMON_CXX20_CONSTEXPR
locale::locale(hamon::string const& std_name)
	// [locale.cons]/5
	: locale(std_name.c_str())
{}

inline HAMON_CXX20_CONSTEXPR
locale::~locale()
{}

inline HAMON_CXX20_CONSTEXPR
locale const& locale::operator=(locale const& other) noexcept
{
	m_pimpl = other.m_pimpl;
	return *this;
}

inline HAMON_CXX20_CONSTEXPR
hamon::string locale::name() const
{
	return m_pimpl->m_name;
}

inline HAMON_CXX20_CONSTEXPR
bool locale::operator==(locale const& other) const
{
	// [locale.operators]/1
	return (m_pimpl == other.m_pimpl) || (this->name() != "*" && this->name() == other.name());
}

inline
locale const& locale::classic()
{
	static const locale instance;
	return instance;
}

}	// namespace hamon

#endif // HAMON_LOCALE_LOCALE_HPP
