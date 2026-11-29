#pragma once
#include <ostream>
#include <string>

class Observation
{
private:
    std::string city_;
    double temperature_;
    double humidity_;
    static int counting_;

public:
    Observation(std::string city, double temperature, double humidity);
    Observation(const Observation& other);
    Observation(Observation&& other) noexcept;
    Observation& operator=(const Observation& other) = default;
    Observation& operator=(Observation&& other) noexcept = default;
    ~Observation();
    const std::string& get_city() const;
    double get_temperature() const;
    double get_humidity() const;
    static int counting_count();
    bool operator<(const Observation& other) const;
    bool operator==(const Observation& other) const;
    
};

std::ostream& operator<<(std::ostream& os, const Observation& observation);
