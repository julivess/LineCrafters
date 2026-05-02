#pragma once

#include "DefaultProperties.h"
#include "Model/Color.h"

namespace options
{
const model::Color c_frameColor = model::Color{0, 200, 0, 255};
const int c_frameThickness = 2;
const model::Color c_markColor = model::Color{255, 0, 0, 215};
const int c_markThickness = 5;
} // namespace options

////////////////////////////////////////////////////////////////////////////////
//
/// Структура внешнего вида
/**
  Содержит цвет(вместе с прозрачностью) и толщину.
 */
////////////////////////////////////////////////////////////////////////////////
struct AppearanceOptions
{
  model::Color m_color; ///< Цвет
  int m_thickness;      ///< Толщина

  /// Конструктор с параметрами
  AppearanceOptions(const model::Color & otherColor = model::Color(), int otherWidth = properties::c_defaultWidth)
    : m_color(otherColor)
    , m_thickness(otherWidth)
  {
  }
};
