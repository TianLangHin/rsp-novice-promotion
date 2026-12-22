#ifndef BST_RB_HPP
#define BST_RB_HPP

#include <cstddef>
#include <iterator>
#include <memory>

namespace rsp {

template <typename T>
class RedBlackTree {
private:
    struct Node {
        T item;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        Node* parent;

        // Convention: true if black, false if red.
        bool black;
    };

    std::unique_ptr<Node> root;
    std::size_t size_;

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

    // The `nullptr` value is used rather than an explicit sentinel,
    // so every time we attempt to edit or reference a colour, we use
    // these two helper methods to prevent nullptr dereferencing.

    bool is_black(Node* node) {
        return node == nullptr || node->black;
    }

    void set_black(Node* node, bool colour) {
        if (node != nullptr) {
            node->black = colour;
        }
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

    void print() {
        std::cout << "-------------------------------------------------\n";
        print(root.get(), 0);
        std::cout << "-------------------------------------------------\n";
    }

    void print(Node* node, int indent) {
        if (node == nullptr) {
            return;
        }
        print(node->left.get(), indent + 2);
        for (int i = 0; i < indent; ++i) {
            std::cout << ' ';
        }
        std::cout << node->item << '[' << (node->black ? 'B' : 'R') << ']' << '\n';
        print(node->right.get(), indent + 2);
    }

    bool check_red_black(Node* node) {
        return is_black(node) || (!is_black(node) && is_black(node->left.get()) && is_black(node->right.get()));
    }

    bool check_red_black() {
        bool check = true;
        Node* node = minimum_node();
        while (node != nullptr) {
            check = check && check_red_black(node);
            node = successor_node(node);
        }
        return check;
    }

    int black_height(Node* node) {
        int height = 0;
        while (node != nullptr) {
            if (is_black(node)) {
                ++height;
            }
            node = node->parent;
        }
        return height;
    }

    bool check_black_height() {
        int h = -1;
        bool check = true;
        Node* node = minimum_node();
        while (node != nullptr) {
            // Only check for leaf nodes.
            if (node->left == nullptr && node->right == nullptr) {
                if (h == -1) {
                    h = black_height(node);
                } else {
                    check = check && (h == black_height(node));
                }
            }
            node = successor_node(node);
        }
        return check;
    }

    bool invariant() {
        return check_red_black() && check_black_height();
    }

    RedBlackTree(): root(nullptr), size_(0) {}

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
        // The new node is always inserted as a red node.
        // If we always insert black nodes, the red-black properties no longer help
        // since trivially every node will be black, making it degrade to a regular BST.
        transplant = std::make_unique<Node>(item, nullptr, nullptr, parent, false);

        // Re-balance nodes by re-colouring to maintain red-black invariants.
        insert_rebalance(transplant.get());
    }

    void insert(T&& item) {
        return insert(static_cast<const T&>(item));
    }

private:
    void insert_rebalance(Node* node) {
        // Loop to eliminate red-red and black height violations.
        Node* parent = node->parent;
        // Always terminates since the parent of the root is nil (black).
        while (!is_black(parent)) {
            // Keep track of the sibling of the parent node.
            bool parent_on_left = parent == parent->parent->left.get();
            Node* parent_sibling = parent_on_left
                ? parent->parent->right.get()
                : parent->parent->left.get();

            if (!is_black(parent_sibling)) {
                // If both nodes at the parent's level are red, we colour both black
                // and turn their common parent black (which was initially red, since
                // red nodes can only have black children). We move up two steps since
                // that may have moved the red-red violation upwards.
                set_black(parent, true);
                set_black(parent_sibling, true);
                set_black(parent->parent, false);
                node = parent->parent;
            } else {
                // Otherwise, we rotate to keep black-height correct and resolve red-red violations.
                // First set of possible rotations happen to make red-red line up along a far edge.
                // The next rotation pulls this violation over while colouring the new root black,
                // maintaining equality of the black height of all subtrees.
                // Once this case executes, `node->parent` is black and the loop terminates.
                if (parent_on_left) {
                    if (node == node->parent->right.get()) {
                        node = node->parent;
                        left_rotate(node);
                    }
                    set_black(node->parent, true);
                    set_black(node->parent->parent, false);
                    right_rotate(node->parent->parent);
                } else {
                    if (node == node->parent->left.get()) {
                        node = node->parent;
                        right_rotate(node);
                    }
                    set_black(node->parent, true);
                    set_black(node->parent->parent, false);
                    left_rotate(node->parent->parent);
                }
            }
            parent = node->parent;
        }
        // The loop could end only at the root, in which case we can just colour it black,
        // maintaining the red-black tree property. This is always allowable since there is
        // no restriction on the children of black nodes (only red ones).
        set_black(root.get(), true);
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

        // We keep track of the parent node for later updating and the `transplant`
        // lvalue for fixing empty spots in the tree structure upon deletion.
        Node* parent = target->parent;
        std::unique_ptr<Node>& transplant = parent == nullptr
            ? root
            : parent->left.get() == target ? parent->left : parent->right;

        // We track the node where a removal happens (either the target or its successor),
        // as well as its parent since violations could start happening from there.
        // We also track if the removed node is black. If it is, we will need to rebalance.
        Node* node_to_fix = nullptr;
        Node* node_fix_parent = nullptr;
        bool original_is_black = is_black(target);

        if (target->left == nullptr && target->right == nullptr) {
            // Leaf node deletion: move out and destruct the target node.
            transplant = nullptr;

            node_to_fix = nullptr;
            node_fix_parent = parent;

        } else if (target->left != nullptr && target->right == nullptr) {
            // One child node (no right child): splice the left child to replace the target.
            target->left->parent = parent;
            transplant = std::move(target->left);

            node_to_fix = transplant.get();
            node_fix_parent = transplant->parent;

        } else if (target->left == nullptr && target->right != nullptr) {
            // One child node (no left child): splice the right child to replace the target.
            target->right->parent = parent;
            transplant = std::move(target->right);

            node_to_fix = transplant.get();
            node_fix_parent = transplant->parent;

        } else {
            // Two child nodes: The successor node is spliced out to replace the target.
            // The successor never has a left child.
            Node* successor_ptr = successor_node(target);

            // Keep `target_is_black` to overwrite the node spliced in to replace the target.
            bool target_is_black = original_is_black;

            // For rebalancing, we now are concerned with the colour of the successor node.
            original_is_black = is_black(successor_ptr);

            if (successor_ptr == target->right.get()) {
                // The successor node is spliced upwards, and no colours are changed.
                // This means the successor node (replacing `target`) may be the source of invariant violation.
                node_to_fix = successor_ptr->right.get();
                node_fix_parent = successor_ptr;

                // We will attach our left subtree of `target` as the left subtree of the successor.
                target->right->left = std::move(target->left);
                target->right->left->parent = target->right.get();

                // Next, we attach the successor to the correct child of `upper`, replacing `target`.
                transplant = std::move(target->right);
                transplant->parent = parent;
            } else {
                // Here, the successor's right subtree is attached to the successor's previous parent,
                // which is now the first potential source of invariant violation.
                node_to_fix = successor_ptr->right.get();
                node_fix_parent = successor_ptr->parent;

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
                successor_parent->left = std::move(successor_right);

                // Move the successor node up to replace the removed node, updating parent.
                transplant = std::move(successor);
                transplant->parent = parent;

                // Re-attach the two subtrees. (subtrees are not nullptr.)
                transplant->left = std::move(target_left);
                transplant->left->parent = transplant.get();

                transplant->right = std::move(target_right);
                transplant->right->parent = transplant.get();
            }

            // Restore the original colour of the node in the location we spliced into.
            set_black(transplant.get(), target_is_black);
        }

        // If we had spliced out a black node from the tree structure,
        // we will need to rebalance since the black-height invariant may have been violated.
        if (original_is_black) {
            remove_rebalance(node_to_fix, node_fix_parent);
        }
    }

