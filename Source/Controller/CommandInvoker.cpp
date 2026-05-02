#include "CommandInvoker.h"

const size_t c_maxSizeCommands = 100;

void controller::CommandInvoker::CheckState()
{
  while (m_doneCommands.size() >= 100)
    m_doneCommands.pop_front();
}

//-----------------------------------------------------------------------------
/**
  Выполнить команду и добавить в стек выполненных.
  \param command Команда для выполнения.
*/
//---
void controller::CommandInvoker::ExecuteCommand(std::unique_ptr<controller::ICommand> && command)
{
  command->Execute(*m_picture);
  if (!m_multiCommand.has_value())
    m_doneCommands.push_back(std::move(command));
  else
    m_multiCommand->AddCommand(std::move(command));

  m_canceledCommands = {};
  CheckState();
}

//-----------------------------------------------------------------------------
/**
  Отменить последнюю команду и удалить из стека выполненных.
*/
//---
void controller::CommandInvoker::UndoCommand()
{
  if (!m_doneCommands.empty())
  {
    m_doneCommands.back()->Unexecute(*m_picture);
    m_canceledCommands.push(std::move(m_doneCommands.back()));
    m_doneCommands.pop_back();
  }
}

//-----------------------------------------------------------------------------
/**
  Перевыполнить последнюю отменённую команду и добавить в стек выполненных.
*/
//---
void controller::CommandInvoker::RedoCommand()
{
  if (!m_canceledCommands.empty())
  {
    m_canceledCommands.top()->Execute(*m_picture);
    m_doneCommands.push_back(std::move(m_canceledCommands.top()));
    m_canceledCommands.pop();
    CheckState();
  }
}

//-----------------------------------------------------------------------------
/**
  Начать запись мультикоманды.
*/
//---
void controller::CommandInvoker::BeginMultiCommand()
{
  m_multiCommand = MultiCommand();
}

//-----------------------------------------------------------------------------
/**
  Закончить запись мультикоманды.
*/
//---
void controller::CommandInvoker::EndMultiCommand()
{
  if (m_multiCommand.has_value())
    m_doneCommands.push_back(std::make_unique<MultiCommand>(std::move(m_multiCommand.value())));
  m_multiCommand.reset();
  CheckState();
}
