#pragma once

#include <memory>
#include <vector>

#include "ICommand.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Мультикоманда для хранения простых команд
/**
    Переопределяет методы выполнения и отмены команды.
*/
////////////////////////////////////////////////////////////////////////////////
class MultiCommand : public ICommand
{
private:
  std::vector<std::unique_ptr<ICommand>> m_commands;

public:
  /// Добавление команды
  void AddCommand(std::unique_ptr<ICommand> && command) { m_commands.push_back(std::move(command)); };
  /// Выполнение команды
  virtual void Execute(model::Picture & pic) override;
  /// Отмена команды
  virtual void Unexecute(model::Picture & pic) override;
};

} // namespace controller
