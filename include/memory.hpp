#pragma once
#include<cstddef>
#include<cassert>
#include<new>
#include "order.hpp"

class Memory{
 private : 
  Order* storage_{nullptr};
  Order* free_head_{nullptr};
  std::size_t capacity_{0};

  public : 
    explicit Memory(std::size_t capacity) : storage_(nullptr) , capacity_(capacity) , free_head_(nullptr){
        if(capacity == 0) return;
        storage_ = static_cast<Order*>(::operator new(capacity * sizeof(Order), std::align_val_t{alignof(Order)}));

        for(std::size_t i = 0;i<capacity_;i++){
           Order*cur = new (&storage_[i]) Order{};
           cur->reset();
           cur->pool_next = (i + 1 < capacity_) ? &storage_[i+1] : nullptr;
           
        }
        free_head_ = &storage_[0];
    }

   ~Memory(){
    if(storage_){::operator delete(storage_, std::align_val_t{alignof(Order)});}}

    Memory(const Memory&) = delete;
    Memory& operator = (const Memory&) = delete; 

    Order* allocate() noexcept{
        if(!free_head_) return nullptr;
        Order* ret = free_head_;
        free_head_= free_head_->pool_next;
        ret->pool_next = nullptr;
        ret->reset();
        return ret;
    }

    void deallocate(Order* order) noexcept{
        assert(order >= storage_ && order < storage_ + capacity_);
        order->reset();
        order->pool_next = free_head_;
        free_head_ = order;
    }

    [[nodiscard]] std::size_t capacity() const noexcept {return capacity_;}
    [[nodiscard]] std::size_t used_count() const noexcept{
        std::size_t free = 0;
        Order* cur = free_head_;
        while(cur){free++;cur =  cur->pool_next;}
        return capacity_ - free;
    }

};