#pragma once
#include <vector>
#include <cstddef>

// RingBuffer<T> - circular buffer kich thuoc co dinh. Khi day, phan tu MOI
// GHI DE len phan tu CU NHAT (khong tu mo rong dung luong). Dung de luu lich
// su N vi tri gan nhat cua 1 track - phuc vu ve vet duoi (Qt GUI) va lam input
// cho Kalman Filter / baseline linear extrapolation.
template<typename T>
class RingBuffer {
public:
    explicit RingBuffer(size_t capacity)
        : capacity_(capacity), buffer_(capacity), size_(0), head_(0) {}

    void push(const T& item) {
        buffer_[head_] = item;
        head_ = (head_ + 1) % capacity_;
        if (size_ < capacity_) {
            size_++;
        }
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == capacity_; }

    // Truy cap phan tu theo thu tu THOI GIAN (index 0 = cu nhat, size()-1 = moi nhat).
    // KHONG phai index vat ly trong mang noi bo (head_ luon thay doi vi tri).
    const T& at(size_t logicalIndex) const {
        size_t physicalIndex;
        if (size_ < capacity_) {
            physicalIndex = logicalIndex;
        } else {
            physicalIndex = (head_ + logicalIndex) % capacity_;
        }
        return buffer_[physicalIndex];
    }

    // Lay phan tu MOI NHAT vua push() - truong hop dung nhieu nhat trong thuc te.
    const T& latest() const {
        return at(size_ - 1);
    }

private:
    size_t capacity_;
    std::vector<T> buffer_;
    size_t size_;
    size_t head_;  // vi tri se ghi phan tu TIEP THEO (khong phai phan tu moi nhat)
};
