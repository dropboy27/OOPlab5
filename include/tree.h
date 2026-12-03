#pragma once
#include "criterion.h"
#include "observation.h"
#include "selection.h"
#include <cstddef>
#include <memory>
#include <ostream>

class Tree
{
private:
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_;
    static bool insert_node(std::unique_ptr<Node>& node, const Observation& observation);
    static bool remove_node(std::unique_ptr<Node>& node, const Observation& key);
    static std::size_t node_height(const Node* node);
    static void select_node(const Node* node, const Criterion& criterion, Selection& selection);
    static void print_node(const Node* node, std::ostream& os);
    static void print_reverse_node(const Node* node, std::ostream& os);

public:
    Tree();
    ~Tree();
    Tree(const Tree& other) = delete;
    Tree& operator=(const Tree& other) = delete;
    Tree(Tree&& other) noexcept;
    Tree& operator=(Tree&& other) noexcept;
    bool insert(const Observation& observation);
    bool remove(const Observation& key);
    std::weak_ptr<const Observation> find(const Observation& key) const;
    std::size_t size() const;
    std::size_t height() const;
    Selection select(const Criterion& criterion) const;
    void print(std::ostream& os) const;
    void print_reverse(std::ostream& os) const;
};
