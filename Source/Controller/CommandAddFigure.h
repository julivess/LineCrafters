#pragma once
#include "ICommand.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Команда для добавления фигуры
/**
  Переопределяет методы выполнения и отмены команды
*/
////////////////////////////////////////////////////////////////////////////////
class CommandAddFigure : public ICommand
{
private:
  std::shared_ptr<model::IFigure> m_figure; ///< указатель на добавляемую фигуру

public:
  /// Конструктор по добавляемой фигуре
  CommandAddFigure(std::shared_ptr<model::IFigure> figure);
  /// Выполнение команды
  virtual void Execute(model::Picture & pic) override;
  /// Отмена команды
  virtual void Unexecute(model::Picture & pic) override;
};

} // namespace controller
