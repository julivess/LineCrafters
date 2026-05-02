#pragma once

/// Перечисление кнопок мыши
enum class MouseButton
{
  Unknown, ///< Неизвестная кнопка
  Left,    ///< Левая кнопка
  Right,   ///< Правая кнопка
  Middle,  ///< Средняя кнопка
};

enum class KeyModifierButton
{
  None, ///< Отсутствующий модификатор
  Ctrl, ///< Кнопка Ctrl
  Alt,  ///< Кнопка Alt
};

/// Структура события мыши
struct UserMouseAction
{
  double m_positionX;            ///< Позиция курсора по оси x
  double m_positionY;            ///< Позиция курсора по оси y
  MouseButton m_mouseButton;     ///< Тип нажатой кнопки мыши
  KeyModifierButton m_keyButton; ///< Тип нажатой кнопки клавиатуры

  /// Конструктор
  UserMouseAction(double x, double y, MouseButton mouse_button, KeyModifierButton key_modificator)
    : m_positionX(x)
    , m_positionY(y)
    , m_mouseButton{mouse_button}
    , m_keyButton{key_modificator}
  {
  }
};
