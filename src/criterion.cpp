#include "criterion.h"

bool NegativeCriterion::matches(const Observation& observation) const
{
    return observation.get_temperature() < 0;
}

bool PositiveCriterion::matches(const Observation& observation) const
{
    return observation.get_temperature() > 0;
}

bool AllCriterion::matches(const Observation&) const
{
    return true;
}
