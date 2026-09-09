#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>

// ThreadSafeQueue: hang doi dung chung giua thread nhan mang (producer)
// va thread xu ly (consumer). An toan khi nhieu thread cung push/pop.
template<typename T>
class ThreadSafeQueue {
public:
    // Producer goi ham nay - luon thanh cong ngay (khong bao gio block)
    void push(const T& item) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(item);
        } // <-- lock_guard tu dong unlock() o day khi ra khoi scope
        cv_.notify_one(); // danh thuc 1 thread dang cho (neu co)
    }

    // Consumer goi ham nay - BLOCKING, thread se "ngu" (khong ton CPU)
    // cho den khi co item moi trong queue.
    T pop() {
        std::unique_lock<std::mutex> lock(mutex_); // unique_lock (khong phai lock_guard)
                                                     // vi cv_.wait() can tu unlock/relock duoc
        cv_.wait(lock, [this] { return !queue_.empty(); });
        // Neu toi day: queue_ chac chan khong rong (predicate da true),
        // bat ke co bao nhieu lan spurious wakeup xay ra truoc do.
        T item = queue_.front();
        queue_.pop();
        return item;
    }

    // Giong pop() nhung CO GIOI HAN THOI GIAN CHO. Neu het thoi gian ma van
    // chua co item, tra ve false (khong block vo han). Quan trong cho vong lap
    // can "tinh day" dinh ky de lam viec khac (vi du checkStaleTracks) ke ca khi
    // khong co du lieu moi den - neu chi dung pop() thuong, vong lap se treo vo han
    // khi nguon du lieu ngung gui, khong bao gio chay toi logic dinh ky duoc.
    bool tryPop(T& outItem, std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(mutex_);
        if (!cv_.wait_for(lock, timeout, [this] { return !queue_.empty(); })) {
            return false;  // het thoi gian cho, van khong co item
        }
        outItem = queue_.front();
        queue_.pop();
        return true;
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

private:
    mutable std::mutex mutex_; // mutable: cho phep lock trong ham const (size())
    std::condition_variable cv_;
    std::queue<T> queue_;
};
