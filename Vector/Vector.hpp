#pragma once

#include <memory>
#include <cstddef>

template<
    class T,
    class Allocator = std::allocator<T>
>class Vector{
    public:
        Vector(): data_(nullptr), size_(0), capacity_(0)
        {}

        Vector(std::size_t size): size_(size), capacity_(size)
        {
            data_ = new T[size];
        }

        Vector(const Vector &other)
        {
            data_ = new T[other.capacity_];
            size_ = other.size_;
            capacity_ = other.capacity_;

            for(std::size_t i = 0; i < size_; ++i)
            {
                data_[i] = other.data_[i];
            }
        }

        Vector &operator=(const Vector& other)
        {
            if(this != &other)
            {
                T *newData= new T[other.capacity_];

                for(std::size_t i = 0; i < other.size_; ++i)
                    newData[i] = other.data_[i];

                delete[] data_;
                data_ = newData;
                size_ = other.size_;
                capacity_ = other.capacity_;
            }

            return *this;
        }

        T &operator[](std::size_t pos)
        {
            return data_[pos];
        }

        const T &operator[](std::size_t pos) const
        {
            return data_[pos];
        }

        void Push_Back(const T& value)
        {
            if(size_ == capacity_)
            {
                std::size_t newCap = (capacity_ == 0) ? 1 : capacity_ * 2;
                T *newData = new T[newCap];

                for(std::size_t i = 0; i < size_; ++i)
                    newData[i] = data_[i];

                delete[] data_;
                data_ = newData;
                capacity_ = newCap;
            }

            data_[size_] = value;
            ++size_;
        }

        void Pop_Back()
        {
            if(size_ == 0)
                throw std::out_of_range("Pop on an empty Vector");

            --size_;
        }

        std::size_t Size() const
        {
            return size_;
        }

        std::size_t Capacity() const
        {
            return capacity_;
        }

        bool Empty() const
        {
            return (size_ == 0);
        }

        ~Vector()
        {
            if(data_ != nullptr)
            {
                delete[] data_;
                data_ = nullptr;
            }
        }
    private:
        T* data_;
        std::size_t size_;
        std::size_t capacity_;
};
