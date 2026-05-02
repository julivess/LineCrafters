#pragma once

#include <QPainter>

#include "IPainter.h"

namespace view
{

////////////////////////////////////////////////////////////////////////////////
//
/// Реализация интерфейса IPainter для Qt
/**
  Использует QPainter для отрисовки графических примитивов.
 */
////////////////////////////////////////////////////////////////////////////////
class QtPainter : public IPainter
{
public:
  /// Конструктор
  QtPainter(QPainter & painter)
    : m_painter(painter)
  {
  }
  /// Нарисовать точку
  virtual void drawPoint(double x, double y) override;
  /// Нарисовать линию
  virtual void drawLine(double x1, double y1, double x2, double y2) override;
  /// Нарисовать эллипс
  virtual void drawEllipse(double x, double y, double width, double height) override;

private:
  QPainter & m_painter; ///< Ссылка на отрисовщик
};

} // namespace view
