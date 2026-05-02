#include "QtPainter.h"

//-----------------------------------------------------------------------------
/**
  Использует QPainter для отрисовки точки с заданными координатами.
  \param x Координата X точки.
  \param y Координата Y точки.
 */
//---
void view::QtPainter::drawPoint(double x, double y)
{
  m_painter.drawPoint(x, y);
}

//-----------------------------------------------------------------------------
/**
  Использует QPainter для отрисовки линии с заданными координатами.
  \param x1 Координата X начальной точки.
  \param y1 Координата Y начальной точки.
  \param x2 Координата X конечной точки.
  \param y2 Координата Y конечной точки.
 */
//---
void view::QtPainter::drawLine(double x1, double y1, double x2, double y2)
{
  m_painter.drawLine(x1, y1, x2, y2);
}

//-----------------------------------------------------------------------------
/**
  Использует QPainter для отрисовки эллипса с заданными координатами.
  \param x Координата X центральной точки.
  \param y Координата Y центральной точки.
  \param width Ширина эллипса.
  \param height Высота эллипса.
 */
//---
void view::QtPainter::drawEllipse(double x, double y, double width, double height)
{
  m_painter.drawEllipse(x, y, width, height);
}
