#pragma once
#include "ITool.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент по умолчанию
/**
Класс DefaultTool переопределяет методы для обработки событий мыши и события нажатия клавиш.
*/
////////////////////////////////////////////////////////////////////////////////
class DefaultTool : public ITool
{
public:
  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction & event) override { return false; };
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction & event) override { return false; };
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) override { return false; };
  /// Получение типа инструмента.
  virtual ToolType GetType() const override { return ToolType::DefaultTool; };
  /// Параметры внешнего вида изменились
  virtual void AppearanceOptionsChanged(const AppearanceOptions & options) override { return; }
};

} // namespace controller
