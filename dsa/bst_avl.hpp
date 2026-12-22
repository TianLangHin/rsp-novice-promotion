#ifndef BST_AVL_HPP
#define BST_AVL_HPP

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>

namespace rsp {

template <typename T>
class AVLTree {
private:
    struct Node {
        T item;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        Node* parent;

        // Convention: +ve if right-heavy, -ve if left-heavy.
        int balance_factor;
    };

    std::unique_ptr<Node> root;
    std::size_t size_;

    // Returns a pointer to the node containing `item`
    // or `nullptr` if the item doesn't exist.
    Node* search_node(const T& item) {
        Node* node = root.get();
        while (node != nullptr && node->item != item) {
            if (item < node->item) {
                node = node->left.get();
            } else {
                node = node->right.get();
            }
        }
        return node;
    }

    Node* minimum_node() {
        Node* node = root.get();
        if (node == nullptr) {
            return nullptr;
        }
        while (node->left != nullptr) {
            node = node->left.get();
        }
        return node;
    }

    Node* maximum_node() {
        Node* node = root.get();
        if (node == nullptr) {
            return nullptr;
        }
        while (node->right != nullptr) {
            node = node->right.get();
        }
        return node;
    }

    static Node* predecessor_node(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }
        if (node->left != nullptr) {
            node = node->left.get();
            while (node->right != nullptr) {
                node = node->right.get();
            }
            return node;
        }
        Node* parent = node->parent;
        while (parent != nullptr && node == parent->left.get()) {
            node = parent;
            parent = node->parent;
        }
        return parent;
    }

    static Node* successor_node(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }
        if (node->right != nullptr) {
            node = node->right.get();
            while (node->left != nullptr) {
                node = node->left.get();
            }
            return node;
        }
        Node* parent = node->parent;
        while (parent != nullptr && node == parent->right.get()) {
            node = parent;
            parent = node->parent;
        }
        return parent;
    }

