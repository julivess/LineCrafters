#include "Utils.h"

//-----------------------------------------------------------------------------
/**
  Из параметров внешнего вида фигуры функция создает QPen, который нужен для отрисовки.
  \param figure Фигура, для которой необходимо создать QPen.
  \return  QPen, настроенный с использованием цвета и толщины, полученных из figure.
*/
//---
QPen view::CreateQPenByFigure(const model::IFigure & figure)
{
  const model::Color & color = figure.GetColor();
  int thickness = figure.GetThickness();
  QColor qcolor(color.m_red, color.m_green, color.m_blue, color.m_alpha);
  return QPen(qcolor, thickness);
}
