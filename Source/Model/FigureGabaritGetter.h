#pragma once

#include "Dot.h"
#include "IFigureVisitor.h"
#include "Line.h"
#include "Rect.h"
#include "Rectangle.h"
#include "BrokenLine.h"

namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Класс получения границ фигуры
/**
  Посетитель для получения границ переданной фигуры
*/
////////////////////////////////////////////////////////////////////////////////
class FigureGabaritGetter : public IFigureVisitor
{
private:
  Rect m_result; ///< Результат операции получения границ (прямоугольник)
  /// Нахождение сдвига у отрезка
  double FindLineShift(const model::Point & begin, const model::Point & end, int thickness) const;

public:
  /// Создание области вокруг точки и передача в результат
  virtual void Visit(const Dot &) override;
  /// Создание области вокруг отрезка и передача в результат
  virtual void Visit(const Line &) override;
  /// Создание области вокруг прямоугольника (фигуры) и передача в результат
  virtual void Visit(const Rectangle &) override;
  /// Создание области вокруг ломаной и передача в результат
  virtual void Visit(const BrokenLine &) override;

  /// Получение границ
  Rect GetGabarits() const { return m_result; }
};
} // namespace model
