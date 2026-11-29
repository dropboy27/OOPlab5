#include "observation.h"
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <utility>

int Observation::counting_ = 0;

Observation::Observation(std::string city, double temperature, double humidity) : city_{city}, temperature_{temperature}, humidity_{humidity}
{
    if (!std::isfinite(temperature_) || !std::isfinite(humidity_) || humidity_ < 0 || humidity_ > 100)
    {
        throw std::invalid_argument("invalid observation");
    }
    counting_++;
}

Observation::Observation(const Observation& other) : city_{other.city_}, temperature_{other.temperature_}, humidity_{other.humidity_}
{
    counting_++;
}

Observation::Observation(Observation&& other) noexcept : city_{std::move(other.city_)}, temperature_{std::move(other.temperature_)}, humidity_{std::move(other.humidity_)}
{
    counting_++;
}

Observation::~Observation()
{
    counting_--;
}

const std::string& Observation::get_city() const
{
    return city_;
}
double Observation::get_temperature() const
{
    return temperature_;
}
double Observation::get_humidity() const
{
    return humidity_;
}
int Observation::counting_count()
{
    return counting_;
}

bool Observation::operator<(const Observation& other) const
{
    return temperature_ < other.temperature_;
}

bool Observation::operator==(const Observation& other) const
{
    return temperature_ == other.temperature_;
}
std::ostream& operator<<(std::ostream& os, const Observation& observation)
{
    os << std::setprecision(6) << observation.get_city() << ' ' << observation.get_temperature() << ' ' << observation.get_humidity();
    return os;
}
