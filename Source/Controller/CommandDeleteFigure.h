#pragma once
#include "ICommand.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс команды
/**
  Определяет базовые методы для выполнения и отмены операций.
*/
////////////////////////////////////////////////////////////////////////////////
class CommandDeleteFigure : public ICommand
{
private:
  std::shared_ptr<model::IFigure> m_figure; ///< указатель на удаляемую фигуру

public:
  /// Конструктор по удаляемой фигуре
  CommandDeleteFigure(std::shared_ptr<model::IFigure> figure);
  /// Выполнение команды
  virtual void Execute(model::Picture & pic) override;
  /// Отмена команды
  virtual void Unexecute(model::Picture & pic) override;
};

} // namespace controller
