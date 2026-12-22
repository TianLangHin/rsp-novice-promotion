#ifndef LIST_HPP
#define LIST_HPP

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <memory>

namespace rsp {

// Implements a doubly-linked list using C++ smart pointers,
// idiomatically enforcing ownership of all its internal nodes.
template <typename T>
class LinkedList {
private:
    // Each node is represented by a `ListNode`,
    // which is not directly accessible from the outside.
    // Every node owns the pointer to the next
    // while also keeping a non-owning raw pointer to the previous node.
    struct ListNode {
        T item;
        std::unique_ptr<ListNode> next;
        ListNode* prev;
    };

    // The wrapper class also keeps track of the head and tail
    // (`front_` and `back_`), as well as the size of the linked list.
    std::unique_ptr<ListNode> front_ = nullptr;
    ListNode* back_ = nullptr;
    std::size_t size_ = 0;

public:
    // To support idiomatic C++ iteration, a custom iterator struct is also made.
    // Since this is a doubly-linked list, this is a bi-directional iterator.
    struct Iterator {
        // The iterator has a non-owning pointer to the `ListNode` it corresponds to.
        ListNode* ptr;

        using iterator_category = std::bidirectional_iterator_tag;
        using iterator_concept  = std::bidirectional_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = T;

        // Dereferencing retrieves the item owned by the ListNode pointed to.
        T operator*() const {
            return ptr->item;
        }

        // Incrementing the operator is just moving to the next ListNode.
        Iterator& operator++() {
            // `.get()` is always safe since calling it on
            // a nullptr-valued unique_ptr safely returns a nullptr.
            ptr = (ptr->next).get();
            return *this;
        }

        Iterator operator++(int) {
            auto tmp = *this;
            ++*this;
            return tmp;
        }

        // `.prev` is a non-owning pointer, which is already what we need.
        Iterator& operator--() {
            ptr = ptr->prev;
            return *this;
        }

        Iterator operator--(int) {
            auto tmp = *this;
            --*this;
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return this->ptr == other.ptr;
        }
    };

    LinkedList(): front_(nullptr), back_(nullptr), size_(0) {}

    // Support brace initialisation by just pushing elements in the order given.
    LinkedList(std::initializer_list<T> l) {
        for (const T& element : l) {
            push_back(element);
        }
    }

    // Explicit iterative destructor to ensure the default unique_ptr destructors
    // do not recurse all the way downward and cause a stack overflow on large lists.
    ~LinkedList() {
        while (front_ != nullptr) {
            auto tmp = std::move(front_->next);
            front_ = std::move(tmp);
        }
    }

    void push_front(const T& item) {
        if (front_ == nullptr) {
            // Point both the front and back to the new node made if originally empty.
            front_ = std::make_unique<ListNode>(item, nullptr, nullptr);
            back_ = front_.get();
        } else {
            // Otherwise, move the current front node into the `.next` member
            // of the new node and update `.prev` field of the replaced front node
            // to point to the new front being made. The back does not change.
            front_ = std::make_unique<ListNode>(item, std::move(front_), nullptr);
            front_->next->prev = front_.get();
        }
        // In both cases, the new node's creation was successful. The size is incremented.
        ++size_;
    }

    // Polymorphism to help with various use cases, taking inspiration from `std::list`.
    void push_front(T&& item) {
        push_front(static_cast<const T&>(item));
    }

    void push_back(const T& item) {
        if (front_ == nullptr) {
            // If initially empty, the logic is the same as `push_front`.
            front_ = std::make_unique<ListNode>(item, nullptr, nullptr);
            back_ = front_.get();
        } else {
            // In general, the back node now owns the newly-made node.
            // The new node also points to this back node.
            // We finally update our `back_` member to reflect the change.
            back_->next = std::make_unique<ListNode>(item, nullptr, back_);
            back_ = (back_->next).get();
        }
        // In both cases, the size is incremented when the operation is successful.
        ++size_;
    }

    // Polymorphism to help with various use cases, taking inspiration from `std::list`.
    void push_back(T&& item) {
        push_back(static_cast<const T&>(item));
    }

    // Removes all instances that satisfy a predicate.
    template <class Pred>
    void remove_if(Pred pred) {
        // No-op if the list is empty.
        if (front_ == nullptr) {
            return;
        }

        // We can modify the pointer contents of each node without needing to move ownership.
        // Hence, we iterate through them while keeping track using a non-owning pointer.
        ListNode* node = front_.get();
        while (node != nullptr) {
            if (pred(node->item)) {
                // In this case, we know `node` must be removed.

                // Save these to prevent use-after-free.
                ListNode* next_node = node->next.get();
                ListNode* prev_node = node->prev;

                // We update `back_` to be the most recently seen non-removed node.
                // In this case, it is the node previous to the current one.
                back_ = prev_node;

                // If this is not the last node in the list,
                // we connect its `.prev` member to the previous one we have seen as well.
                if (next_node != nullptr) {
                    next_node->prev = prev_node;
                }

                if (prev_node == nullptr) {
                    // If the previous node is `nullptr`, we are deleting the head of the list.
                    // We update `front_` to reflect this and advance `node` for the next iteration.
                    front_ = std::move(node->next);
                    node = front_.get();
                } else {
                    // Otherwise, our currently next node is now the `.next` of the previous node.
                    // At this point, `node` itself is being destructed (overwritten by `std::move`).
                    prev_node->next = std::move(node->next);
                    node = (prev_node->next).get();
                }

                --size_;
            } else {
                // We update `back_` each time since it is unpredictable which node will be the last.
                // By doing this every iteration (and suitably updating it in the item matching case),
                // we guarantee the last non-removed node we consider is pointed to by `back_`.
                back_ = node;
                // The `.get()` returns `nullptr` if the `unique_ptr` contains `nullptr` as well.
                node = (node->next).get();
            }
        }
    }

    // Having implemented the generic predicate version, a single item matching case uses it.
    void remove(const T& item) {
        remove_if([&](auto element) { return element == item; });
    }

    // Polymorphic overload for rvalues.
    void remove(T&& item) {
        remove(static_cast<const T&>(item));
    }

    // Removing only the first occurrence of an item is also a special case using `remove_if`.
    void remove_once(const T& item) {
        bool seen = false;
        remove_if([&](auto element) {
            if (seen) {
                return false;
            }
            if (element == item) {
                if (!seen) {
                    seen = true;
                }
                return true;
            }
            return false;
        });
    }

    // Polymorphic overload for rvalues.
    void remove_once(T&& item) {
        remove_once(static_cast<const T&>(item));
    }

    bool contains(T item) {
        if (front_ == nullptr) {
            return false;
        }
        ListNode* node = front_.get();
        while (node->item != item && node->next != nullptr) {
            node = node->next.get();
        }
        // We stop the loop if we found the item or we run out of nodes.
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
            // When `next` is nullptr, this still works.
            front_->prev = next.get();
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
