#pragma once

#include "../Controller/Editor.h"
#include "../Model/Rectangle.h"
#include "CreateToolBase.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент для создания прямоугольника по центру и правому-верхнему углу
/**
Класс CreateRectangleByCenterRightUpTool переопределяет методы для обработки событий мыши и события нажатия клавиш.
*/
////////////////////////////////////////////////////////////////////////////////
class CreateRectangleByCenterRightUpTool : public CreateToolBase
{
private:
  std::shared_ptr<model::Rectangle> m_fantom{nullptr}; ///< Указатель на фантомную фигуру
  /// Создание фигуры.
  void CreateFigure(const model::Point & currentPosition);
  /// Удаление фантома.
  void DeleteFantom(const model::Point & currentPosition);

public:
  /// Создание на основе указателя на контроллер.
  CreateRectangleByCenterRightUpTool(std::shared_ptr<controller::Editor>);
  /// Деструктор
  ~CreateRectangleByCenterRightUpTool();

  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction &) override;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction &) override;
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) override { return false; };
  /// Получение типа инструмента.
  virtual ToolType GetType() const override { return ToolType::RectangleByCenterRightUpTool; };
  /// Получение фантома
  virtual std::shared_ptr<model::IFigure> GetFantom() override { return m_fantom; }
};

} // namespace controller
