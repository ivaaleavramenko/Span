#pragma once

#include <array>
#include <cstddef>


template <class T>
class Span {
    
    // Nested types
    using element_type      = T;
    using value_type        = std::remove_cv_t<T>;
    using size_type         = std::size_t;
    using difference_type   = std::ptrdiff_t;
    using pointer           = T*;
    using const_pointer     = const pointer*;
    using reference         = T&;
    using const_reference   = const reference&;
    
    pointer                   ptr_;
    size_type                 size_;


public:
    constexpr Span() noexcept : ptr_( nullptr ), size_( 0 ) {}

    template < class It >
    constexpr Span( It first, size_type count )
        : ptr_( first ), size_(count) {}
 
    template < class It, class End >
    constexpr Span( It first, End last ) 
        : ptr_( first ), size_( static_cast<size_t>(last - first) ) {}


    template < size_type N >
    constexpr Span( std::type_identity_t<element_type> (&arr)[N] ) noexcept 
        : ptr_(arr), size_(N) {}


    template< class U, size_type N >
    constexpr Span( std::array<U, N>& arr ) noexcept 
        : ptr_( &arr[0] ), size_(N) {}

    
    template< class U, size_type N >
    constexpr Span( const std::array<U, N>& arr ) noexcept 
        : ptr_( &arr[0] ), size_(N) {}


    template <class R>
    constexpr Span(R& other) noexcept 
        : ptr_(other.data()), size_(other.size()) {}


    template <class R>
    constexpr Span(const R& other) noexcept 
        : ptr_(other.data()), size_(other.size()) {}

    
    template <class U>
    constexpr Span(const Span<U>& source) noexcept
        : ptr_(source.data()), size_(source.size()) {}


    constexpr Span( const Span& other ) noexcept = default;
    constexpr Span& operator=(const Span& other) noexcept = default;
    


    constexpr pointer operator[](size_type offset) {
        return *(ptr_ + offset);
    }

    constexpr const_pointer operator[](size_type offset) const {
        return *(ptr_ + offset);
    }


    constexpr pointer begin()       noexcept { return ptr_; }
    constexpr const_pointer begin() const noexcept { return ptr_; }

    constexpr pointer end()         noexcept { return ptr_ + size_; }
    constexpr const_pointer end() const  noexcept { return ptr_ + size_; }
    
    

    size_type size()  const noexcept  { return size_; }
    bool      empty() const noexcept  { return size_ == 0; }

    // Access
    pointer         data()             { return ptr_; }
    const_pointer   data()  const      { return ptr_; }

    reference       front()            { return *ptr_; }
    const_reference front() const      { return *ptr_; }
    reference       back()             { return *(ptr_ + size_ - 1); }
    const_reference back() const       { return *(ptr_ + size_ - 1); }

    constexpr size_type size_bytes() const noexcept {
        return size_ * sizeof(element_type);
    }


    // Nested views
    constexpr auto first(size_type count) const noexcept {
        return Span(ptr_, count);
    }

    constexpr auto last(size_type count) const noexcept {
        return Span(ptr_ + size_ - count, count);
    }


    constexpr auto subSpan(size_type offset, size_type count) const noexcept {
        return Span(ptr_ + offset, count);
    }
};
