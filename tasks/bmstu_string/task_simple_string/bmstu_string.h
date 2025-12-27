#pragma once

#include <exception>
#include <iostream>
#include <initializer_list>
#include <cstring>
#include <algorithm>

namespace bmstu
{
template <typename T>
class simple_basic_string;

typedef simple_basic_string<char> string;
typedef simple_basic_string<wchar_t> wstring;
typedef simple_basic_string<char16_t> u16string;
typedef simple_basic_string<char32_t> u32string;

template <typename T>
class simple_basic_string
{
   public:
	/// Конструктор по умолчанию
	simple_basic_string() : ptr_(new T[1]{0}), size_(0) {}

	simple_basic_string(size_t size) : ptr_(new T[size + 1]), size_(size) 
	{
		std::fill_n(ptr_, size, T(' '));
		ptr_[size] = 0;
	}

	simple_basic_string(std::initializer_list<T> il)
		: ptr_(new T[il.size() + 1]), size_(il.size())
	{
		std::copy(il.begin(), il.end(), ptr_);
		ptr_[size_] = 0;
	}

	/// Конструктор с параметром си-строки
	simple_basic_string(const T* c_str) : size_(strlen_(c_str))
	{
		ptr_ = new T[size_ + 1];
		std::copy(c_str, c_str + size_, ptr_);
		ptr_[size_] = 0;
	}

	/// Конструктор копирования
	simple_basic_string(const simple_basic_string& other) 
		: size_(other.size_)
	{
		ptr_ = new T[size_ + 1];
		std::copy(other.ptr_, other.ptr_ + size_ + 1, ptr_);
	}

	/// Перемещающий конструктор
	simple_basic_string(simple_basic_string&& dying) 
		: ptr_(dying.ptr_), size_(dying.size_)
	{
		dying.ptr_ = nullptr;
		dying.size_ = 0;
	}

	/// Деструктор
	~simple_basic_string() 
	{
		clean_();
	}

	/// Геттер на си-строку
	const T* c_str() const { return ptr_; }

	size_t size() const { return size_; }

	/// Оператор перемещающего присваивания
	simple_basic_string& operator=(simple_basic_string&& other)
	{
		if (this != &other) {
			clean_();
			ptr_ = other.ptr_;
			size_ = other.size_;
			other.ptr_ = nullptr;
			other.size_ = 0;
		}
		return *this;
	}

	/// Оператор копирующего присваивания си строки
	simple_basic_string& operator=(const T* c_str) 
	{
		if (ptr_ != c_str) {
			size_t new_size = strlen_(c_str);
			T* new_ptr = new T[new_size + 1];
			std::copy(c_str, c_str + new_size + 1, new_ptr);
			clean_();
			ptr_ = new_ptr;
			size_ = new_size;
		}
		return *this;
	}

	/// Оператор копирующего присваивания
	simple_basic_string& operator=(const simple_basic_string& other)
	{
		if (this != &other) {
			T* new_ptr = new T[other.size_ + 1];
			std::copy(other.ptr_, other.ptr_ + other.size_ + 1, new_ptr);
			clean_();
			ptr_ = new_ptr;
			size_ = other.size_;
		}
		return *this;
	}

	friend simple_basic_string<T> operator+(const simple_basic_string<T>& left,
											const simple_basic_string<T>& right)
	{
		simple_basic_string<T> result(left.size_ + right.size_);
		std::copy(left.ptr_, left.ptr_ + left.size_, result.ptr_);
		std::copy(right.ptr_, right.ptr_ + right.size_, result.ptr_ + left.size_);
		result.ptr_[result.size_] = 0;
		return result;
	}

	template <typename S>
	friend S& operator<<(S& os, const simple_basic_string& obj)
	{
		for (size_t i = 0; i < obj.size_; ++i) {
			os << obj.ptr_[i];
		}
		return os;
	}

	template <typename S>
	friend S& operator>>(S& is, simple_basic_string& obj)
	{
		obj.clean_();
		obj.size_ = 0;
		obj.ptr_ = new T[1]{0};
		
		T ch;
		size_t capacity = 1;
		size_t pos = 0;
		
		while (is.get(ch)) {
			if (ch == '\n') {
				// Сохраняем символ новой строки и продолжаем
				if (pos + 1 >= capacity) {
					capacity *= 2;
					T* new_ptr = new T[capacity];
					std::copy(obj.ptr_, obj.ptr_ + pos, new_ptr);
					delete[] obj.ptr_;
					obj.ptr_ = new_ptr;
				}
				obj.ptr_[pos++] = ch;
				obj.size_++;
				continue;
			}
			if (ch == '\0' || ch == EOF) {
				break;
			}
			
			if (pos + 1 >= capacity) {
				capacity *= 2;
				T* new_ptr = new T[capacity];
				std::copy(obj.ptr_, obj.ptr_ + pos, new_ptr);
				delete[] obj.ptr_;
				obj.ptr_ = new_ptr;
			}
			obj.ptr_[pos++] = ch;
			obj.size_++;
		}
		
		obj.ptr_[obj.size_] = 0;
		return is;
	}

	simple_basic_string& operator+=(const simple_basic_string& other)
	{
		size_t new_size = size_ + other.size_;
		T* new_ptr = new T[new_size + 1];
		std::copy(ptr_, ptr_ + size_, new_ptr);
		std::copy(other.ptr_, other.ptr_ + other.size_, new_ptr + size_);
		new_ptr[new_size] = 0;
		
		clean_();
		ptr_ = new_ptr;
		size_ = new_size;
		
		return *this;
	}

	simple_basic_string& operator+=(T symbol)
	{
		T* new_ptr = new T[size_ + 2];
		std::copy(ptr_, ptr_ + size_, new_ptr);
		new_ptr[size_] = symbol;
		new_ptr[size_ + 1] = 0;
		
		clean_();
		ptr_ = new_ptr;
		size_++;
		
		return *this;
	}

	T& operator[](size_t index) noexcept 
	{ 
		return *(ptr_ + index); 
	}

	const T& operator[](size_t index) const noexcept 
	{ 
		return *(ptr_ + index); 
	}

	T& at(size_t index) 
	{ 
		if (index >= size_) {
			throw std::out_of_range("Wrong index");
		}
		return *(ptr_ + index); 
	}

	const T& at(size_t index) const
	{ 
		if (index >= size_) {
			throw std::out_of_range("Wrong index");
		}
		return *(ptr_ + index); 
	}

	T* data() { return ptr_; }

	const T* data() const { return ptr_; }

   private:
	static size_t strlen_(const T* str) 
	{
		if (!str) return 0;
		const T* p = str;
		while (*p) ++p;
		return p - str;
	}

	void clean_() 
	{
		if (ptr_) {
			delete[] ptr_;
			ptr_ = nullptr;
		}
		size_ = 0;
	}

	T* ptr_ = nullptr;
	size_t size_ = 0;
};
}  // namespace bmstu
