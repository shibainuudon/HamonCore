/**
 *	@file	basic_stringbuf.hpp
 *
 *	@brief	basic_stringbuf の定義
 */

#ifndef HAMON_SSTREAM_BASIC_STRINGBUF_HPP
#define HAMON_SSTREAM_BASIC_STRINGBUF_HPP

#include <hamon/sstream/basic_stringbuf_fwd.hpp>
#include <hamon/streambuf/basic_streambuf.hpp>
#include <hamon/memory/allocator.hpp>
#include <hamon/memory/allocator_traits.hpp>
#include <hamon/string/basic_string.hpp>
#include <hamon/string/char_traits.hpp>
#include <hamon/string_view/basic_string_view.hpp>
#include <hamon/type_traits/enable_if.hpp>
#include <hamon/type_traits/is_convertible.hpp>
#include <hamon/type_traits/is_same.hpp>
#include <hamon/utility/move.hpp>

#if 1
namespace hamon
{

// 31.8.2 Class template basic_stringbuf[stringbuf]

template <typename charT, typename traits/* = char_traits<charT>*/, typename Allocator/* = allocator<charT>*/>
class basic_stringbuf : public hamon::basic_streambuf<charT, traits>
{
public:
	using char_type = charT;
	using int_type = typename traits::int_type;
	using pos_type = typename traits::pos_type;
	using off_type = typename traits::off_type;
	using traits_type = traits;
	using allocator_type = Allocator;

	// [stringbuf.cons], constructors
	basic_stringbuf()
		: basic_stringbuf(ios_base::in | ios_base::out)
	{}

	explicit
	basic_stringbuf(ios_base::openmode which)
		// [stringbuf.cons]/1
		: hamon::basic_streambuf<charT, traits>()
		, mode(which)
	{
		init_buf_ptrs();
	}

	explicit
	basic_stringbuf(
		hamon::basic_string<charT, traits, Allocator> const& s,
		ios_base::openmode which = ios_base::in | ios_base::out)
		// [stringbuf.cons]/3
		: hamon::basic_streambuf<charT, traits>()
		, mode(which)
		, buf(s)
	{
		init_buf_ptrs();
	}

	explicit
	basic_stringbuf(Allocator const& a)
		: basic_stringbuf(ios_base::in | ios_base::out, a)
	{}

	basic_stringbuf(ios_base::openmode which, Allocator const& a)
		// [stringbuf.cons]/4
		: hamon::basic_streambuf<charT, traits>()
		, mode(which)
		, buf(a)
	{
		init_buf_ptrs();
	}

	explicit
	basic_stringbuf(
		hamon::basic_string<charT, traits, Allocator>&& s,
		ios_base::openmode which = ios_base::in | ios_base::out)
		// [stringbuf.cons]/6
		: hamon::basic_streambuf<charT, traits>()
		, mode(which)
		, buf(hamon::move(s))
	{
		init_buf_ptrs();
	}

	template <typename SAlloc>
	basic_stringbuf(
		hamon::basic_string<charT, traits, SAlloc> const& s,
		Allocator const& a)
		: basic_stringbuf(s, ios_base::in | ios_base::out, a)
	{}

	template <typename SAlloc>
	basic_stringbuf(
		hamon::basic_string<charT, traits, SAlloc> const& s,
		ios_base::openmode which,
		Allocator const& a)
		// [stringbuf.cons]/7
		: hamon::basic_streambuf<charT, traits>()
		, mode(which)
		, buf{s, a}
	{
		init_buf_ptrs();
	}

	template <typename SAlloc,
		// [stringbuf.cons]/8
		typename = hamon::enable_if_t<
			!hamon::is_same_v<SAlloc, Allocator>>>
	explicit
	basic_stringbuf(
		hamon::basic_string<charT, traits, SAlloc> const& s,
		ios_base::openmode which = ios_base::in | ios_base::out)
		// [stringbuf.cons]/9
		: hamon::basic_streambuf<charT, traits>()
		, mode(which)
		, buf(s)
	{
		init_buf_ptrs();
	}

