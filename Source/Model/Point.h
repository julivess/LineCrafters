#pragma once

namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Структура точки
/**
  Представляет собой точку в двумерном пространстве.
 */
////////////////////////////////////////////////////////////////////////////////
struct Point
{
  double m_x; ///< Координата x точки
  double m_y; ///< Координата y точки

  Point operator-(double s) const;
  Point operator+(double s) const;
  Point operator*(double s) const;
  Point operator-(const Point& point) const;
  Point operator+(const Point& point) const;
  Point& operator+=(const Point& point);
  Point& operator-=(const Point& point);
  bool operator==(const Point&) const;
  bool operator!=(const Point&) const;

  /// Поворот точки относительно начала координат
  void Rotate(double angle);
};

} // namespace model
