#pragma once
#include <exception>
#include <new>

namespace bmstu
{

template <typename T>
class stack
{
public:
    stack()
    {
        data = nullptr;
        sz = 0;
    }

    ~stack()
    {
        clear();
        operator delete[](data);
    }

    bool empty() const
    {
        return sz == 0;
    }

    size_t size() const
    {
        return sz;
    }

    template <typename... Args>
    void emplace(Args&&... args)
    {
        resize(sz + 1);
        new (data + sz) T(args...);
        ++sz;
    }

    void push(const T& value)
    {
        resize(sz + 1);
        new (data + sz) T(value);
        ++sz;
    }

    void push(T&& value)
    {
        resize(sz + 1);
        new (data + sz) T(std::move(value));
        ++sz;
    }

    void pop()
    {
        if (empty())
            throw std::underflow_error("stack is empty");

        --sz;
        data[sz].~T();
    }

    T& top()
    {
        if (empty())
            throw std::underflow_error("stack is empty");

        return data[sz - 1];
    }

    const T& top() const
    {
        if (empty())
            throw std::underflow_error("stack is empty");

        return data[sz - 1];
    }

    void clear()
    {
        while (sz > 0)
        {
            --sz;
            data[sz].~T();
        }
    }

private:
    T* data;
    size_t sz;

    void resize(size_t newSize)
    {
        T* newData = static_cast<T*>(
            operator new[](newSize * sizeof(T)));

        for (size_t i = 0; i < sz; i++)
        {
            new (newData + i) T(std::move(data[i]));
            data[i].~T();
        }

        operator delete[](data);
        data = newData;
    }
};

} 
