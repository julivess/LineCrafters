#pragma once

#include <unordered_map>

#include "../Model/Picture.h"
#include "../Model/Rect.h"
#include "../Model/Rectangle.h"
#include "Editor.h"
#include "ITool.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент для выделения группы фигур по рамке или клику
/**
  Класс SelectedGroupTool переопределяет методы для обработки событий мыши.
*/
////////////////////////////////////////////////////////////////////////////////
class SelectedGroupTool : public ITool
{
private:
  controller::Editor & m_editor;                  ///< Ссылка на контроллер
  std::shared_ptr<model::Rectangle> m_fantomRect; ///< Указатель на фантомную область
  std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> &
    m_selected; ///< Ссылка на массив выбранных фигур

  /// Вспомогательный метод заполнения массива границ выбранных фигур.
  void InitialFigureGabarits(model::Rect);

public:
  /// Создание на основе ссылки на контроллер и ссылки на контейнер фигур.
  SelectedGroupTool(controller::Editor &,
                    std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> &);
  /// Деструктор
  ~SelectedGroupTool();
  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction &) override;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction &) override;
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction &) override;
  /// Получение типа инструмента.
  virtual ToolType GetType() const override { return ToolType::SelectedGroupTool; };
  /// Параметры внешнего вида изменились
  virtual void AppearanceOptionsChanged(const AppearanceOptions & options) override { return; }
};

} // namespace controller
