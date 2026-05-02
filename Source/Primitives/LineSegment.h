#pragma once

#include "../Model/Point.h"
#include "../View/IPainter.h"
#include "Dot.h"

namespace primitives
{

////////////////////////////////////////////////////////////////////////////////
//
/// Структура примитивного отрезка
/**
  Представляет собой отрезок на плоскости. Реализует интерфейс IPrimitive.
 */
////////////////////////////////////////////////////////////////////////////////
struct LineSegment : public IPrimitive
{
  model::Point m_firstPoint;  ///< Начальная точка отрезка
  model::Point m_secondPoint; ///< Конечная точка отрезка

  /// Конструктор с параметрами
  LineSegment(const model::Point & start, const model::Point & end)
    : m_firstPoint(start)
    , m_secondPoint(end)
  {
  }

  /// Конструктор по умолчанию
  LineSegment()
    : LineSegment({0, 0}, {0, 0})
  {
  }

  /// Получение типа примитива
  virtual PrimitiveType GetType() const override { return PrimitiveType::LineSegment; }
  /// Отрисовка отрезка
  virtual void draw(view::IPainter & painter) const override;
};

} // namespace primitives
