#include "MouseButtonUtils.h"

//-----------------------------------------------------------------------------
/**
  Конвертирует из Qt::MouseButton в MouseButton.
  \param qtButton Кнопка мыши из Qt.
 */
//---
MouseButton ConvertQtMouseButton(Qt::MouseButton qtButton)
{
  switch (qtButton)
  {
    case Qt::LeftButton:
      return MouseButton::Left;
    case Qt::RightButton:
      return MouseButton::Right;
    case Qt::MiddleButton:
      return MouseButton::Middle;
    default:
      return MouseButton::Unknown;
  }
}
