#pragma once

#include "../Controller/Editor.h"
#include "../Model/Line.h"
#include "CreateToolBase.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент для создания отрезка
/**
Класс CreateLineSegmentTool переопределяет методы для обработки событий мыши и события нажатия клавиш.
*/
////////////////////////////////////////////////////////////////////////////////
class CreateLineTool : public CreateToolBase
{
private:
  std::shared_ptr<model::Line> m_fantom{nullptr}; ///< Указатель на фантомную фигуру
  /// Создание фигуры.
  void CreateFigure(const model::Point & currentPosition);
  /// Удаление фантома.
  void DeleteFantom(const model::Point & currentPosition);

public:
  /// Создание на основе указателя на контроллер.
  CreateLineTool(std::shared_ptr<Editor> editor);
  /// Деструктор.
  ~CreateLineTool();

  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction & event) override;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction & event) override;
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) override { return false; };
  /// Получение типа инструмента.
  virtual ToolType GetType() const override { return ToolType::LineTool; };
  /// Получение фантома
  virtual std::shared_ptr<model::IFigure> GetFantom() override { return m_fantom; }
};

} // namespace controller
