#pragma once

#include <cstdint>

#include "../DefaultProperties.h"

namespace model
{

////////////////////////////////////////////////////////////////////////////////
//
/// Структура, представляющая цвет
/**
  Содержит компоненты цвета в формате RGBA.
 */
////////////////////////////////////////////////////////////////////////////////
struct Color
{
  uint8_t m_red;   ///< Красная компонента.
  uint8_t m_green; ///< Зеленая компонента.
  uint8_t m_blue;  ///< Синяя компонента.
  uint8_t m_alpha; ///< Альфа-канал.

  /// Конструктор по умолчанию
  Color()
    : Color(properties::c_defaultRedOfColor, properties::c_defaultGreenOfColor, properties::c_defaultBlueOfColor)
  {
  }

  /// Конструктор с параметрами
  Color(uint8_t otherRed, uint8_t otherGreen, uint8_t otherBlue, uint8_t otherAlpha = properties::c_defaultAlphaOfColor)
    : m_red(otherRed)
    , m_green(otherGreen)
    , m_blue(otherBlue)
    , m_alpha(otherAlpha)
  {
  }
};

} // namespace model
