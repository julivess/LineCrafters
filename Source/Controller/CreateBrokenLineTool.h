#pragma once

#include "../Controller/Editor.h"
#include "../Model/BrokenLine.h"
#include "CreateToolBase.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент для создания ломаной
/**
Класс CreateBrokenLineTool переопределяет методы для обработки событий мыши и события нажатия клавиш.
*/
////////////////////////////////////////////////////////////////////////////////
class CreateBrokenLineTool : public CreateToolBase
{
private:
  std::shared_ptr<model::BrokenLine> m_fantom{nullptr}; ///< Указатель на фантомную фигуру

  /// Добавление новой вершины.
  void AddVertex(const model::Point & currentPosition);
  /// Удаление последней вершины.
  void RemoveVertex(const model::Point & currentPosition);
  /// Создание фигуры.
  void СreateFigure();
  /// Удаление фантома.
  void DeleteFantom();

public:
  /// Создание на основе указателя на контроллер.
  CreateBrokenLineTool(std::shared_ptr<Editor> editor);
  /// Деструктор.
  ~CreateBrokenLineTool();

  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction & event) override;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction & event) override;
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) override { return false; };
  /// Получение типа инструмента.
  virtual ToolType GetType() const override { return ToolType::BrokenLineTool; };
  /// Получение фантома
  virtual std::shared_ptr<model::IFigure> GetFantom() override { return m_fantom; }
};

} // namespace controller
