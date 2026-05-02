#pragma once
#include "UserMouseAction.h"

/// Структура события колесика мыши
struct UserWheelAction : public UserMouseAction
{
  double m_angleDeltaY; ///< Угол вертикальной прогрутки колеса

  /// Конструктор
  UserWheelAction(double x, double y, MouseButton mouseButton, KeyModifierButton keyModificator, double angleDelta)
    : UserMouseAction(x, y, mouseButton, keyModificator)
    , m_angleDeltaY{angleDelta}
  {
  }
};
