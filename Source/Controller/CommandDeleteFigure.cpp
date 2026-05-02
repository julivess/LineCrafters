#include "CommandDeleteFigure.h"

//-----------------------------------------------------------------------------
/**
  Конструктор команды для удаления фигуры по созданной фигуре.
  \param figure Указатель на фигуру.
*/
//---
controller::CommandDeleteFigure::CommandDeleteFigure(std::shared_ptr<model::IFigure> figure)
  : m_figure{figure}
{
}

//-----------------------------------------------------------------------------
/**
  Выполнение команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandDeleteFigure::Execute(model::Picture & pic)
{
  pic.DeleteFigure(m_figure);
}

//-----------------------------------------------------------------------------
/**
  Отмена команды.
  \param pic Ссылка на модель.
*/
//---
void controller::CommandDeleteFigure::Unexecute(model::Picture & pic)
{
  pic.AddFigure(m_figure);
}
