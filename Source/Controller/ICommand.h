#pragma once

#include "../Model/Picture.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Интерфейс команды
/**
  Определяет базовые методы для выполнения и отмены операций.
*/
////////////////////////////////////////////////////////////////////////////////
class ICommand
{
public:
  /// Виртуальный деструктор
  virtual ~ICommand() = default;
  /// Выполнение команды
  virtual void Execute(model::Picture & pic) = 0;
  /// Отмена команды
  virtual void Unexecute(model::Picture & pic) = 0;
};

} // namespace controller
