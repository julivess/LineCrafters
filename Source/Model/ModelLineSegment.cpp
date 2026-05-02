#include "ModelLineSegment.h"

//-----------------------------------------------------------------------------
/**
  Получить вектор примитивов, содержащихся в отрезке.
  \return Вектор из примитивов.
 */
//---
std::vector<std::shared_ptr<primitives::IPrimitive>> model::LineSegment::GetPrimitives() const
{
  return {std::make_shared<primitives::LineSegment>(m_firstPoint, m_secondPoint)};
}

//-----------------------------------------------------------------------------
/**
  Прием посетителя(FigureVisitor) для выполнения операций над фигурой
  Этот метод должен быть реализован для корректной работы паттера "Посетитель"
  \Должен вызывать visitor.Visit(*this).
 */
//---
void model::LineSegment::Accept(IFigureVisitor& visitor) const
{
  visitor.Visit(*this);
}
