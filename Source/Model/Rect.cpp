#include "Rect.h"

#include "Constants.h"

//-----------------------------------------------------------------------------
/**
  Конструктор с параметром двух точек.
  \param rect Ссылка на прямоугольник.
*/
//---
model::Rect::Rect(const Point & firstVertex, const Point & secondVertex)
{
  m_topLeft = Point{std::min(firstVertex.m_x, secondVertex.m_x), std::min(firstVertex.m_y, secondVertex.m_y)};
  m_bottomRight = Point{std::max(firstVertex.m_x, secondVertex.m_x), std::max(firstVertex.m_y, secondVertex.m_y)};
}

//-----------------------------------------------------------------------------
/**
  Проверка на пересечение с прямоугольником.
  \param rect Ссылка на прямоугольник.
*/
//---
bool model::Rect::IsIntersect(const model::Rect & rect) const
{
  return IsLess(GetTopLeft().m_x, rect.GetTopRight().m_x) && IsGreater(GetTopRight().m_x, rect.GetTopLeft().m_x) &&
         IsLess(GetTopLeft().m_y, rect.GetBottomLeft().m_y) && IsGreater(GetBottomLeft().m_y, rect.GetTopLeft().m_y);
}

//-----------------------------------------------------------------------------
/**
  Проверка на пересечение с точкой. Если она лежит внутри прямоугольника, то пересекает.
  \param p Ссылка на точку.
*/
//---
bool model::Rect::IsIntersect(const model::Point & p) const
{
  return IsLess(GetTopLeft().m_x, p.m_x) && IsGreater(GetBottomRight().m_x, p.m_x) && IsLess(GetTopLeft().m_y, p.m_y) &&
         IsGreater(GetBottomRight().m_y, p.m_y);
}
