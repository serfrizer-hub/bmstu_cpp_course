#pragma once

#include <initializer_list>
#include <stdexcept>
#include <iostream>
#include <utility>

namespace bmstu
{

template <typename T>
class basic_string
{
private:
    static constexpr size_t SSO_CAPACITY =
        (sizeof(T*) + sizeof(size_t) + sizeof(size_t)) / sizeof(T) - 1;

    struct LongString
    {
        T* ptr;
        size_t size;
        size_t capacity;
    };

    struct ShortString
    {
        T buffer[SSO_CAPACITY + 1];
        unsigned char size;
    };

    union Data
    {
        LongString long_str;
        ShortString short_str;

        Data() {}
        ~Data() {}
    };

    Data data_;
    bool is_long_;

    static size_t strlen_(const T* s)
    {
        size_t n = 0;
        while (s[n] != T(0))
            ++n;
        return n;
    }

    void make_short()
    {
        data_.short_str.size = 0;
        data_.short_str.buffer[0] = T(0);
        is_long_ = false;
    }

    void make_long(size_t cap)
    {
        data_.long_str.ptr = new T[cap + 1];
        data_.long_str.size = 0;
        data_.long_str.capacity = cap;
        data_.long_str.ptr[0] = T(0);
        is_long_ = true;
    }

    void clean_()
    {
        if (is_long_)
        {
            delete[] data_.long_str.ptr;
        }
        make_short();
    }

    void ensure_capacity(size_t new_size)
    {
        if (!is_long_ && new_size <= SSO_CAPACITY)
            return;

        if (!is_long_)
        {
            LongString tmp;
            tmp.capacity = new_size;
            tmp.size = data_.short_str.size;
            tmp.ptr = new T[tmp.capacity + 1];
            for (size_t i = 0; i < tmp.size; ++i)
                tmp.ptr[i] = data_.short_str.buffer[i];
            tmp.ptr[tmp.size] = T(0);
            data_.long_str = tmp;
            is_long_ = true;
        }
        else if (new_size > data_.long_str.capacity)
        {
            size_t new_cap = new_size;
            T* new_ptr = new T[new_cap + 1];
            for (size_t i = 0; i < data_.long_str.size; ++i)
                new_ptr[i] = data_.long_str.ptr[i];
            new_ptr[data_.long_str.size] = T(0);
            delete[] data_.long_str.ptr;
            data_.long_str.ptr = new_ptr;
            data_.long_str.capacity = new_cap;
        }
    }

public:
    basic_string()
    {
        make_short();
    }

    basic_string(size_t size)
    {
        if (size <= SSO_CAPACITY)
        {
            make_short();
            data_.short_str.size = static_cast<unsigned char>(size);
            for (size_t i = 0; i < size; ++i)
                data_.short_str.buffer[i] = T(' ');
            data_.short_str.buffer[size] = T(0);
        }
        else
        {
            make_long(size);
            data_.long_str.size = size;
            for (size_t i = 0; i < size; ++i)
                data_.long_str.ptr[i] = T(' ');
            data_.long_str.ptr[size] = T(0);
        }
    }

    basic_string(const T* c_str)
    {
        size_t len = strlen_(c_str);
        if (len <= SSO_CAPACITY)
        {
            make_short();
            data_.short_str.size = static_cast<unsigned char>(len);
            for (size_t i = 0; i < len; ++i)
                data_.short_str.buffer[i] = c_str[i];
            data_.short_str.buffer[len] = T(0);
        }
        else
        {
            make_long(len);
            data_.long_str.size = len;
            for (size_t i = 0; i < len; ++i)
                data_.long_str.ptr[i] = c_str[i];
            data_.long_str.ptr[len] = T(0);
        }
    }

    basic_string(std::initializer_list<T> il)
        : basic_string(il.size())
    {
        size_t i = 0;
        for (T c : il)
            (*this)[i++] = c;
    }

    basic_string(const basic_string& other)
    {
        if (other.is_long_)
        {
            make_long(other.data_.long_str.size);
            data_.long_str.size = other.data_.long_str.size;
            for (size_t i = 0; i < data_.long_str.size; ++i)
                data_.long_str.ptr[i] = other.data_.long_str.ptr[i];
            data_.long_str.ptr[data_.long_str.size] = T(0);
        }
else
        {
            make_short();
            data_.short_str = other.data_.short_str;
        }
    }

    basic_string(basic_string&& other) noexcept
    {
        data_ = other.data_;
        is_long_ = other.is_long_;
        other.make_short();
    }

    ~basic_string()
    {
        if (is_long_)
            delete[] data_.long_str.ptr;
    }

    basic_string& operator=(const basic_string& other)
    {
        if (this != &other)
        {
            clean_();
            new (this) basic_string(other);
        }
        return *this;
    }

    basic_string& operator=(basic_string&& other) noexcept
    {
        if (this != &other)
        {
            clean_();
            data_ = other.data_;
            is_long_ = other.is_long_;
            other.make_short();
        }
        return *this;
    }

    basic_string& operator=(const T* c_str)
    {
        clean_();
        new (this) basic_string(c_str);
        return *this;
    }

    size_t size() const
    {
        return is_long_ ? data_.long_str.size : data_.short_str.size;
    }

    size_t capacity() const
    {
        return is_long_ ? data_.long_str.capacity : SSO_CAPACITY;
    }

    bool is_using_sso() const
    {
        return !is_long_;
    }

    const T* c_str() const
    {
        return is_long_ ? data_.long_str.ptr : data_.short_str.buffer;
    }

    T& operator[](size_t index) noexcept
{
    return is_long_
        ? data_.long_str.ptr[index]
        : data_.short_str.buffer[index];
}

const T& operator[](size_t index) const noexcept
{
    return is_long_
        ? data_.long_str.ptr[index]
        : data_.short_str.buffer[index];
}

    basic_string& operator+=(const basic_string& other)
    {
        size_t new_size = size() + other.size();
        ensure_capacity(new_size);

        for (size_t i = 0; i < other.size(); ++i)
            (*this)[size() + i] = other[i];

        if (is_long_)
        {
            data_.long_str.size = new_size;
            data_.long_str.ptr[new_size] = T(0);
        }
        else
        {
            data_.short_str.size = static_cast<unsigned char>(new_size);
            data_.short_str.buffer[new_size] = T(0);
        }
        return *this;
    }

    basic_string& operator+=(T c)
    {
        size_t new_size = size() + 1;
        ensure_capacity(new_size);
        (*this)[new_size - 1] = c;

        if (is_long_)
        {
            data_.long_str.size = new_size;
            data_.long_str.ptr[new_size] = T(0);
        }
        else
        {
            data_.short_str.size = static_cast<unsigned char>(new_size);
            data_.short_str.buffer[new_size] = T(0);
        }
        return *this;
    }

    friend basic_string operator+(const basic_string& a, const basic_string& b)
    {
        basic_string r = a;
        r += b;
        return r;
    }

    template <typename S>
    friend S& operator<<(S& os, const basic_string& s)
    {
        os << s.c_str();
		return os;
    }

    template <typename S>
    friend S& operator>>(S& is, basic_string& s)
    {
        T buffer[1024];
        is >> buffer;
        s = buffer;
        return is;
    }
};

using string = basic_string<char>;
using wstring = basic_string<wchar_t>;
using u16string = basic_string<char16_t>;
using u32string = basic_string<char32_t>;

} // namespace bmstu
