#pragma once

#include "../DefaultScale.h"
#include "../Model/Point.h"

namespace controller
{
////////////////////////////////////////////////////////////////////////////////
//
/// Структура, представляющая данные о масштабе графической области
/**
  Содержит коэфициент масштаба и координаты позиции камеры
 */
////////////////////////////////////////////////////////////////////////////////
struct Zoom
{
  double m_scale = scale::c_defaultScale;                                                  ///< Коэфициент масштаба
  model::Point m_camPosition = {scale::c_defaultCamPosition, scale::c_defaultCamPosition}; ///< Координат камеры
};
} // namespace controller
