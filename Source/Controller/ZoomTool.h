#pragma once
#include <memory>
#include <optional>
#include <QPointF>

#include "../DefaultScale.h"
#include "CreateToolBase.h"
#include "ITool.h"

namespace controller
{
////////////////////////////////////////////////////////////////////////////////
//
/// Инструмент изменения масштаба графической области
/**
Класс ZoomTool переопределяет метод для обработки события прокрутки колесика мыши и определяет дополнительные методы изменения масштаба
*/
////////////////////////////////////////////////////////////////////////////////
class ZoomTool : public ITool
{
private:
  std::shared_ptr<Editor> m_editor;        ///< Указатель на контроллер
  std::optional<model::Point> m_currentPosition; ///< Позиция мыши
  /// Изменения масштаба относительно заданных параметров
  void ZoomMain(double scale, const QPointF & mouse_pos);

public:
  /// Конструктор, принимающий указатель на контроллер
  ZoomTool(std::shared_ptr<Editor> editor)
    : m_editor(editor)
  {
  }

  /// Обработка события нажатия кнопки мыши.
  virtual bool MousePressEvent(const UserMouseAction &) override;
  /// Обработка события перемещения мыши.
  virtual bool MouseMoveEvent(const UserMouseAction &) override;
  /// Обработка колесика мыши
  virtual bool WheelEvent(const UserWheelAction & event);
  /// Обработка события отпускания кнопки мыши.
  virtual bool MouseReleaseEvent(const UserMouseAction & event) override;
  /// Получить тип инструмента
  virtual ToolType GetType() const { return ToolType::ZoomTool; }
  /// Параметры внешнего вида изменились
  virtual void AppearanceOptionsChanged(const AppearanceOptions & options) override { return; }
  /// Увеличить на 10%
  void ZoomIn(const QPointF & mouse_pos) { ZoomMain(1.1, mouse_pos); }
  /// Уменьшить на 10%
  void ZoomOut(const QPointF & mouse_pos) { ZoomMain(0.9, mouse_pos); }
  /// Сбросить масштаб
  void ZoomReset();
};
} // namespace controller
