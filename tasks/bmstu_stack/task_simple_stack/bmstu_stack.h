#pragma once

#include <exception>
#include <iostream>
#include <utility>
#include <memory>

namespace bmstu
{
template <typename T>
class stack
{
   public:
	stack() : data_(nullptr), size_(0u), capacity_(0u) 
	{
		reallocate(1u);
	}

	bool empty() const noexcept { return size_ == 0u; }

	size_t size() const noexcept { return size_; }

	~stack() 
	{
		clear();
		operator delete[](data_);
	}

	template <typename... Args>
	void emplace(Args&&... args)
	{
		if (size_ >= capacity_)
		{
			reallocate(capacity_ + 1);
		}
		new (data_ + size_) T(std::forward<Args>(args)...);
		++size_;
	}

	void push(T&& value)
	{
		if (size_ >= capacity_)
		{
			reallocate(capacity_ + 1);
		}
		new (data_ + size_) T(std::move(value));
		++size_;
	}

	void clear() noexcept
	{
		while (size_ > 0)
		{
			data_[--size_].~T();
		}
	}

	void push(const T& value)
	{
		if (size_ >= capacity_)
		{
			reallocate(capacity_ + 1);
		}
		new (data_ + size_) T(value);
		++size_;
	}

	void pop()
	{
		if (empty())
		{
			throw std::underflow_error("Stack is empty");
		}
		--size_;
		data_[size_].~T();
	}

	T& top()
	{
		if (empty())
		{
			throw std::underflow_error("Stack is empty");
		}
		return data_[size_ - 1];
	}

	const T& top() const
	{
		if (empty())
		{
			throw std::underflow_error("Stack is empty");
		}
		return data_[size_ - 1];
	}

   private:
	T* data_;
	size_t size_;
	size_t capacity_;

	void reallocate(size_t new_capacity)
	{
		if (new_capacity <= capacity_)
			return;

		T* new_data = static_cast<T*>(operator new[](new_capacity * sizeof(T)));
		
		// Перемещаем существующие элементы
		for (size_t i = 0; i < size_; ++i)
		{
			try
			{
				new (new_data + i) T(std::move(data_[i]));
			}
			catch (...)
			{
				// В случае исключения уничтожаем уже созданные объекты
				for (size_t j = 0; j < i; ++j)
				{
					new_data[j].~T();
				}
				operator delete[](new_data);
				throw;
			}
		}
		
		// Уничтожаем старые объекты
		for (size_t i = 0; i < size_; ++i)
		{
			data_[i].~T();
		}
		
		operator delete[](data_);
		data_ = new_data;
		capacity_ = new_capacity;
	}
};
}
// namespace bmstu
