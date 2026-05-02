#include "Dot.h"

//-----------------------------------------------------------------------------
/**
  Получить вектор примитивов (точку), содержащихся в точке.
  \return Вектор из примитивов.
 */
//---
std::vector<std::shared_ptr<primitives::IPrimitive>> model::Dot::GetPrimitives() const
{
  return {std::make_shared<primitives::Dot>(m_point.m_x, m_point.m_y)};
}

//-----------------------------------------------------------------------------
/**
  Прием посетителя(FigureVisitor) для выполнения операций над фигурой
  Этот метод должен быть реализован для корректной работы паттера "Посетитель"
  \Должен вызывать visitor.Visit(*this).
 */
//---
void model::Dot::Accept(IFigureVisitor & visitor) const
{
  visitor.Visit(*this);
}

//-----------------------------------------------------------------------------
/**
  Переместить точку
  \param point дельта на которую нужно переместить объект.
 */
//---
void model::Dot::Move(const model::Point & delta)
{
  m_point += delta;
}

//-----------------------------------------------------------------------------
/**
  Клонировать точку.
 */
//---
std::shared_ptr<model::IFigure> model::Dot::Clone() const
{
  std::shared_ptr<Dot> res = std::make_shared<Dot>(m_point.m_x, m_point.m_y);
  *res = *this;
  return res;
}