public:
    struct Iterator {
        Node* ptr;

        using iterator_category = std::bidirectional_iterator_tag;
        using iterator_concept  = std::bidirectional_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = T;

        T operator*() const {
            return ptr->item;
        }

        Iterator& operator++() {
            ptr = successor_node(ptr);
            return *this;
        }

        Iterator operator++(int) {
            auto tmp = *this;
            ++*this;
            return tmp;
        }

        Iterator& operator--() {
            ptr = predecessor_node(ptr);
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

    Iterator begin() {
        return Iterator(minimum_node());
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    Iterator rbegin() {
        return Iterator(maximum_node());
    }

    Iterator rend() {
        return Iterator(nullptr);
    }

    std::size_t size() {
        return size_;
    }

    AVLTree(): root(nullptr), size_(0) {}

    AVLTree(std::initializer_list<T> l): root(nullptr), size_(0) {
        for (const T& element : l) {
            insert(element);
        }
    }

    bool check_invariant() {
        return height_if_valid(root.get()) != -1;
    }

    int height_if_valid(Node* node) {
        if (node == nullptr) {
            return 0;
        }

        int height_left = height_if_valid(node->left.get());
        if (height_left == -1) {
            return -1;
        }

        int height_right = height_if_valid(node->right.get());
        if (height_right == -1) {
            return -1;
        }

        bool correct_bf = node->balance_factor == height_right - height_left;
        bool balanced = std::abs(node->balance_factor) <= 1;

        if (!correct_bf || !balanced) {
            return -1;
        }

        return 1 + std::max(height_left, height_right);
    }

    bool contains(const T& item) {
        return search_node(item) != nullptr;
    }

    bool contains(T&& item) {
        return contains(static_cast<const T&>(item));
    }

    void insert(const T& item) {
        // Do not allow duplicate keys in the tree.
        if (contains(item)) {
            return;
        }

        // If a new key is inserted, the size is incremented.
        ++size_;

        // Find the place to attach the new node, keeping track of the parent and
        // whether it is attached as a left or right child.
        Node* parent = nullptr;
        Node* node = root.get();
        bool is_left_child = true;
        while (node != nullptr) {
            parent = node;

            is_left_child = item < node->item;
            if (is_left_child) {
                node = node->left.get();
            } else {
                node = node->right.get();
            }
        }

        // Transplant new node to the suitable location.
        std::unique_ptr<Node>& transplant = parent == nullptr
            ? root
            : is_left_child ? parent->left : parent->right;
        transplant = std::make_unique<Node>(item, nullptr, nullptr, parent, 0);

        // Re-balance nodes, upwards from the parent of the transplanted node with
        // starting information about whether we are approaching from the left or right child.
        insert_rebalance(transplant->parent, is_left_child);
    }

    void insert(T&& item) {
        return insert(static_cast<const T&>(item));
    }

private:
    void insert_rebalance(Node* node, bool is_left_child) {
        // Insertion always changes the immediate parent's balance factor hence initialising with true.
        bool causes_imbalance = true;

        // The loop updates balance factors and terminates after at most one set of rotations.
        while (node != nullptr && causes_imbalance) {
            // We update the balance factor depending on if we are making
            // the left child or right child of `parent` heavier in this insertion.
            if (is_left_child) {
                --node->balance_factor;
            } else {
                ++node->balance_factor;
            }

            // Imbalance only propagates beyond this iteration if the balance factor updates to +1 or -1.
            // If 0, it is perfectly balanced (hence we stop).
            // If +2 or -2, it will be adjusted in this iteration, bringing it back to 0.
            causes_imbalance = std::abs(node->balance_factor) == 1;

            if (node->balance_factor == -2) {
                // Left-heavy insertion.
                if (node->left->balance_factor > 0) {
                    // LR case: the right subtree of the left child is heavier,
                    // so we rotate left first to allow the excess node to move over.
                    left_rotate(node->left.get());
                }
                // LL case: left subtree insertion in left child.
                // Rotate right to bring a one-node excess from the left to the right.
                right_rotate(node);
            } else if (node->balance_factor == 2) {
                // Right-heavy insertion.
                if (node->right->balance_factor < 0) {
                    // RL case: the left subtree of the right child is heavier,
                    // so we rotate right first to allow the excess node to move over.
                    right_rotate(node->right.get());
                }
                // RR case: right subtree insertion in right child.
                // Rotate left to bring a one-node excess from the right to the left.
                left_rotate(node);
            }

            // Update to know which child we are approaching from.
            is_left_child = node->parent == nullptr || node == node->parent->left.get();
            node = node->parent;
        }
    }

public:
    void remove(const T& item) {
        // First find the node matching the searched key.
        Node* target = search_node(item);

        // If it does not exist, this is a no-op.
        if (target == nullptr) {
            return;
        }

        // If the key does get removed, the size gets decremented.
        --size_;

        // We keep track of the parent node for later updating when needed
        // and also keep the `transplant` lvalue for replacing empty spots.
        Node* parent = target->parent;
        std::unique_ptr<Node>& transplant = parent == nullptr
            ? root
            : parent->left.get() == target ? parent->left : parent->right;

        // Either the target node or its successor gets removed from the tree structure.
        // We track the relevant ancestor and which direction we approach from.
        Node* node_to_balance = parent;
        // The `parent == nullptr` checks just ensure that we do not dereference a nullptr.
        // The value of `is_left_child` does not matter if `parent == nullptr` is true.
        bool is_left_child = parent == nullptr || target == parent->left.get();

        if (target->left == nullptr && target->right == nullptr) {
            // Leaf node deletion: move out and destruct the target node.
            transplant = nullptr;

        } else if (target->left != nullptr && target->right == nullptr) {
            // One child node (no right child): splice the left child to replace the target.
            target->left->parent = parent;
            transplant = std::move(target->left);

        } else if (target->left == nullptr && target->right != nullptr) {
            // One child node (no left child): splice the right child to replace the target.
            target->right->parent = parent;
            transplant = std::move(target->right);

        } else {
            // Two child nodes: The successor node is spliced out to replace the target.
            // The successor never has a left child.
            Node* successor_ptr = successor_node(target);

            // Balance factor of the to-be-replaced node to maintain tree structure.
            int target_bf = target->balance_factor;

            if (successor_ptr == target->right.get()) {
                // If the sucessor is the immediate right child of the target,
                // we just splice in the right subtree of the successor
                // and the potentially unbalanced node is approached from the right.
                is_left_child = false;

                // We will attach the left subtree of `target` as the left subtree of the successor.
                std::unique_ptr<Node> target_left = std::move(target->left);
                std::unique_ptr<Node> successor = std::move(target->right);

                successor->left = std::move(target_left);
                successor->left->parent = successor.get();
                successor->parent = parent;

                // We will also copy the correct auxiliary data into the replacement node.
                successor->balance_factor = target_bf;

                // Next, we attach the successor to the correct child of `transplant`, replacing `target`.
                transplant = std::move(successor);
                transplant->parent = parent;

                // The rebalancing should happen from the successor node,
                // since it may now be unbalanced after we give it the left subtree of the deleted node.
                node_to_balance = successor_ptr;

            } else {
                // Otherwise, we are on the left path closest to the right of the target node,
                // meaning we are approaching our parent from the left.
                is_left_child = true;

                // `successor_parent` is not nullptr because that would mean successor is the root,
                // but that is only possible if there are less than two child nodes of target.
                Node* successor_parent = successor_ptr->parent;

                // Here, `target` is the node to be removed.
                // `target_left` and `target_right` are the children of `target`,
                // `successor` is the owning pointer to the node replacing `target` in the tree structure,
                // and `successor_right` is the right child we will put in the place of `successor`.
                std::unique_ptr<Node> target_left = std::move(target->left);
                std::unique_ptr<Node> target_right = std::move(target->right);
                std::unique_ptr<Node> successor = std::move(successor_parent->left);
                std::unique_ptr<Node> successor_right = std::move(successor->right);

                // Right subtree of the successor is attached as the left subtree of the successor's parent.
                // It is the only pointer of the above four that could potentially be nullptr.
                if (successor_right != nullptr) {
                    successor_right->parent = successor_parent;
                }
                // The `successor` node here must always be the left child of its parent,
                // hence that is where we move `successor_right` back into.
                successor_parent->left = std::move(successor_right);

                // Move the successor node up to replace the removed node, updating parent and balance factor.
                transplant = std::move(successor);
                transplant->parent = parent;
                transplant->balance_factor = target_bf;

                // Re-attach the two subtrees. (subtrees are not nullptr.)
                transplant->left = std::move(target_left);
                transplant->left->parent = transplant.get();

                transplant->right = std::move(target_right);
                transplant->right->parent = transplant.get();

                // The source of potential imbalance is now the parent of the successor node
                // (before we transplanted it to replace `target`).
                node_to_balance = successor_parent;
            }
        }

        remove_rebalance(node_to_balance, is_left_child);
    }

    void remove(T&& item) {
        return remove(static_cast<const T&>(item));
    }

private:
    void remove_rebalance(Node* node, bool is_left_child) {
        // The parent of the node being removed is always imbalanced by the removal.
        bool causes_shrink = true;
        while (node != nullptr && causes_shrink) {
            // Opposite logic of insertion: A removal from the left makes a node right-heavy,
            // while a removal from the right makes a node left-heavy.
            if (is_left_child) {
                ++node->balance_factor;
            } else {
                --node->balance_factor;
            }

            if (node->balance_factor == -2) {
                // If the node is now left-heavy, we adjust the weight to the right.
                if (node->left->balance_factor > 0) {
                    // LR case (falls through to the right rotation of LL).
                    left_rotate(node->left.get());
                }
                // LL case.
                right_rotate(node);
                // Re-point the `node` pointer since the rotation moves it one step down.
                node = node->parent;
            } else if (node->balance_factor == 2) {
                // If the node is now right-heavy, we adjust the weight to the left.
                if (node->right->balance_factor < 0) {
                    // RL case (falls through to the left rotation of RR).
                    right_rotate(node->right.get());
                }
                // RR case.
                left_rotate(node);
                // Re-point the `node` pointer since the rotation moves it one step down.
                node = node->parent;
            }

            // The balance factor hits zero under two conditions:
            // - No rotations: This means a node is removed from the taller subtree, shrinking overall height.
            // - Rotations: This is a correction from -2 or +2, which also shrinks overall height.
            causes_shrink = node->balance_factor == 0;

            // We move up the tree, and keep track of whether we are entering as a left or right child.
            is_left_child = node->parent == nullptr || node == node->parent->left.get();
            node = node->parent;
        }
    }

    void left_rotate(Node* target) {
        // A left rotation cannot happen if there is no right child.
        if (target == nullptr || target->right == nullptr) {
            return;
        }

        // The new balance factors can be re-calculated purely from the old ones.
        target->balance_factor += -1 - std::max(0, target->right->balance_factor);
        target->right->balance_factor += -1 + std::min(0, target->balance_factor);

        Node* parent = target->parent;
        std::unique_ptr<Node>& node = parent == nullptr
            ? root
            : parent->left.get() == target ? parent->left : parent->right;

        // The "between" node is the subtree that gets passed from the pivot to the target.
        std::unique_ptr<Node> between = std::move(target->right->left);
        // The pivot node (to be moved up as the root) is the right child.
        std::unique_ptr<Node> pivot = std::move(target->right);

        // Move the initial root down as the left child of the pivot.
        pivot->left = std::move(node);
        pivot->left->parent = pivot.get();

        // Pass the subtree over to the node being rotated downwards
        // (and connect the parent pointer if it's not an empty node).
        pivot->left->right = std::move(between);
        if (pivot->left->right != nullptr) {
            pivot->left->right->parent = pivot->left.get();
        }

        // Finally, we attach the pivot as the new root of the subtree.
        // This changes the tree structure, but pointers to `target` still point there.
        pivot->parent = parent;
        node = std::move(pivot);
    }

    void right_rotate(Node* target) {
        // A right rotation cannot happen if there is no left child.
        if (target == nullptr || target->left == nullptr) {
            return;
        }

        // The new balance factors can be re-calculated purely from the old ones.
        target->balance_factor += 1 - std::min(0, target->left->balance_factor);
        target->left->balance_factor += 1 + std::max(0, target->balance_factor);

        Node* parent = target->parent;
        std::unique_ptr<Node>& node = parent == nullptr
            ? root
            : parent->left.get() == target ? parent->left : parent->right;

        // The "between" node is the subtree that gets passed from the pivot to the target.
        std::unique_ptr<Node> between = std::move(target->left->right);
        // The pivot node (to be moved up as the root) is the left child.
        std::unique_ptr<Node> pivot = std::move(target->left);

        // Move the initial root down as the right child of the pivot.
        pivot->right = std::move(node);
        pivot->right->parent = pivot.get();

        // Pass the subtree over to the node being rotated downwards
        // (and connect the parent pointer if it's not an empty node).
        pivot->right->left = std::move(between);
        if (pivot->right->left != nullptr) {
            pivot->right->left->parent = pivot->right.get();
        }

        // Finally, we attach the pivot as the new root of the subtree.
        // This changes the tree structure, but pointers to `target` still point there.
        pivot->parent = parent;
        node = std::move(pivot);
    }
};

}

#endif