    void remove(T&& item) {
        return remove(static_cast<const T&>(item));
    }

private:
    void remove_rebalance(Node* node, Node* parent) {
        // The premise is that we have removed a black node from the tree,
        // meaning that there is a path that has a "debt" of one black node.
        // We aim to either move this debt up (at the root, it gets resolved),
        // or merge it with a red node to "pay" it, all while maintaining the other invariants.

        // We remain unable to resolve our "debt" while the node is not the root,
        // or while the problematic node is black.
        while (node != root.get() && is_black(node)) {
            bool node_on_left = node == parent->left.get();
            Node* sibling = node_on_left ? parent->right.get() : parent->left.get();

            if (!is_black(sibling)) {
                // Case 1 (sibling is red). We know the parent must be black as a result.
                // We transform this into one of Case 2, Case 3, or Case 4, by rotating
                // this subtree's root towards the violating node such that its sibling is black.
                set_black(sibling, true);
                set_black(parent, false);
                if (node_on_left) {
                    left_rotate(parent);
                } else {
                    right_rotate(parent);
                }
                // Update the sibling pointer since we have rotated the violating subtree downwards.
                sibling = node_on_left ? parent->right.get() : parent->left.get();
            }

            // `sibling` is never nullptr since we assume it was a valid red-black tree before this.
            // Prior to deletion, the black-height of the path with `node` must be >= 2 (ignoring nullptrs)
            // (one from the removed target, one from the current violating `node`),
            // which means there cannot be just one black node in the `sibling` subtree.
            if (is_black(sibling->left.get()) && is_black(sibling->right.get())) {
                // Case 2 (sibling is black, both its children are black).
                set_black(sibling, false);
                // We lighten the black-height of the sibling subtree,
                // and move the "debt" upwards to the parent to try and resolve in the next iteration.
                node = parent;
                parent = node->parent;
            } else {
                // Here, at least one of the children of the sibling is red,
                // allowing us to resolve the debt at this iteration.
                Node* far_child = node_on_left ? sibling->right.get() : sibling->left.get();
                Node* near_child = node_on_left ? sibling->left.get() : sibling->right.get();

                if (is_black(far_child)) {
                    // Case 3 (far child of sibling is black).
                    // Rotating towards the violating node does not guarantee evening out the black-height.
                    // Instead, we rotate outwards to form a Case 4 where the far child is red.
                    set_black(sibling, false);
                    set_black(near_child, true);
                    if (node_on_left) {
                        right_rotate(sibling);
                    } else {
                        left_rotate(sibling);
                    }
                    sibling = node_on_left ? parent->right.get() : parent->left.get();
                }

                // Case 4 (far child of sibling is red).
                // Rotating towards the violating node makes it so we can paint one extra node black,
                // resolving the debt at this iteration.
                set_black(sibling, is_black(parent));
                set_black(parent, true);
                set_black(node_on_left ? sibling->right.get() : sibling->left.get(), true);
                if (node_on_left) {
                    left_rotate(parent);
                } else {
                    right_rotate(parent);
                }

                // We force the loop to terminate by setting `node` to point to the root.
                node = root.get();
            }
        }
        // Either the root is red, or the node is already black.
        // In both cases, we can paint `node` to restore all required invariants.
        set_black(node, true);
    }

    void left_rotate(Node* target) {
        // A left rotation cannot happen if there is no right child.
        if (target == nullptr || target->right == nullptr) {
            return;
        }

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
