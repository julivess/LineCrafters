#include "Point.h"
#include <cmath>
#include "Constants.h"


//-----------------------------------------------------------------------------
/**
  Оператор минус
  \param s скаляр который вычитаем
*/
//---
model::Point model::Point::operator-(double s) const
{
  return *this + (-s);
}

//-----------------------------------------------------------------------------
/**
  Оператор плюс
  \param s скаляр который прибавляем поэлементно
*/
//---
model::Point model::Point::operator+(double s) const
{
  return {m_x + s, m_y + s};
}

//-----------------------------------------------------------------------------
/**
  Оператор звездочка
  \param s скаляр на который поэлементно умножаем
*/
//---
model::Point model::Point::operator*(double s) const
{
  return {m_x * s, m_y * s};
}

//-----------------------------------------------------------------------------
/**
  Оператор минус
  \param other точка
*/
//---
model::Point model::Point::operator-(const Point& point) const
{
  return Point{m_x - point.m_x, m_y - point.m_y};
}

//-----------------------------------------------------------------------------
/**
  Оператор плюс
  \param other точка
*/
//---
model::Point model::Point::operator+(const Point& point) const
{
  return Point{m_x + point.m_x, m_y + point.m_y};
}

//-----------------------------------------------------------------------------
/**
  Оператор плюс равно
  \param other точка
*/
//---
model::Point& model::Point::operator+=(const Point& point)
{
  m_x += point.m_x;
  m_y += point.m_y;
  return *this;
}

//-----------------------------------------------------------------------------
/**
  Оператор минус равно
  \param other точка
*/
//---
model::Point& model::Point::operator-=(const Point& point)
{
  m_x -= point.m_x;
  m_y -= point.m_y;
  return *this;
}

//-----------------------------------------------------------------------------
/**
  Оператор равно равно
  \param other точка с которой сравниваем
*/
//---
bool model::Point::operator==(const Point& other) const
{
  return IsEqual(m_x, other.m_x) && IsEqual(m_y, other.m_y);
}

//-----------------------------------------------------------------------------
/**
  Оператор не равно
  \param other точка с которой сравниваем
*/
//---
bool model::Point::operator!=(const Point& other) const
{
  return !(*this == other);
}

//-----------------------------------------------------------------------------
/**
  Поворот точки относительно начала координат.
  \param angle Угол поворота.
*/
//---
void model::Point::Rotate(double angle)
{
  double newX = cos(angle) * m_x - sin(angle) * m_y;
  double newY = sin(angle) * m_x + cos(angle) * m_y;
  m_x = newX;
  m_y = newY;
}
