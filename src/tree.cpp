#include "tree.h"
#include <utility>

struct Tree::Node
{
    std::shared_ptr<Observation> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    Node(const Observation& observation) : data{std::make_shared<Observation>(observation)} {}
};

Tree::Tree() : root_{nullptr}, size_{0} {}

Tree::~Tree() = default;

Tree::Tree(Tree&& other) noexcept : root_{std::move(other.root_)}, size_{other.size_}
{
    other.size_ = 0;
}
Tree& Tree::operator=(Tree&& other) noexcept
{
    if (this != &other)
    {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}
bool Tree::insert_node(std::unique_ptr<Node>& node, const Observation& observation)
{
    if (node == nullptr)
    {
        node = std::make_unique<Node>(observation);
        return true;
    }

    if (observation < *node->data)
    {
        return insert_node(node->left, observation);
    }

    if (*node->data < observation)
    {
        return insert_node(node->right, observation);
    }
    return false;
}

bool Tree::insert(const Observation& observation)
{
    if (insert_node(root_, observation))
    {
        size_++;
        return true;
    }

    return false;
}

std::weak_ptr<const Observation> Tree::find(const Observation& key) const
{
    const Node* node = root_.get();

    while (node != nullptr)
    {
        if (key < *node->data)
        {
            node = node->left.get();
        }
        else if (*node->data < key)
        {
            node = node->right.get();
        }
        else
        {
            return node->data;
        }
    }

    return {};
}

bool Tree::remove_node(std::unique_ptr<Node>& node, const Observation& key)
{
    if (node == nullptr)
    {
        return false;
    }

    if (key < *node->data)
    {
        return remove_node(node->left, key);
    }

    if (*node->data < key)
    {
        return remove_node(node->right, key);
    }

    if (node->left == nullptr)
    {
        std::unique_ptr<Node> old = std::move(node);
        node = std::move(old->right);
    }
    else if (node->right == nullptr)
    {
        std::unique_ptr<Node> old = std::move(node);
        node = std::move(old->left);
    }
    else
    {
        std::unique_ptr<Node>* successor = &node->right;

        while ((*successor)->left != nullptr)
        {
            successor = &(*successor)->left;
        }

        node->data = std::move((*successor)->data);
        std::unique_ptr<Node> old = std::move(*successor);
        *successor = std::move(old->right);
    }

    return true;
}

bool Tree::remove(const Observation& key)
{
    if (remove_node(root_, key))
    {
        size_--;
        return true;
    }

    return false;
}

std::size_t Tree::size() const
{
    return size_;
}

std::size_t Tree::node_height(const Node* node)
{
    if (node == nullptr)
    {
        return 0;
    }

    std::size_t left_height = node_height(node->left.get());
    std::size_t right_height = node_height(node->right.get());

    if (left_height > right_height)
    {
        return left_height + 1;
    }

    return right_height + 1;
}

std::size_t Tree::height() const
{
    return node_height(root_.get());
}

void Tree::select_node(const Node* node, const Criterion& criterion, Selection& selection)
{
    if (node == nullptr)
    {
        return;
    }

    select_node(node->left.get(), criterion, selection);

    if (criterion.matches(*node->data))
    {
        selection.add(node->data);
    }

    select_node(node->right.get(), criterion, selection);
}

Selection Tree::select(const Criterion& criterion) const
{
    Selection selection;
    select_node(root_.get(), criterion, selection);
    return selection;
}

void Tree::print_node(const Node* node, std::ostream& os)
{
    if (node == nullptr)
    {
        return;
    }

    print_node(node->left.get(), os);
    os << *node->data << '\n';
    print_node(node->right.get(), os);
}

void Tree::print(std::ostream& os) const
{
    print_node(root_.get(), os);
}

void Tree::print_reverse_node(const Node* node, std::ostream& os)
{
    if (node == nullptr)
    {
        return;
    }

    print_reverse_node(node->right.get(), os);
    os << *node->data << '\n';
    print_reverse_node(node->left.get(), os);
}

void Tree::print_reverse(std::ostream& os) const
{
    print_reverse_node(root_.get(), os);
}
