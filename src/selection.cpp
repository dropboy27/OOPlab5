#include "selection.h"
#include <utility>

Selection::Selection() : data_{nullptr}, size_{0}, capacity_{0} {}

Selection::Selection(const Selection& other) : data_{nullptr}, size_{other.size_}, capacity_{other.capacity_}
{
    if (capacity_ > 0)
    {
        data_ = std::make_unique<std::weak_ptr<const Observation>[]>(capacity_);
    }

    for (std::size_t i = 0; i < size_; i++)
    {
        data_[i] = other.data_[i];
    }
}

Selection& Selection::operator=(const Selection& other)
{
    if (this != &other)
    {
        Selection temp(other);
        swap(temp);
    }

    return *this;
}

Selection::Selection(Selection&& other) noexcept : data_{std::move(other.data_)}, size_{other.size_}, capacity_{other.capacity_}
{
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection& Selection::operator=(Selection&& other) noexcept
{
    if (this != &other)
    {
        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    return *this;
}

void Selection::swap(Selection& other) noexcept
{
    data_.swap(other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void Selection::add(const std::weak_ptr<const Observation>& observation)
{
    if (size_ == capacity_)
    {
        std::size_t new_capacity;

        if (capacity_ == 0)
        {
            new_capacity = 1;
        }
        else
        {
            new_capacity = capacity_ * 2;
        }

        std::unique_ptr<std::weak_ptr<const Observation>[]> new_data = std::make_unique<std::weak_ptr<const Observation>[]>(new_capacity);

        for (std::size_t i = 0; i < size_; i++)
        {
            new_data[i] = std::move(data_[i]);
        }

        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }

    data_[size_] = observation;
    size_++;
}

std::weak_ptr<const Observation> Selection::get(std::size_t index) const
{
    if (index >= size_)
    {
        return {};
    }

    return data_[index];
}

std::size_t Selection::size() const
{
    return size_;
}

std::size_t Selection::capacity() const
{
    return capacity_;
}

bool Selection::empty() const
{
    return size_ == 0;
}

std::ostream& operator<<(std::ostream& os, const Selection& selection)
{
    os << selection.size() << '\n';

    for (std::size_t i = 0; i < selection.size(); i++)
    {
        std::shared_ptr<const Observation> observation = selection.get(i).lock();

        if (observation != nullptr)
        {
            os << *observation << '\n';
        }
        else
        {
            os << "expired\n";
        }
    }

    return os;
}
