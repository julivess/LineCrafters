#include "MultiCommand.h"

#include <algorithm>

//-----------------------------------------------------------------------------
/**
  Выполнение команды.
  \param pic Ссылка на модель.
*/
//---
void controller::MultiCommand::Execute(model::Picture & pic)
{
  for (auto & command : m_commands)
    command->Execute(pic);
}

//-----------------------------------------------------------------------------
/**
  Отмена команды.
  \param pic Ссылка на модель.
*/
//---
void controller::MultiCommand::Unexecute(model::Picture & pic)
{
  auto func = [&pic](std::unique_ptr<ICommand> & command)
  {
    command->Unexecute(pic);
  };
  std::for_each(m_commands.rbegin(), m_commands.rend(), func);
}
