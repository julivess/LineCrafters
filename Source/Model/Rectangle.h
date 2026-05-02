#pragma once

#include <memory>

#include "BaseFigure.h"
#include "IFigureVisitor.h"
#include "Point.h"

namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Класс прямоуголька (фигуры)
/**
  Представляет фигуру "прямоуголька", 
  Реализует интерфейс IFigure.
 */
////////////////////////////////////////////////////////////////////////////////
class Rectangle : public BaseFigure
{
private:
  Point m_topLeft;     ///< Верхняя левая вершина прямоугольника
  Point m_bottomRight; ///< Нижняя правая вершина прямоугольника

  /// Конструктор с параметром двух точек
  Rectangle(const Point & topLeft, const Point & bottomRight)
    : m_topLeft(topLeft)
    , m_bottomRight(bottomRight)
  {
  }

public:

  /// Метод создания прямоугольника по диагональным вершинам
  static Rectangle MakeByVertices(const Point & firstVertex, const Point & secondVertex);
  /// Метод создания прямоугольника по центру и правому-верхнему углу
  static Rectangle MakeByCenterAndRightUp(const Point & center, const Point & rightUp);

  /// Получение типа фигуры
  virtual FigureType GetType() const override { return FigureType::Rectangle; }

  /// Получение ширины
  double GetWidth() const { return std::abs(m_bottomRight.m_x - m_topLeft.m_x); }
  /// Получение высота
  double GetHeight() const { return std::abs(m_topLeft.m_y - m_bottomRight.m_y); }

  /// Получение списка примитивов
  virtual std::vector<std::shared_ptr<primitives::IPrimitive>> GetPrimitives() const override;

  /// Прием посетителя
  virtual void Accept(IFigureVisitor & visitor) const override;

  /// Переместить прямоугольник
  virtual void Move(const Point & delta) override;
  /// Клонирование прямоугольника
  virtual std::shared_ptr<IFigure> Clone() const override;

  /// Получение верхней левой вершины прямоугольника
  Point GetTopLeft() const { return m_topLeft; }
  /// Получение нижней правой вершины прямоугольника
  Point GetBottomRight() const { return m_bottomRight; }
  /// Установка верхней левой вершины
  void SetTopLeft(const Point & topLeft) { m_topLeft = topLeft; }
  /// Установка нижней правой вершины
  void SetBottomRight(const Point & bottomRight) { m_bottomRight = bottomRight; }
  /// Получает центр прямоугольника
  Point GetCenter() const;
  /// Изменить прямоугольник точками центра и правой-верхней вершины
  void SetCenter(const Point & center);
  /// Получить вектор вершин
  virtual std::vector<model::Point>  GetVertices() const override;
};

} // namespace model
