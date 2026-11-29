#pragma once
#include "observation.h"

class Criterion
{
public:
    virtual ~Criterion() = default;
    virtual bool matches(const Observation& observation) const = 0;
};

class NegativeCriterion : public Criterion
{
public:
    bool matches(const Observation& observation) const override;
};

class PositiveCriterion : public Criterion
{
public:
    bool matches(const Observation& observation) const override;
};

class AllCriterion : public Criterion
{
public:
    bool matches(const Observation& observation) const override;
};
