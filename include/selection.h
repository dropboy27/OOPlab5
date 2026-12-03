#pragma once
#include "observation.h"
#include <cstddef>
#include <memory>
#include <ostream>

class Selection
{
private:
    std::unique_ptr<std::weak_ptr<const Observation>[]> data_;
    std::size_t size_;
    std::size_t capacity_;

public:
    Selection();
    ~Selection() = default;
    Selection(const Selection& other);
    Selection& operator=(const Selection& other);
    Selection(Selection&& other) noexcept;
    Selection& operator=(Selection&& other) noexcept;
    void swap(Selection& other) noexcept;
    void add(const std::weak_ptr<const Observation>& observation);
    std::weak_ptr<const Observation> get(std::size_t index) const;
    std::size_t size() const;
    std::size_t capacity() const;
    bool empty() const;
};

std::ostream& operator<<(std::ostream& os, const Selection& selection);
