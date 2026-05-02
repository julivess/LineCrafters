#pragma once

#include "../AppearanceOptions.h"
#include "../controller/Editor.h"
#include "../model/IFigure.h"

namespace controller
{
////////////////////////////////////////////////////////////////////////////////
//
/// Базовый класс инструмента создания фигуры
/**
  Реализует интерфейс ITool.
 */
////////////////////////////////////////////////////////////////////////////////
class CreateToolBase : public ITool
{
private:
  /// Получить ближайшую точки привязки.
  std::optional<model::Point> GetSnapPoint(const model::Point & event);

protected:
  std::shared_ptr<Editor> m_editor; ///< Указатель на контроллер.
  std::shared_ptr<model::Dot> m_snapDot; ///< Указатель на точку привязки.
  /// Обработать точку привязки.
  model::Point ProcessingSnapPoint(const UserMouseAction & event);

public:
  /// Конструктор с параметром
  CreateToolBase(std::shared_ptr<Editor> editor)
    : m_editor{editor}
  {
  }
  /// Виртуальный деструктор.
  virtual ~CreateToolBase();
  /// Получение фантома
  virtual std::shared_ptr<model::IFigure> GetFantom() = 0;
  /// Параметры внешнего вида изменились
  virtual void AppearanceOptionsChanged(const AppearanceOptions & options) override;
  /// Обновление внешнего вида фантома
  void FantomAppearanceUpdate(const AppearanceOptions & options);
};

} // namespace controller
