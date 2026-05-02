#pragma once

#include <memory>
#include <optional>

#include "../controller/Editor.h"
#include "../model/IFigure.h"
#include "../Model/Point.h"
#include "ITool.h"


namespace controller
{
////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент перемещения объектов в графической области
/**
Класс MoveTool переопределяет методы обработки нажатия и перемещения мыши 
*/
////////////////////////////////////////////////////////////////////////////////
class MoveTool : public ITool
{
private:
  std::shared_ptr<Editor> m_editor;                      ///< Указатель на контроллер
  std::optional<model::Point> m_currentPosition;         ///< Текущая позиция
  std::vector<std::shared_ptr<model::IFigure>> m_fantom; ///< Фантом группы объектов

  bool InsideFrame(const model::Point& position) const; ///< Метод, определяющий позицию курсора относительно выделенной группы
  bool PointInsideRect(const model::Point& point, const model::Rectangle& rect) const; ///< Вспомогательный метод, опеределяющий находится ли точка внутри прямоугольника

public:
  /// Конструктор по указателю на контроллер
  MoveTool(std::shared_ptr<Editor> editor);

  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction & event) override;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction & event) override;
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) override;
  /// Получение типа инструмента.
  virtual ToolType GetType() const override { return ToolType::MoveTool; }
  /// Параметры внешнего вида изменились
  virtual void AppearanceOptionsChanged(const AppearanceOptions & options) override { return; }
};
} // namespace controller
