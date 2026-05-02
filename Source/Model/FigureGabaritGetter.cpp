#include "FigureGabaritGetter.h"

namespace impl
{

//-----------------------------------------------------------------------------
/**
  Вспомогательный метод коррекции границ прямоугольника.
  Смещает точки на некоторое число вдоль диагонали.
  \param shift смещение.
*/
//---
void CorrectBorders(model::Rect & rect, double shift = 0.)
{
  rect.SetTopLeft(rect.GetTopLeft() - shift);
  rect.SetBottomRight(rect.GetBottomRight() + shift);
}

} // namespace impl

//-----------------------------------------------------------------------------
/**
  Создание области вокруг точки и передача в результат.
  \param dot Ссылка на точку.
*/
//---
void model::FigureGabaritGetter::Visit(const model::Dot & dot)
{
  double shift = dot.GetThickness() / 2.;
  model::Point p{dot.GetX(), dot.GetY()};

  m_result = model::Rect(p, p);
  impl::CorrectBorders(m_result, shift);
}

//-----------------------------------------------------------------------------
/**
  Создание области вокруг отрезка и передача в результат.
  \param line Ссылка на отрезок.
*/
//---
void model::FigureGabaritGetter::Visit(const model::Line & line)
{
  double shift = FindLineShift(line.GetBeginPoint(), line.GetEndPoint(), line.GetThickness());

  m_result = model::Rect(line.GetBeginPoint(), line.GetEndPoint());
  impl::CorrectBorders(m_result, shift);
}

//-----------------------------------------------------------------------------
/**
  Создание области вокруг прямоугольника и передача в результат.
  \param rect Ссылка на прямоугольник.
*/
//---
void model::FigureGabaritGetter::Visit(const model::Rectangle & rect)
{
  double shift = rect.GetThickness() / 2.;

  m_result = model::Rect(rect.GetTopLeft(), rect.GetBottomRight());
  impl::CorrectBorders(m_result, shift);
}

//-----------------------------------------------------------------------------
/**
  Создание области вокруг ломаной и передача в результат.
  \param rect Ссылка на ломаную.
*/
//---
void model::FigureGabaritGetter::Visit(const model::BrokenLine & broken)
{
  const auto & vertices = broken.GetVertices();
  if (vertices.empty())
  {
    m_result = model::Rect();
    return;
  }

  int thickness = broken.GetThickness();
  // Обработка первой вершины
  double shift = FindLineShift(vertices[0], vertices[1], thickness);
  double minX = vertices[0].m_x - shift;
  double maxX = vertices[0].m_x + shift;
  double minY = vertices[0].m_y - shift;
  double maxY = vertices[0].m_y + shift;

  size_t countVertices = vertices.size();
  // Обработка промежуточных вершин от 1 до n - 2.
  for (size_t i = 1; i < countVertices - 1; ++i)
  {
    double shiftPrev = FindLineShift(vertices[i - 1], vertices[i], thickness);
    double shiftNext = FindLineShift(vertices[i], vertices[i + 1], thickness);
    shift = std::max(shiftPrev, shiftNext);

    minX = std::min(minX, vertices[i].m_x - shift);
    maxX = std::max(maxX, vertices[i].m_x + shift);
    minY = std::min(minY, vertices[i].m_y - shift);
    maxY = std::max(maxY, vertices[i].m_y + shift);
  }
  // Обработка последней вершины.
  shift = FindLineShift(vertices[countVertices - 2], vertices[countVertices - 1], thickness);
  minX = std::min(minX, vertices[countVertices - 1].m_x - shift);
  maxX = std::max(maxX, vertices[countVertices - 1].m_x + shift);
  minY = std::min(minY, vertices[countVertices - 1].m_y - shift);
  maxY = std::max(maxY, vertices[countVertices - 1].m_y + shift);

  m_result = model::Rect(model::Point{minX, minY}, model::Point{maxX, maxY});

  impl::CorrectBorders(m_result);
}

//-----------------------------------------------------------------------------
/**
  Вспомогательный метод нахождения сдвига у отрезка.
  \param begin Начальная точка отрезка.
  \param end Конечная точка отрезка.
  \param thickness Толщина отрезка.
*/
//---
double model::FigureGabaritGetter::FindLineShift(const model::Point & begin, const model::Point & end, int thickness) const
{
  double angle = atan(abs(begin.m_y - end.m_y) / abs(begin.m_x - end.m_x));
  model::Point shiftPoint(thickness / 2., thickness / 2.);
  shiftPoint.Rotate(angle);
  return std::max(shiftPoint.m_x, shiftPoint.m_y);
}
