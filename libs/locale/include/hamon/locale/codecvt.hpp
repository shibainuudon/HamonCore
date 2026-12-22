/**
 *	@file	codecvt.hpp
 *
 *	@brief	codecvt の定義
 */

#ifndef HAMON_LOCALE_CODECVT_HPP
#define HAMON_LOCALE_CODECVT_HPP

#include <hamon/locale/codecvt_base.hpp>
#include <hamon/locale/detail/locale_decl.hpp>
#include <hamon/locale/detail/facet_id.hpp>
#include <hamon/cstddef/size_t.hpp>

namespace hamon
{

// 28.3.4.2.5 Class template codecvt[locale.codecvt]
template <typename internT, typename externT, typename stateT>
class codecvt : public locale::facet, public codecvt_base
{
public:
	using intern_type = internT;
	using extern_type = externT;
	using state_type = stateT;

	explicit HAMON_CXX20_CONSTEXPR
	codecvt(hamon::size_t refs = 0)
		: locale::facet(refs)
	{}

#if 0
	result out(
		stateT& state,
		internT const* from,
		internT const* from_end,
		internT const*& from_next,
		externT* to,
		externT* to_end,
		externT*& to_next) const
	{
		// [locale.codecvt.members]/1
		return do_out(state, from, from_end, from_next, to, to_end, to_next);
	}

	result unshift(
		stateT& state,
		externT* to,
		externT* to_end,
		externT*& to_next) const
	{
		// [locale.codecvt.members]/2
		return do_unshift(state, to, to_end, to_next);
	}

	result in(
		stateT& state,
		externT const* from,
		externT const* from_end,
		externT const*& from_next,
		internT* to,
		internT* to_end,
		internT*& to_next) const
	{
		// [locale.codecvt.members]/3
		return do_in(state, from, from_end, from_next, to, to_end, to_next);
	}

	int encoding() const noexcept
	{
		// [locale.codecvt.members]/4
		return do_encoding();
	}

	bool always_noconv() const noexcept
	{
		// [locale.codecvt.members]/5
		return do_always_noconv();
	}

	int length(stateT& state, externT const* from, externT const* from_end, hamon::size_t max) const
	{
		// [locale.codecvt.members]/6
		return do_length(state, from, from_end, max);
	}

	int max_length() const noexcept
	{
		// [locale.codecvt.members]/7
		return do_max_length();
	}
#endif

#if defined(HAMON_HAS_CXX20_CONSTEXPR)
	static constexpr locale::id id{detail::get_facet_id<codecvt<internT, externT, stateT>>::value};
#else
	static locale::id id;
#endif

protected:
	HAMON_CXX20_CONSTEXPR
	~codecvt() override
	{}

#if 0
	virtual result do_out(
		stateT& state,
		internT const* from,
		internT const* from_end,
		internT const*& from_next,
		externT* to,
		externT* to_end,
		externT*& to_next) const;
	virtual result do_in(
		stateT& state,
		externT const* from,
		externT const* from_end,
		externT const*& from_next,
		internT* to,
		internT* to_end,
		internT*& to_next) const;
	virtual result do_unshift(
		stateT& state,
		externT* to,
		externT* to_end,
		externT*& to_next) const;

	virtual int do_encoding() const noexcept;
	virtual bool do_always_noconv() const noexcept;
	virtual int do_length(stateT&, externT const* from, externT const* end, hamon::size_t max) const;
	virtual int do_max_length() const noexcept;
#endif
};

namespace detail {

template <>
struct get_facet_id<codecvt<char, char, std::mbstate_t>>
{
	static const facet_id_enum value = facet_id_enum::codecvt_char_char;
};
template <>
struct get_facet_id<codecvt<wchar_t, char, std::mbstate_t>>
{
	static const facet_id_enum value = facet_id_enum::codecvt_wchar_t_char;
};
template <>
struct get_facet_id<codecvt<char16_t, char, std::mbstate_t>>
{
	static const facet_id_enum value = facet_id_enum::codecvt_char16_t_char;
};
template <>
struct get_facet_id<codecvt<char32_t, char, std::mbstate_t>>
{
	static const facet_id_enum value = facet_id_enum::codecvt_char32_t_char;
};
template <>
struct get_facet_id<codecvt<char16_t, char8_t, std::mbstate_t>>
{
	static const facet_id_enum value = facet_id_enum::codecvt_char16_t_char8_t;
};
template <>
struct get_facet_id<codecvt<char32_t, char8_t, std::mbstate_t>>
{
	static const facet_id_enum value = facet_id_enum::codecvt_char32_t_char8_t;
};

}	// namespace detail

}	// namespace hamon

#endif // HAMON_LOCALE_CODECVT_HPP
