#pragma once

#include <utility>

template<typename T>
class shared_ptr;

template<typename T, typename... Args>
shared_ptr<T> make_shared(Args&&... args);

template<typename T>
class shared_ptr {
private:
    struct ControlBlock {
        T* ptr;
        int ref_count;

        ControlBlock(T* p) : ptr(p), ref_count(1) {}
        
        ~ControlBlock() {
            delete ptr;
        }
    };

    ControlBlock* cb;

    void increment_ref() {
        if (cb) {
            cb->ref_count++;
        }
    }

    void decrement_ref() {
        if (cb) {
            cb->ref_count--;
            if (cb->ref_count == 0) {
                delete cb;
            }
        }
    }

public:
    shared_ptr() : cb(nullptr) {}

    //правило 5

    ~shared_ptr() {
        decrement_ref();
    }

    shared_ptr(const shared_ptr& other) noexcept : cb(other.cb) {
        increment_ref();
    }

    shared_ptr& operator=(const shared_ptr& other) {
        if (this != &other) {
            decrement_ref();
            cb = other.cb;
            increment_ref();
        }
        return *this;
    }

    shared_ptr(shared_ptr&& other) noexcept : cb(other.cb) {
        other.cb = nullptr;
    }

    shared_ptr& operator=(shared_ptr&& other) noexcept {
        if (this != &other) {
            decrement_ref();
            cb = other.cb;
            other.cb = nullptr;
        }
        return *this;
    }
    
    
    explicit shared_ptr(T* ptr) : cb(new ControlBlock(ptr)) {}
    
    T& operator*() const {
        return *(cb->ptr);
    }
    
    T* operator->() const {
        return cb->ptr;
    }
    
    int use_count() const {
        return cb ? cb->ref_count : 0;
    }
    
    bool empty() const {
        return cb == nullptr;
    }
    
    template<typename U, typename... Args>
    friend shared_ptr<U> make_shared(Args&&... args);
};

template<typename T, typename... Args>
shared_ptr<T> make_shared(Args&&... args) {
    return shared_ptr<T>(new T(std::forward<Args>(args)...));
}