	template <typename T,
		// [stringbuf.cons]/11
		typename = hamon::enable_if_t<
			hamon::is_convertible_v<T const&, hamon::basic_string_view<charT, traits>>>>
	explicit
	basic_stringbuf(T const& t,
		ios_base::openmode which = ios_base::in | ios_base::out)
		// [stringbuf.cons]/10
		: basic_stringbuf(t, which, Allocator())
	{}

	template <typename T,
		// [stringbuf.cons]/11
		typename = hamon::enable_if_t<
			hamon::is_convertible_v<T const&, hamon::basic_string_view<charT, traits>>>>
	basic_stringbuf(T const& t, Allocator const& a)
		// [stringbuf.cons]/10
		: basic_stringbuf(t, ios_base::in | ios_base::out, a)
	{}

	template <typename T,
		// [stringbuf.cons]/11
		typename = hamon::enable_if_t<
			hamon::is_convertible_v<T const&, hamon::basic_string_view<charT, traits>>>>
	basic_stringbuf(T const& t, ios_base::openmode which, Allocator const& a)
		// [stringbuf.cons]/12
		: hamon::basic_streambuf<charT, traits>()
		, mode(which)
	{
		// [stringbuf.cons]/12
		basic_string_view<charT, traits> sv = t;
		buf = hamon::basic_string<charT, traits, Allocator>(sv, a);
		init_buf_ptrs();
	}

	basic_stringbuf(basic_stringbuf const&) = delete;

	basic_stringbuf(basic_stringbuf&& rhs)
		// [stringbuf.cons]/13
		: hamon::basic_streambuf<charT, traits>(rhs)
		, mode(rhs.mode)
		, buf(hamon::move(rhs).str())
	{
		move_init(hamon::move(rhs));
	}

	basic_stringbuf(basic_stringbuf&& rhs, Allocator const& a)
		// [stringbuf.cons]/13
		: hamon::basic_streambuf<charT, traits>(rhs)
		, mode(rhs.mode)
		, buf{hamon::move(rhs).str(), a}
	{
		move_init(hamon::move(rhs));
	}

	// [stringbuf.assign], assignment and swap
	basic_stringbuf& operator=(basic_stringbuf const&) = delete;

	basic_stringbuf& operator=(basic_stringbuf&& rhs);

	void swap(basic_stringbuf& rhs)
		noexcept(
			hamon::allocator_traits<Allocator>​::​propagate_on_container_swap​::​value ||
			hamon::allocator_traits<Allocator>​::​is_always_equal​::​value);

	// [stringbuf.members], getters and setters
	allocator_type get_allocator() const noexcept
	{
		// [stringbuf.members]/5
		return buf.get_allocator();
	}

	hamon::basic_string<charT, traits, Allocator> str() const&
	{
		// [stringbuf.members]/6
		return hamon::basic_string<charT, traits, Allocator>(view(), get_allocator());
	}

	template <typename SAlloc,
		// [stringbuf.members]/7
		typename = hamon::enable_if_t<
			hamon::detail::is_allocator_v<SAlloc>>>
	hamon::basic_string<charT, traits, SAlloc> str(SAlloc const& sa) const
	{
		// [stringbuf.members]/8
		return hamon::basic_string<charT, traits, SAlloc>(view(), sa);
	}

	hamon::basic_string<charT, traits, Allocator> str() &&
	{
		// [stringbuf.members]/10
		const hamon::basic_string_view<charT, traits> __view = view();
		typename hamon::basic_string<charT, traits, Allocator>::size_type __pos = __view.empty() ? 0 : __view.data() - buf.data();
		hamon::basic_string<charT, traits, Allocator> __result(hamon::move(buf), __pos, __view.size(), buf.get_allocator());

		// [stringbuf.members]/9
		init_buf_ptrs();

		return __result;
	}

