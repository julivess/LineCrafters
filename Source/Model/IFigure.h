#pragma once

#include <memory>
#include <vector>

#include "../Primitives/IPrimitive.h"


namespace model
{

class Point;
/// Предварительное объявление посетителя
class IFigureVisitor;
/// Предварительное объявление цвета
struct Color;

struct Point;

/// Перечисление типов фигур
enum class FigureType
{
  Dot,        ///< Точка
  Line,       ///< Отрезок
  Rectangle,  ///< Прямоугольник
  BrokenLine, ///< Ломаная
};

////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс фигуры
/**
  Интерфейс IFigure определяет базовые методы для работы с фигурами, состоящими из
  примитивных графических элементов.
 */
////////////////////////////////////////////////////////////////////////////////
class IFigure
{
public:
  /// Виртуальный деструктор
  virtual ~IFigure() = default;
  /// Получение типа фигуры
  virtual FigureType GetType() const = 0;
  /// Получение списка примитивов фигуры
  virtual std::vector<std::shared_ptr<primitives::IPrimitive>> GetPrimitives() const = 0;
  /// Получение цвета фигуры
  virtual const Color & GetColor() const = 0;
  /// Изменить цвет фигуры
  virtual void SetColor(const Color & color) = 0;
  /// Получение толщины фигуры
  virtual int GetThickness() const = 0;
  /// Изменить толщину фигуры
  virtual void SetThickness(int thickness) = 0;
  /// Изменение позицию фигуры
  virtual void Move(const Point & delta) = 0;
  /// Прием посетителя
  virtual void Accept(IFigureVisitor & visitor) const = 0;
  /// Получить вектор вершин
  virtual std::vector<model::Point> GetVertices() const = 0;
  /// Получить флаг возможности привязки

  /// Клонирование фигуры
  virtual std::shared_ptr<IFigure> Clone() const = 0;
  virtual bool GetAvailableSnap() const = 0;
  /// Изменить флаг возможности привязки
  virtual void SetAvailableSnap(bool canSnap) = 0;
};

} // namespace model
