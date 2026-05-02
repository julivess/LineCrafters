#include "LineSegment.h"

//-----------------------------------------------------------------------------
/**
  Использует IPainter для отрисовки точки с заданными координатами.
  \param painter Ссылка на рисовальщик.
 */
//---
void primitives::LineSegment::draw(view::IPainter & painter) const
{
  painter.drawLine(m_firstPoint.m_x, m_firstPoint.m_y, m_secondPoint.m_x, m_secondPoint.m_y);
}
