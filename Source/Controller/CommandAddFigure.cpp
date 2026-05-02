#include "CommandAddFigure.h"

//-----------------------------------------------------------------------------
/**
  Конструктор команды для добавления фигуры по созданной фигуре.
  \param figure Указатель на фигуру.
*/
//---
controller::CommandAddFigure::CommandAddFigure(std::shared_ptr<model::IFigure> figure)
  : m_figure{figure}
{
}

//-----------------------------------------------------------------------------
/**
  Выполнение команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandAddFigure::Execute(model::Picture & pic)
{
  pic.AddFigure(m_figure);
}

//-----------------------------------------------------------------------------
/**
  Отмена команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandAddFigure::Unexecute(model::Picture & pic)
{
  pic.DeleteFigure(m_figure);
}
