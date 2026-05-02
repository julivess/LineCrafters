#pragma once

#include <deque>
#include <optional>
#include <stack>

#include "ICommand.h"
#include "MultiCommand.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Класс вызовов команд
/**
  Хранит стек выполненных и отменённых команд и управляет их вызовами.
*/
////////////////////////////////////////////////////////////////////////////////
class CommandInvoker
{
private:
  std::deque<std::unique_ptr<ICommand>> m_doneCommands;     ///< Стек выполненных команд
  std::stack<std::unique_ptr<ICommand>> m_canceledCommands; ///< Стек отменённых команд
  std::shared_ptr<model::Picture> m_picture;                ///< Указатель на модель
  std::optional<MultiCommand> m_multiCommand;               ///< Ведется ли запись мультикоманды

  void CheckState();

public:
  CommandInvoker(std::shared_ptr<model::Picture> picture)
    : m_picture{picture}
    , m_multiCommand{}
  {
  }
  /// Выполнить команду и добавить в стек выполненных
  void ExecuteCommand(std::unique_ptr<ICommand> &&);
  /// Отменить последнюю команду и удалить из стека выполненных
  void UndoCommand();
  /// Перевыполнить последнюю отменённую команду и добавить в стек выполненных
  void RedoCommand();
  /// Начать запись мультикоманды
  void BeginMultiCommand();
  /// Закончить запись мультикоманды
  void EndMultiCommand();
  /// Удалить мультикоманду
  void CancelMultiCommand() { m_multiCommand.reset(); };
  /// Выполнена минимум 1 команда
  bool IsEmptyDoneCommands() { return m_doneCommands.empty(); }
  /// Отменена минимум 1 команда
  bool IsEmptyCancelCommands() { return m_canceledCommands.empty(); }
};

} // namespace controller
