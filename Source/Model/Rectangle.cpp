#include "Rectangle.h"

#include "../Primitives/LineSegment.h"



//-----------------------------------------------------------------------------
/**
  Создание прямоугольника по двум вершинам диагонали прямоугольника.
  \param firstPoint Первая вершина диагонали.
  \param secondPoint Вторая вершина диагонали.
  \return Созданный прямоугольник
 */
//---
model::Rectangle model::Rectangle::MakeByVertices(const Point & firstVertex, const Point & secondVertex)
{
  double left = std::min(firstVertex.m_x, secondVertex.m_x);
  double right = std::max(firstVertex.m_x, secondVertex.m_x);
  double top = std::max(firstVertex.m_y, secondVertex.m_y);
  double bottom = std::min(firstVertex.m_y, secondVertex.m_y);
  return Rectangle(Point{left, top}, Point{right, bottom});
}

//-----------------------------------------------------------------------------
/**
  Создание прямоугольника по центру и правой-верхней вершине.
  По заданному центру и правой-верхней вершине вычисляются левой верхней и правой нижней вершины.
  \param rightUp Точка, задающая правую-верхнюю вершину прямоугольника.
  \param center Центр прямоугольника.
  \return Созданный прямоугольник
 */
//---
model::Rectangle model::Rectangle::MakeByCenterAndRightUp(const Point & center, const Point & rightUp)
{
  Point bottomLeft(2 * center.m_x - rightUp.m_x, 2 * center.m_y - rightUp.m_y);
  Rectangle result(bottomLeft, rightUp);
  result.SetCenter(center);
  return result;
}


//-----------------------------------------------------------------------------
/**
  Получить вектор примитивов, содержащихся в прямогоугольнике.
  Вычисляются вершины прямоугольника, и создаются четыре стороны(отрезка).
  \return Вектор из примитивов.
 */
//---
std::vector<std::shared_ptr<primitives::IPrimitive>> model::Rectangle::GetPrimitives() const
{
  Point topRight{m_bottomRight.m_x, m_topLeft.m_y};
  Point bottomLeft{m_topLeft.m_x, m_bottomRight.m_y};

  std::vector<std::shared_ptr<primitives::IPrimitive>> primitives;
  primitives.push_back(std::make_shared<primitives::LineSegment>(m_topLeft, bottomLeft));
  primitives.push_back(std::make_shared<primitives::LineSegment>(bottomLeft, m_bottomRight));
  primitives.push_back(std::make_shared<primitives::LineSegment>(m_bottomRight, topRight));
  primitives.push_back(std::make_shared<primitives::LineSegment>(topRight, m_topLeft));
  return primitives;
}

//-----------------------------------------------------------------------------
/**
  Вычисляет центр прямоугольника.
  \return Центр прямоугольника
 */
//---
model::Point model::Rectangle::GetCenter() const
{
  return Point{(m_topLeft.m_x + m_bottomRight.m_x) / 2.0, (m_topLeft.m_y + m_bottomRight.m_y) / 2.0};
}

//-----------------------------------------------------------------------------
/**
  Изменение прямоугольника по новому центру.
  По заданному центру вычисляются левая верхняя и правая нижняя вершины.
  \param center Новый центр прямоугольника.
  \return Созданный прямоугольник
 */
//---
void model::Rectangle::SetCenter(const Point & center)
{
  Point currentCenter = GetCenter();

  double dx = center.m_x - currentCenter.m_x;
  double dy = center.m_y - currentCenter.m_y;

  SetTopLeft(Point{m_topLeft.m_x + dx, m_topLeft.m_y + dy});
  SetBottomRight(Point{m_bottomRight.m_x + dx, m_bottomRight.m_y + dy});
}

//-----------------------------------------------------------------------------
/**
  Прием посетителя(FigureVisitor) для выполнения операций над фигурой
  Этот метод должен быть реализован для корректной работы паттера "Посетитель"
  \Должен вызывать visitor.Visit(*this).
 */
//---
void model::Rectangle::Accept(IFigureVisitor & visitor) const
{
  visitor.Visit(*this);
}

//-----------------------------------------------------------------------------
/**
  Переместить прямоугольник
  \param point дельта на которую нужно переместить объект.
 */
//---
void model::Rectangle::Move(const Point & delta)
{
  m_topLeft += delta;
  m_bottomRight += delta;
}

//-----------------------------------------------------------------------------
/**
  Клонировать прямоугольник.
 */
//---
std::shared_ptr<model::IFigure> model::Rectangle::Clone() const
{
  std::shared_ptr<Rectangle> res = std::make_shared<Rectangle>(MakeByVertices(m_topLeft, m_bottomRight));
  *res = *this; 
  return res;
}

//-----------------------------------------------------------------------------
/**
  Получение 4 вершин прямоугольника. 
  \return Вектор вершин.
 */
//---
std::vector<model::Point> model::Rectangle::GetVertices() const
{
  std::vector<model::Point> result{m_bottomRight, m_topLeft};
  result.push_back({m_bottomRight.m_x, m_topLeft.m_y});
  result.push_back({m_topLeft.m_x, m_bottomRight.m_y});
  return result;
}
