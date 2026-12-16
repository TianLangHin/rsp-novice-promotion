#ifndef LIST_HPP
#define LIST_HPP

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <memory>

namespace rsp {

template <typename T>
class LinkedList {
private:
    struct ListNode {
        T item;
        std::unique_ptr<ListNode> next;
        ListNode* prev;
    };

    std::unique_ptr<ListNode> front_ = nullptr;
    ListNode* back_ = nullptr;
    std::size_t size_ = 0;

public:
    struct Iterator {
        ListNode* ptr;

        using iterator_category = std::bidirectional_iterator_tag;
        using iterator_concept  = std::bidirectional_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = T;

        T operator*() const {
            return ptr->item;
        }

        Iterator& operator++() {
            ptr = (ptr->next).get();
            return *this;
        }

        Iterator operator++(T) {
            auto tmp = *this;
            ++*this;
            return tmp;
        }

        Iterator& operator--() {
            ptr = ptr->prev;
            return *this;
        }

        Iterator operator--(T) {
            auto tmp = *this;
            --*this;
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return this->ptr == other.ptr;
        }
    };

    LinkedList(): front_(nullptr), back_(nullptr), size_(0) {}

    LinkedList(std::initializer_list<T> l) {
        for (const T element : l) {
            push_back(element);
        }
    }

    void push_front(const T& item) {
        if (front_ == nullptr) {
            front_ = std::make_unique<ListNode>(item, nullptr, nullptr);
            back_ = front_.get();
        } else {
            front_ = std::make_unique<ListNode>(item, std::move(front_), nullptr);
            front_->next->prev = front_.get();
        }
        ++size_;
    }

    void push_front(T&& item) {
        push_front(static_cast<const T&>(item));
    }

    void push_back(const T& item) {
        if (front_ == nullptr) {
            front_ = std::make_unique<ListNode>(item, nullptr, nullptr);
            back_ = front_.get();
        } else {
            back_->next = std::make_unique<ListNode>(item, nullptr, back_);
            back_ = (back_->next).get();
        }
        ++size_;
    }

    void push_back(T&& item) {
        push_back(static_cast<const T&>(item));
    }

    void remove(const T& item) {
        if (front_ == nullptr) {
            return;
        }

        ListNode* node = front_.get();
        while (node != nullptr) {
            if (node->item == item) {
                // Save these to prevent use-after-free.
                ListNode* next_node = node->next.get();
                ListNode* prev_node = node->prev;

                if (next_node != nullptr) {
                    next_node->prev = node->prev;
                    back_ = prev_node;
                }
                if (prev_node == nullptr) {
                    front_ = std::move(node->next);
                    node = front_.get();
                } else {
                    prev_node->next = std::move(node->next);
                    node = prev_node->next == nullptr ? nullptr : (prev_node->next).get();
                }
                --size_;
            } else {
                back_ = node;
                node = node->next == nullptr ? nullptr : (node->next).get();
            }
        }
    }

    void remove(T&& item) {
        remove(static_cast<const T&>(item));
    }

    template <class Pred>
    void remove_if(Pred pred) {
        if (front_ == nullptr) {
            return;
        }

        ListNode* node = front_.get();
        while (node != nullptr) {
            if (pred(node->item)) {
                // Save these to prevent use-after-free.
                ListNode* next_node = node->next.get();
                ListNode* prev_node = node->prev;

                if (next_node != nullptr) {
                    next_node->prev = node->prev;
                    back_ = prev_node;
                }
                if (prev_node == nullptr) {
                    front_ = std::move(node->next);
                    node = front_.get();
                } else {
                    prev_node->next = std::move(node->next);
                    node = prev_node->next == nullptr ? nullptr : (prev_node->next).get();
                }
                --size_;
            } else {
                back_ = node;
                node = node->next == nullptr ? nullptr : (node->next).get();
            }
        }
    }

    bool contains(T item) {
        if (front_ == nullptr) {
            return false;
        }
        ListNode* node = front_.get();
        while (node->item != item && node->next != nullptr) {
            node = node->next.get();
        }
        return node->item == item;
    }

    void reverse() {
        // No-op if empty.
        if (front_ == nullptr) {
            return;
        }
        back_ = front_.get();
        // Keep track of the previous (which will become the next).
        std::unique_ptr<ListNode> prev = nullptr;
        while (front_ != nullptr) {
            // Move ownership of `next` out to prepare for updates and the next iteration.
            std::unique_ptr<ListNode> next = std::move(front_->next);
            // Update `.next` of the current `front_` node.
            front_->next = std::move(prev);
            // Update `.prev` of the current `front_` node.
            front_->prev = next == nullptr ? nullptr : next.get();
            // Advance to the next iteration.
            prev = std::move(front_);
            front_ = std::move(next);
        }
        // `front_` points to a nullptr at the end, so we move back (to the first valid value).
        front_ = std::move(prev);
    }

    T& front() {
        return front_->item;
    }

    T& back() {
        return back_->item;
    }

    std::size_t size() {
        return size_;
    }

    Iterator begin() {
        return Iterator(front_.get());
    }

    // Does not support `std::prev`.
    Iterator end() {
        return Iterator(nullptr);
    }

    // Supports reverse iteration, but only via `--` instead of `++`.
    Iterator rbegin() {
        return Iterator(back_);
    }

    // Does not support `std::prev`.
    Iterator rend() {
        return Iterator(nullptr);
    }
};

}

#endif
