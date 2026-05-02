#pragma once

namespace view
{

////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс для рисования примитивов
/**
  Определяет абстрактные методы, необходимые для отрисовки графических примитивов.
 */
////////////////////////////////////////////////////////////////////////////////
class IPainter
{
public:
  /// Виртуальный деструктор
  virtual ~IPainter() = default;
  /// Нарисовать точку
  virtual void drawPoint(double x, double y) = 0;
  /// Нарисовать линию
  virtual void drawLine(double x1, double y1, double x2, double y2) = 0;
  /// Нарисовать эллипс
  virtual void drawEllipse(double x, double y, double width, double height) = 0;
};

} // namespace view
