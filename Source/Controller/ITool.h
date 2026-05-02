#pragma once
#include "../View/UserMouseAction.h"
#include "../View/UserWheelAction.h"
#include "../AppearanceOptions.h"

namespace controller
{

/// Перечисление типов инструментов
enum class ToolType
{
  DefaultTool,                  ///< Инструмент по умолчанию
  DotTool,                      ///< Инструмент создания точки
  LineTool,                     ///< Инструмент создания отрезка
  RectangleByCenterRightUpTool, ///< Инструмент создания прямоугольника по центру и правому-верхнему углу
  RectangleByVerticesTool,      ///< Инструмент создания прямоугольника по диагональным вершинам
  BrokenLineTool,               ///< Инструмент создания ломаной
  SelectedGroupTool,            ///< Инструмент для группировки выделенных фигур по рамке
  ZoomTool,                     ///< Инструмент для изменения масштаба
  DeleteTool,                   ///< Инструмент удаления группы выбранных фигур
  MoveTool,                     ///< Инструмент перемещения выбранных фигур
};

////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс инструментов
/**
  Класс ITool определяет базовые виртуальные методы для обработки событий мыши и события нажатия клавиш.
*/
////////////////////////////////////////////////////////////////////////////////
class ITool
{
public:
  /// Виртуальный деструктор.
  virtual ~ITool() = default;
  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction & event) = 0;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction & event) = 0;
  /// Обработка события колесика мыши.
  virtual bool WheelEvent(const UserWheelAction & event) { return false; }
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) = 0;
  /// Получение типа инструмента.
  virtual ToolType GetType() const = 0;
  /// Параметры внешнего вида изменились
  virtual void AppearanceOptionsChanged(const AppearanceOptions & options) = 0;
};

} // namespace controller