	hamon::basic_string_view<charT, traits> view() const noexcept
	{
		// [stringbuf.members]/12
		if (mode & ios_base::out)
		{
			if (__hm_ < this->pptr())
			{
				__hm_ = this->pptr();
			}

			// [stringbuf.members]/12.1
			return hamon::basic_string_view<charT, traits>(this->pbase(), __hm_ - this->pbase());
		}
		else if (mode & ios_base::in)
		{
			// [stringbuf.members]/12.2
			return hamon::basic_string_view<charT, traits>(this->eback(), this->egptr() - this->eback());
		}
		else
		{
			// [stringbuf.members]/12.3
			return hamon::basic_string_view<charT, traits>();
		}
	}

	void str(hamon::basic_string<charT, traits, Allocator> const& s)
	{
		// [stringbuf.members]/14
		buf = s;
		init_buf_ptrs();
	}

	template <typename SAlloc,
		// [stringbuf.members]/15
		typename = hamon::enable_if_t<
			!hamon::is_same_v<SAlloc, Allocator>>>
	void str(hamon::basic_string<charT, traits, SAlloc> const& s)
	{
		// [stringbuf.members]/16
		buf = s;
		init_buf_ptrs();
	}

	void str(hamon::basic_string<charT, traits, Allocator>&& s)
	{
		// [stringbuf.members]/17
		buf = hamon::move(s);
		init_buf_ptrs();
	}

	template <typename T,
		// [stringbuf.members]/18
		typename = hamon::enable_if_t<
			hamon::is_convertible_v<T const&, hamon::basic_string_view<charT, traits>>>>
	void str(T const& t)
	{
		// [stringbuf.members]/19
		hamon::basic_string_view<charT, traits> sv = t;
		buf = sv;
		init_buf_ptrs();
	}

protected:
	// [stringbuf.virtuals], overridden virtual functions
	int_type underflow() override
	{
		if (__hm_ < this->pptr())
		{
			__hm_ = this->pptr();
		}

		if (mode & ios_base::in)
		{
			if (this->egptr() < __hm_)
			{
				this->setg(this->eback(), this->gptr(), __hm_);
			}

			if (this->gptr() < this->egptr())
			{
				return traits_type::to_int_type(*this->gptr());
			}
		}

		return traits_type::eof();
	}

	int_type pbackfail(int_type c = traits::eof()) override
	{
		if (__hm_ < this->pptr())
		{
			__hm_ = this->pptr();
		}

		if (this->eback() < this->gptr())
		{
			if (traits_type::eq_int_type(c, traits_type::eof()))
			{
				this->setg(this->eback(), this->gptr() - 1, __hm_);
				return traits_type::not_eof(c);
			}

			if ((mode & ios_base::out) || traits_type::eq(traits_type::to_char_type(c), this->gptr()[-1]))
			{
				this->setg(this->eback(), this->gptr() - 1, __hm_);
				*this->gptr() = traits_type::to_char_type(c);
				return c;
			}
		}

		return traits_type::eof();
	}

	int_type overflow(int_type c = traits::eof()) override
	{
		if (!traits_type::eq_int_type(c, traits_type::eof()))
		{
			ptrdiff_t __ninp = this->gptr() - this->eback();
			if (this->pptr() == this->epptr())
			{
				if (!(mode & ios_base::out))
				{
					return traits_type::eof();
				}

#    if _LIBCPP_HAS_EXCEPTIONS
				try
				{
#    endif // _LIBCPP_HAS_EXCEPTIONS
					ptrdiff_t __nout = this->pptr() - this->pbase();
					ptrdiff_t __hm = __hm_ - this->pbase();
					buf.push_back(char_type());
					buf.resize(buf.capacity());
					char_type* __p = const_cast<char_type*>(buf.data());
					this->setp(__p, __p + buf.size());
					this->pbump((int)__nout);
					__hm_ = this->pbase() + __hm;
#    if _LIBCPP_HAS_EXCEPTIONS
				}
				catch (...)
				{
					return traits_type::eof();
				}
#    endif // _LIBCPP_HAS_EXCEPTIONS
			}

			__hm_ = std::max(this->pptr() + 1, __hm_);

			if (mode & ios_base::in)
			{
				char_type* __p = const_cast<char_type*>(buf.data());
				this->setg(__p, __p + __ninp, __hm_);
			}

			return this->sputc(traits_type::to_char_type(c));
		}

		return traits_type::not_eof(c);
	}

#if 0
	// [stringbuf.virtuals]/15
	basic_streambuf<charT, traits>* setbuf(charT*, streamsize) override;
#endif

