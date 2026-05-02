#pragma once

#include <cmath>
#include <optional>
#include <vector>

#include "../Model/Point.h"
#include "../Model/Constants.h"

namespace snap
{
/// Получение ближайшей точки привязки
inline std::optional<model::Point> GetSnapPoint(const model::Point & cursor, const std::vector<model::Point> & snapPoints,
                                               double threshold)
{
  model::Point closest;
  double minDist = threshold;

  for (const auto & pt : snapPoints)
  {
    double dx = pt.m_x - cursor.m_x;
    double dy = pt.m_y - cursor.m_y;
    double dist = std::sqrt(dx * dx + dy * dy);
    if (IsLess(dist, minDist))
    {
      minDist = dist;
      closest = pt;
    }
  }

  return (minDist < threshold) ? std::optional<model::Point>(closest) : std::nullopt;
}

} // namespace snap
