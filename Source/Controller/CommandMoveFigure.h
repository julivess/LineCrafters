#pragma once
#include "../Model/Point.h"
#include "ICommand.h"
namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Команда для перемещения фигуры
/**
  Переопределяет методы выполнения и отмены команды
*/
////////////////////////////////////////////////////////////////////////////////
class CommandMoveFigure : public ICommand
{
private:
  std::shared_ptr<model::IFigure> m_figure; ///< указатель на добавляемую фигуру
  model::Point m_delta;                     ///< Дельта на которую нужно переместить
public:
  /// Конструктор по добавляемой фигуре
  CommandMoveFigure(std::shared_ptr<model::IFigure> figure, model::Point delta);
  /// Выполнение команды
  virtual void Execute(model::Picture & pic) override;
  /// Отмена команды
  virtual void Unexecute(model::Picture & pic) override;
};

} // namespace controller
