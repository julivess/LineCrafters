#pragma once

#include <memory>
#include <vector>

#include "Color.h"
#include "IFigure.h"


namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Базовый класс фигуры
/**
  Реализует интерфейс IFigure и хранит параметры внешнего вида фигуры: цвет, толщина.
 */
////////////////////////////////////////////////////////////////////////////////
class BaseFigure : public IFigure
{
private:
  Color m_color;                                ///< Цвет
  int m_thickness = properties::c_defaultWidth; ///< Толщина
  bool m_isAvailableSnap = true;                ///< Разрешена ли привязка к данной фигуре

public:
  /// Получение цвета фигуры
  virtual const Color & GetColor() const { return m_color; }
  /// Изменить цвет фигуры
  virtual void SetColor(const Color & color) { m_color = color; }
  /// Получение толщины фигуры
  virtual int GetThickness() const { return m_thickness; }
  /// Изменить толщину фигуры
  virtual void SetThickness(int thickness) { m_thickness = thickness; }
  /// Получение способности привязки
  virtual bool GetAvailableSnap() const override { return m_isAvailableSnap; }
  /// Изменить способность привязки
  virtual void SetAvailableSnap(bool canSnap) override { m_isAvailableSnap = canSnap; }
};

} // namespace model
