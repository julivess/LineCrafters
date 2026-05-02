#include "Line.h"

#include "../Primitives/LineSegment.h"


//-----------------------------------------------------------------------------
/**
  Получить вектор примитивов, содержащихся в отрезке.
  \return Вектор из примитивов.
 */
//---
std::vector<std::shared_ptr<primitives::IPrimitive>> model::Line::GetPrimitives() const
{
  return {std::make_shared<primitives::LineSegment>(m_firstPoint, m_secondPoint)};
}

/// Прием посетителя
void model::Line::Accept(IFigureVisitor & visitor) const
{
  visitor.Visit(*this);
}

//-----------------------------------------------------------------------------
/**
  Переместить линию
  \param point дельта на которую нужно переместить объект.
 */
//---
void model::Line::Move(const model::Point & delta)
{
  m_firstPoint += delta;
  m_secondPoint += delta;
}

//-----------------------------------------------------------------------------
/**
  Клонировать линию.
 */
//---
std::shared_ptr<model::IFigure> model::Line::Clone() const
{
  std::shared_ptr<Line> res = std::make_shared<Line>(m_firstPoint, m_secondPoint);
  *res = *this;
  return res;
}
