#pragma once

#include <algorithm>

#include "Point.h"

namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Структура прямоуголька
/**
  Представляет собой прямоугольник в двумерном пространстве.
*/
////////////////////////////////////////////////////////////////////////////////
struct Rect
{
private:
  Point m_topLeft;     ///< Верхняя левая вершина прямоугольника
  Point m_bottomRight; ///< Нижняя правая вершина прямоугольника

public:
  /// Конструктор по умолчанию
  Rect()
    : Rect{{0., 0.}, {0., 0.}}
  {
  }
  /// Конструктор с параметром двух точек
  Rect(const Point &, const Point &);

  /// Проверка на пересечение с прямоугольником
  bool IsIntersect(const Rect &) const;
  /// Проверка на пересечение с точкой
  bool IsIntersect(const Point &) const;

  /// Получение ширины
  double GetWidth() const { return std::abs(m_bottomRight.m_x - m_topLeft.m_x); }
  /// Получение высота
  double GetHeight() const { return std::abs(m_topLeft.m_y - m_bottomRight.m_y); }

  /// Получение верхней левой вершины прямоугольника
  Point GetTopLeft() const { return m_topLeft; }
  /// Получение нижней правой вершины прямоугольника
  Point GetBottomRight() const { return m_bottomRight; }
  /// Получение верхней правой вершины прямоугольника
  Point GetTopRight() const { return Point{m_bottomRight.m_x, m_topLeft.m_y}; }
  /// Получение нижней левой вершины прямоугольника
  Point GetBottomLeft() const { return Point{m_topLeft.m_x, m_bottomRight.m_y}; }
  /// Установка верхней левой вершины
  void SetTopLeft(const Point & topLeft) { m_topLeft = topLeft; }
  /// Установка нижней правой вершины
  void SetBottomRight(const Point & bottomRight) { m_bottomRight = bottomRight; }
};

} // namespace model
