#pragma once

namespace view
{
class IPainter;
}

namespace primitives
{

/// Типы графических примитивов
enum class PrimitiveType
{
  Dot,         ///< Примитив типа "Точка"
  LineSegment, ///< Примитив типа "Отрезок"
  Ellipse      ///< Примитив типа "Эллипс"
};


////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс базового графического примитива
/**
  Интерфейс IPrimitive определяет базовые методы, необходимые для работы с графическими примитивами.
 */
////////////////////////////////////////////////////////////////////////////////
struct IPrimitive
{
public:
  /// Виртуальный деструктор
  virtual ~IPrimitive() = default;
  /// Получение типа примитива
  virtual PrimitiveType GetType() const = 0;
  /// Отрисовка примитива
  virtual void draw(view::IPainter & painter) const = 0;
};

} // namespace primitives
