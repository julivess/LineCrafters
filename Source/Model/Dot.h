#pragma once

#include <memory>

#include "../Primitives/Dot.h"
#include "BaseFigure.h"
#include "IFigureVisitor.h"
#include "Point.h"

namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Класс точки (фигуры)
/**
  Представляет фигуру "точка", хранящую примитив точки. 
  Реализует интерфейс IFigure.
 */
////////////////////////////////////////////////////////////////////////////////
class Dot : public BaseFigure
{
private:
  Point m_point; ///< Точка на координатной плоскости

public:
  /// Конструктор с параметрами
  Dot(double x, double y)
    : m_point{x, y}
  {
  }
 
  /// Получение типа фигуры
  virtual FigureType GetType() const override { return FigureType::Dot; }

  /// Получение списка примитивов
  virtual std::vector<std::shared_ptr<primitives::IPrimitive>> GetPrimitives() const override;

  /// Прием посетителя
  virtual void Accept(IFigureVisitor & visitor) const override;

  /// Переместить точку
  virtual void Move(const Point & delta) override;

  /// Клонирование фигуры
  virtual std::shared_ptr<IFigure> Clone() const override;

  /// Получение координаты x
  double GetX() const { return m_point.m_x; }
  /// Получение координаты y
  double GetY() const { return m_point.m_y; }

  /// Установка координаты x
  void SetX(double x) { m_point.m_x = x; }
  /// Установка координаты y
  void SetY(double y) { m_point.m_y = y; }
  /// Получить вектор вершин
  virtual std::vector<model::Point> GetVertices() const override { return {m_point}; }
};

} // namespace model
