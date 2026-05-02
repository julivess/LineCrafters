#include "CommandMoveFigure.h"

//-----------------------------------------------------------------------------
/**
  Конструктор команды для добавления фигуры по созданной фигуре.
  \param figure Указатель на фигуру.
*/
//---
controller::CommandMoveFigure::CommandMoveFigure(std::shared_ptr<model::IFigure> figure, model::Point delta)
  : m_figure{figure}
  , m_delta {delta}
{
}

//-----------------------------------------------------------------------------
/**
  Выполнение команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandMoveFigure::Execute(model::Picture& pic)
{
  m_figure->Move(m_delta);
  pic.Notify();
}

//-----------------------------------------------------------------------------
/**
  Отмена команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandMoveFigure::Unexecute(model::Picture& pic)
{
  m_figure->Move(m_delta * (-1.));
  pic.Notify();
}
