#pragma once
#include <unordered_map>

#include "../Model/Rectangle.h"
#include "ICommand.h"

namespace controller
{

////////////////////////////////////////////////////////////////////////////////
//
/// Команда для выделения фигуры и управления контейнером.
/**
  Переопределяет методы выполнения и отмены команды.
*/
////////////////////////////////////////////////////////////////////////////////
class CommandSelectFigure : public ICommand
{
private:
  std::shared_ptr<model::IFigure> m_figure; ///< Указатель на фигуру
  std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> &
    m_selected; ///< Ссылка на контейнер выделенных фигур

public:
  /// Конструктор по фигуре и контейнеру
  CommandSelectFigure(std::shared_ptr<model::IFigure>,
                      std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> &);
  /// Виртуальный деструктор
  virtual ~CommandSelectFigure() = default;
  /// Выполнение команды
  virtual void Execute(model::Picture & pic) override;
  /// Отмена команды
  virtual void Unexecute(model::Picture & pic) override;
};


////////////////////////////////////////////////////////////////////////////////
//
/// Команда для отмены выделения фигуры и управления контейнером выбранных фигур.
/**
  Переопределяет методы выполнения и отмены команды.
*/
////////////////////////////////////////////////////////////////////////////////
class CommandDeselectFigure : public ICommand
{
private:
  std::shared_ptr<model::IFigure> m_figure; ///< Указатель на фигуру
  std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> &
    m_selected; ///< Ссылка на контейнер выделенных фигур

public:
  /// Конструктор по фигуре и контейнеру
  CommandDeselectFigure(std::shared_ptr<model::IFigure>,
                        std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> &);
  /// Виртуальный деструктор
  virtual ~CommandDeselectFigure() = default;
  /// Выполнение команды
  virtual void Execute(model::Picture &) override;
  /// Отмена команды
  virtual void Unexecute(model::Picture &) override;
};

} // namespace controller
