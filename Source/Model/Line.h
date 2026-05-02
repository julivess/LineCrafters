#pragma once

#include <memory>

#include "BaseFigure.h"
#include "IFigureVisitor.h"
#include "Point.h"


namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Класс отрезка (фигуры)
/**
  Представляет фигуру "отрезок", хранящую координаты в примитиве отрезка.
  Реализует интерфейс IFigure.
 */
////////////////////////////////////////////////////////////////////////////////
class Line : public BaseFigure
{
private:
  Point m_firstPoint;  ///< Начальная точка отрезка
  Point m_secondPoint; ///< Конечная точка отрезка

public:
  /// Конструктор с параметром двух точек
  Line(const Point & firstPoint, const Point & secondPoint)
    : m_firstPoint{firstPoint}
    , m_secondPoint{secondPoint}
  {
  }

  /// Получение типа фигуры
  virtual FigureType GetType() const override { return FigureType::Line; }
  /// Получение списка примитивов
  virtual std::vector<std::shared_ptr<primitives::IPrimitive>> GetPrimitives() const override;
  /// Прием посетителя
  virtual void Accept(IFigureVisitor & visitor) const override;

  /// Переместить линию
  virtual void Move(const Point & delta) override;

  /// Клонирование линии
  virtual std::shared_ptr<IFigure> Clone() const override;

  /// Получение начальной точки отрезка
  Point GetBeginPoint() const { return m_firstPoint; }
  /// Получение конечной точки отрезка
  Point GetEndPoint() const { return m_secondPoint; }
  /// Установка начальной точки отрезка
  void SetBeginPoint(const Point & start) { m_firstPoint = start; }
  /// Установка конечной точки отрезка
  void SetEndPoint(const Point & end) { m_secondPoint = end; }
  /// Получить вектор вершин
  virtual std::vector<model::Point> GetVertices() const override { return {m_firstPoint, m_secondPoint}; }
};

} // namespace model
