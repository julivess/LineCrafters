#include "SelectFigureCommands.h"

#include "../AppearanceOptions.h"
#include "../Model/FigureGabaritGetter.h"

namespace impl
{

std::shared_ptr<model::Rectangle> CreateFigureRect(std::shared_ptr<model::IFigure> figure)
{
  model::FigureGabaritGetter visitor;
  figure->Accept(visitor);
  auto figureGabarits = visitor.GetGabarits();
  auto figureRect = std::make_shared<model::Rectangle>(
    model::Rectangle::MakeByVertices(figureGabarits.GetTopLeft(), figureGabarits.GetBottomRight()));
  figureRect->SetColor(options::c_frameColor);
  figureRect->SetThickness(options::c_frameThickness);
  figureRect->SetAvailableSnap(false);
  return figureRect;
}

} // namespace impl


//-----------------------------------------------------------------------------
/**
  Конструктор команды для выделения фигуры и управления контейнером.
  \param figure Указатель на фигуру.
  \param selected Ссылка на контейнер выбранных фигур.
*/
//---
controller::CommandSelectFigure::CommandSelectFigure(
  std::shared_ptr<model::IFigure> figure,
  std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> & selected)
  : m_figure{figure}
  , m_selected{selected}
{
}


//-----------------------------------------------------------------------------
/**
  Выполнение команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandSelectFigure::Execute(model::Picture & pic)
{
  auto figureRect = impl::CreateFigureRect(m_figure);
  pic.AddFigure(figureRect);
  m_selected.insert({m_figure, figureRect});
}


//-----------------------------------------------------------------------------
/**
  Отмена команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandSelectFigure::Unexecute(model::Picture & pic)
{
  pic.DeleteFigure(m_selected[m_figure]);
  m_selected.erase(m_figure);
}


//-----------------------------------------------------------------------------
/**
  Конструктор команды для отмены выделения фигуры и управления контейнером.
  \param figure Указатель на фигуру.
  \param selected Ссылка на контейнер выбранных фигур.
*/
//---
controller::CommandDeselectFigure::CommandDeselectFigure(
  std::shared_ptr<model::IFigure> figure,
  std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> & selected)
  : m_figure{figure}
  , m_selected{selected}
{
}


//-----------------------------------------------------------------------------
/**
  Выполнение команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandDeselectFigure::Execute(model::Picture & pic)
{
  pic.DeleteFigure(m_selected[m_figure]);
  m_selected.erase(m_figure);
}


//-----------------------------------------------------------------------------
/**
  Отмена команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandDeselectFigure::Unexecute(model::Picture & pic)
{
  auto figureRect = impl::CreateFigureRect(m_figure);
  pic.AddFigure(figureRect);
  m_selected.insert({m_figure, figureRect});
}
