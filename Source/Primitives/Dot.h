#pragma once

#include "../View/IPainter.h"
#include "IPrimitive.h"

namespace primitives
{

////////////////////////////////////////////////////////////////////////////////
//
/// Структура примитивной точки
/**
  Представляет собой примитив точка в двумерном пространстве. Реализует интерфейс IPrimitive.
 */
////////////////////////////////////////////////////////////////////////////////
struct Dot : public primitives::IPrimitive
{
  double m_x; ///< Координата x точки
  double m_y; ///< Координата y точки

  /// Конструктор по умолчанию и с параметрами
  Dot(double x = 0.0, double y = 0.0)
    : m_x(x)
    , m_y(y)
  {
  }
  /// Получение типа примитива
  virtual PrimitiveType GetType() const override { return PrimitiveType::Dot; }
  /// Отрисовка точки квадратом
  virtual void draw(view::IPainter & painter) const override { painter.drawPoint(m_x, m_y); }
};

} // namespace primitives