	pos_type seekoff(off_type off, ios_base::seekdir way,
		ios_base::openmode which = ios_base::in | ios_base::out) override
	{
		if (__hm_ < this->pptr())
		{
			__hm_ = this->pptr();
		}

		if ((which & (ios_base::in | ios_base::out)) == 0)
		{
			return pos_type(-1);
		}

		if ((which & (ios_base::in | ios_base::out)) == (ios_base::in | ios_base::out) && way == ios_base::cur)
		{
			return pos_type(-1);
		}

		const ptrdiff_t __hm = __hm_ == nullptr ? 0 : __hm_ - buf.data();
		off_type __noff;

		switch (way)
		{
		case ios_base::beg:
			__noff = 0;
			break;
		case ios_base::cur:
			if (which & ios_base::in)
			{
				__noff = this->gptr() - this->eback();
			}
			else
			{
				__noff = this->pptr() - this->pbase();
			}
			break;
		case ios_base::end:
			__noff = __hm;
			break;
		default:
			return pos_type(-1);
		}

		__noff += off;
		if (__noff < 0 || __hm < __noff)
		{
			return pos_type(-1);
		}

		if (__noff != 0)
		{
			if ((which & ios_base::in) && this->gptr() == nullptr)
			{
				return pos_type(-1);
			}

			if ((which & ios_base::out) && this->pptr() == nullptr)
			{
				return pos_type(-1);
			}
		}

		if (which & ios_base::in)
		{
			this->setg(this->eback(), this->eback() + __noff, __hm_);
		}

		if (which & ios_base::out)
		{
			this->setp(this->pbase(), this->epptr());
			this->pbump((int)__noff);
		}

		return pos_type(__noff);
	}

	pos_type seekpos(pos_type sp,
		ios_base::openmode which = ios_base::in | ios_base::out) override
	{
		// [stringbuf.virtuals]/13
		return seekoff(off_type(sp), ios_base::beg, which);
	}

private:
	void init_buf_ptrs()
	{
		__hm_ = nullptr;
		char_type* __data = const_cast<char_type*>(buf.data());
		typename hamon::basic_string<charT, traits, Allocator>::size_type __sz = buf.size();
		if (mode & ios_base::in)
		{
			__hm_ = __data + __sz;
			this->setg(__data, __data, __hm_);
		}
		if (mode & ios_base::out)
		{
			__hm_ = __data + __sz;
			buf.resize(buf.capacity());
			__data = const_cast<char_type*>(buf.data());
			this->setp(__data, __data + buf.size());
			if (mode & (ios_base::app | ios_base::ate))
			{
				while (__sz > INT_MAX)
				{
					this->pbump(INT_MAX);
					__sz -= INT_MAX;
				}

				if (__sz > 0)
				{
					this->pbump((int)__sz);
				}
			}
		}
	}

private:
	ios_base::openmode mode;                        // exposition only
	hamon::basic_string<charT, traits, Allocator> buf;     // exposition only
	mutable char_type* __hm_/*high_mark*/ = nullptr;
};

template <typename charT, typename traits, typename Allocator>
void swap(
	basic_stringbuf<charT, traits, Allocator>& x,
	basic_stringbuf<charT, traits, Allocator>& y)
	noexcept(noexcept(x.swap(y)))
{
	// [stringbuf.assign]/6
	x.swap(y);
}

}	// namespace hamon
#endif

#endif // HAMON_SSTREAM_BASIC_STRINGBUF_HPP
