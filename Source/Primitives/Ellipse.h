#pragma once

#include "../Model/Point.h"
#include "../View/IPainter.h"
#include "IPrimitive.h"

namespace primitives
{

////////////////////////////////////////////////////////////////////////////////
///
/// Структура примитивного эллипса
/**
  Представляет собой примитив эллипса в двумерном пространстве. Хранит точку центра,
  ширину и высоту эллипса. Реализует интерфейс IPrimitive.
 */
////////////////////////////////////////////////////////////////////////////////
struct Ellipse : public IPrimitive
{
  model::Point center; ///< Точка центра эллипса
  double width;        ///< Ширина эллипса
  double height;       ///< Высота эллипса

  /// Конструктор по умолчанию и с параметрами
  Ellipse(const model::Point & center = model::Point(0, 0), double width = 0.0, double height = 0.0)
    : center(center)
    , width(width)
    , height(height)
  {
  }

  /// Получение типа примитива
  virtual PrimitiveType GetType() const override { return PrimitiveType::Ellipse; }
  /// Отрисовка эллипса
  virtual void draw(view::IPainter & painter) const override { painter.drawEllipse(center.m_x, center.m_y, width, height); }
};

} // namespace primitives
