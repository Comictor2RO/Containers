#pragma once

#include <memory>
#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <utility>
#include <ranges>

template<
    class T,
    class Allocator = std::allocator<T>
>class Vector{
    public:

        //Constructors
        Vector(): data_(nullptr), size_(0), capacity_(0)
        {}

        Vector(std::size_t size): size_(size), capacity_(size)
        {
            data_ = new T[size];
        }

        //Copy constructor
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

        //Move constructor
        Vector(Vector &&other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_){
            other.data_ = nullptr;
            other.capacity_ = 0;
            other.size_ = 0;
        }

        //Assign operator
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

        //Move assignment
        Vector &operator=(Vector &&other) noexcept {
            if(this != &other) {
                delete[] data_;

                data_ = other.data_;
                size_ = other.size_;
                capacity_ = other.capacity_;

                other.data_ = nullptr;
                other.capacity_ = 0;
                other.size_ = 0;
            }
            return *this;
        }

        //operator [] pt indexare
        T &operator[](std::size_t pos)
        {
            return data_[pos];
        }

        const T &operator[](std::size_t pos) const
        {
            return data_[pos];
        }

        //At pt indexare
        T &At(std::size_t pos) {
            if (pos >= size_)
                throw std::out_of_range("Index out of range");

            return data_[pos];
        }

        const T &At(std::size_t pos) const {
            if (pos >= size_)
                throw std::out_of_range("Index out of range");

            return data_[pos];
        }

        //Data pt parsarea primului element
        T *Data(){
            return data_;
        }

        const T *Data() const {
            return data_;
        }

        //Push_Back
        void Push_Back(const T& value)
        {
            if(size_ == capacity_)
                Reserve((capacity_ == 0) ? 1 : capacity_ * 2);

            data_[size_] = value;
            ++size_;
        }

        //Pop_back
        void Pop_Back()
        {
            if(size_ == 0)
                throw std::out_of_range("Pop on an empty Vector");

            --size_;
        }

        //Clear
        void Clear() {
            size_ = 0;
        }

        //Reserve
        void Reserve(std::size_t newCapacity) {
            if (newCapacity <= capacity_)
                return;

            T *newData = new T[newCapacity];
            for (std::size_t i = 0; i < size_; ++i)
                newData[i] = data_[i];

            delete[] data_;
            data_ = newData;
            capacity_ = newCapacity;
        }

        //Resize
        void Resize(std::size_t count) {
            if (count > capacity_)
                Reserve(count);

            if (count > size_) {
                for (std::size_t i = size_; i < count; ++i)
                    data_[i] = T();
            }

            size_ = count;
        }

        void Resize(std::size_t count, const T& value) {
            if (count > capacity_)
                Reserve(count);

            if (count > size_) {
                for (std::size_t i = size_; i < count; ++i)
                    data_[i] = value;
            }

            size_ = count;
        }

        //Swap
        void Swap(Vector &other) {
            std::swap(data_, other.data_);
            std::swap(size_, other.size_);
            std::swap(capacity_, other.capacity_);
        }

        //Emplace back
        template <class... Args>
        void Emplace_Back(Args&&... args) {
            if (size_ == capacity_)
                Reserve((capacity_ == 0) ? 1 : capacity_ * 2);

            data_[size_] = T(std::forward<Args>(args)...);
            ++size_;
        }

        //Emplace
        template <class... Args>
        void Emplace(std::size_t pos, Args&&... args) {

            if (pos > size_)
                throw std::out_of_range("Index out of range");

            if (size_ == capacity_)
                Reserve((capacity_ == 0) ? 1 : capacity_ * 2);

            for (std::size_t i = size_; i > pos; --i)
                data_[i] = data_[i - 1];

            data_[pos] = T(std::forward<Args>(args)...);
            ++size_;
        }

        //Insert
        void Insert(std::size_t pos, const T& value) {
            Emplace(pos, value);
        }

        //Insert ranges
        template <std::ranges::input_range R>
        void Insert_Range(std::size_t pos, R&& value) {
            if (pos > size_)
                throw std::out_of_range("Index out of range");

            for (auto&& x : value) {
                Insert(pos, x);
                ++pos;
            }
        }

        //Append ranges
        template <std::ranges::input_range R>
        void Append_Range(R&& value) {
            for (auto&& x : value)
                Push_Back(x);
        }

        //Erase
        void Erase(std::size_t pos) {
            if (pos >= size_)
                throw std::out_of_range("Index out of range");

            for (std::size_t i = pos; i < size_ - 1; ++i)
                data_[i] = data_[i + 1];

            --size_;
        }

        //Begin
        T *Begin() {
            return data_;
        }

        const T *Begin() const {
            return data_;
        }

        //End
        T *End() {
            return data_ + size_;
        }

        const T *End() const {
            return data_ + size_;
        }


        //Front functions
        T &Front() {
            return data_[0];
        }

        const T &Front() const {
            return data_[0];
        }

        //Back functions
        T &Back() {
            return data_[size_ - 1];
        }

        const T &Back() const {
            return data_[size_ - 1];
        }

        //Shrink to fit
        void Shrink_To_Fit() {
            if (size_ == capacity_)
                return;

            if (size_ == 0) {
                delete[] data_;
                data_ = nullptr;
                capacity_ = 0;
                return;
            }

            T *newData = new T[size_];
            for (std::size_t i = 0; i < size_; ++i)
                newData[i] = data_[i];

            delete[] data_;
            data_ = newData;
            capacity_ = size_;
        }


        //Max size
        std::size_t Max_Size() const {
            return static_cast<std::size_t>(-1) / sizeof(T);
        }

        //Size
        std::size_t Size() const
        {
            return size_;
        }

        //Capacity
        std::size_t Capacity() const
        {
            return capacity_;
        }

        //Empty
        bool Empty() const
        {
            return (size_ == 0);
        }

        //Destructor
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
