#include "BrokenLine.h"

#include <cassert>

#include "../Primitives/LineSegment.h"

//-----------------------------------------------------------------------------
/**
  Инициализирует ломаную, добавляя вектор точек.
  \return points Вектор точек.
 */
//---
model::BrokenLine::BrokenLine(const std::vector<model::Point> & points)
  : m_vertices{points}
{
}

//-----------------------------------------------------------------------------
/**
  Получить вектор примитивов, содержащихся в ломаной.
  \return Вектор из примитивов.
 */
//---
std::vector<std::shared_ptr<primitives::IPrimitive>> model::BrokenLine::GetPrimitives() const
{
  std::vector<std::shared_ptr<primitives::IPrimitive>> result;
  for (size_t i = 1; i < m_vertices.size(); ++i)
  {
    result.push_back(std::make_shared<primitives::LineSegment>(m_vertices[i - 1], m_vertices[i]));
  }
  return result;
}

/// Прием посетителя
void model::BrokenLine::Accept(IFigureVisitor & visitor) const
{
  visitor.Visit(*this);
}

//-----------------------------------------------------------------------------
/**
  Переместить ломаную
  \param point дельта на которую нужно переместить объект.
 */
//---
void model::BrokenLine::Move(const Point & delta)
{
  for (auto & vert : m_vertices)
  {
    vert += delta;
  }
}

//-----------------------------------------------------------------------------
/**
  Клонировать ломанную.
 */
//---
std::shared_ptr<model::IFigure> model::BrokenLine::Clone() const
{
  std::shared_ptr<BrokenLine> res = std::make_shared<BrokenLine>(m_vertices);
  *res = *this;
  return res;
}

//-----------------------------------------------------------------------------
/**
  Добавить точку в конец вектора вершин ломаной.
  \param point Точка, которую нужно добавить.
 */
//---
void model::BrokenLine::PushVertex(const model::Point & point)
{
  m_vertices.push_back(point);
}

//-----------------------------------------------------------------------------
/**
  Удаляет последнюю точку из ломаной, если она существует.
 */
//---
void model::BrokenLine::PopVertex()
{
  if (!m_vertices.empty())
  {
    m_vertices.pop_back();
  }
}

//-----------------------------------------------------------------------------
/**
  Получить вершину по индексу.
  \param index Индекс.
 */
//---
std::optional<model::Point> model::BrokenLine::GetVertex(size_t index) const
{
  if (index < m_vertices.size())
  {
    return m_vertices[index];
  }
  assert(index < m_vertices.size() && "index out of range");
  return std::nullopt;
}

//-----------------------------------------------------------------------------
/**
  Изменяет вершину по индексу.
  \param index Индекс.
  \param point Новая точка, которая заменяет вершину.
 */
//---
void model::BrokenLine::SetVertex(size_t index, const model::Point & point)
{
  if (index < m_vertices.size())
  {
    m_vertices[index] = point;
  }
  assert(index < m_vertices.size() && "index out of range");
}
