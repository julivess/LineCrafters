#pragma once
#include "../Controller/Editor.h"
#include "../Model/Dot.h"
#include "CreateToolBase.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент для создания фигуры Dot
/**
  Класс CreateDotTool переопределяет методы для обработки событий мыши и события нажатия клавиш.
*/
////////////////////////////////////////////////////////////////////////////////
class CreateDotTool : public CreateToolBase
{
private:
  std::shared_ptr<model::Dot> m_fantom{nullptr}; ///< Указатель на фантомную фигуру
  /// Создание фантома
  void CreateFantom(const model::Point & pos);

public:
  /// Создание на основе указателя на контроллер.
  CreateDotTool(std::shared_ptr<controller::Editor>);
  /// Деструктор
  ~CreateDotTool();

  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction &) override;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction &) override;
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) override { return false; };
  /// Получение типа инструмента.
  virtual ToolType GetType() const override { return ToolType::DotTool; };
  /// Получение фантома
  virtual std::shared_ptr<model::IFigure> GetFantom() override { return m_fantom; }
};

} // namespace controller
