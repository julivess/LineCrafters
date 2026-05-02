#include "MoveTool.h"

#include "../Model/Constants.h"
#include "Editor.h"
//-----------------------------------------------------------------------------
/**
  Создание на основе указателя на контроллер.
  \param editor Указатель на контроллер.
*/
//---
controller::MoveTool::MoveTool(std::shared_ptr<Editor> editor)
  : m_editor{editor}
{
}

//-----------------------------------------------------------------------------
/**
  Обработка события нажатия кнопки мыши. Создание фантома группы
  \param action Данные события.
*/
//---
bool controller::MoveTool::MousePressEvent(const UserMouseAction & event)
{
  if (event.m_mouseButton != MouseButton::Left || !InsideFrame({event.m_positionX, event.m_positionY}))
    return false;

  m_fantom.clear();
  m_editor->BeginMultiCommand();
  for (auto && [figure, figureFrame] : m_editor->GetSelectedGroup())
  {
    m_fantom.push_back(figure->Clone());
    m_fantom.push_back(figureFrame->Clone());
  }
  for (const auto & figure : m_fantom)
    m_editor->AddFigure(figure);

  m_currentPosition = {event.m_positionX, event.m_positionY};
  return true;
}

//-----------------------------------------------------------------------------
/**
  Обработка события перемещения мыши. 
  \param action Данные события.
*/
//---
bool controller::MoveTool::MouseMoveEvent(const UserMouseAction & event)
{
  if (!m_currentPosition)
    return false;

  model::Point newPosition{event.m_positionX, event.m_positionY};
  auto delta = newPosition - m_currentPosition.value();
  m_editor->MoveSelectedFigures(delta);
  m_currentPosition = newPosition;
  m_editor->NotifyModel();
  return true;
}

//-----------------------------------------------------------------------------
/**
  Обработка события отпускания мыши.
  \param action Данные события.
*/
//---
bool controller::MoveTool::MouseReleaseEvent(const UserMouseAction & event)
{
  if (!m_currentPosition)
    return false;

  m_currentPosition = std::nullopt;

  for (const auto & figure : m_fantom)
    m_editor->DeleteFigure(figure);

  m_fantom.clear();
  m_editor->EndMultiCommand();
  return true;
}

//-----------------------------------------------------------------------------
/**
  Определяет, находится ли курсор внутри выделенной группы фигур
  \param position позиция мыши
*/
//---
bool controller::MoveTool::InsideFrame(const model::Point & position) const
{
  bool res = false;
  for (auto && [figure, figureFrame] : m_editor->GetSelectedGroup())
    res |= PointInsideRect(position, *figureFrame);
  return res;
}

//-----------------------------------------------------------------------------
/**
  Метод определяет, находится ли точка внутри прямоугольника
  \param point точка.
  \rect прямоугольник
*/
//---
bool controller::MoveTool::PointInsideRect(const model::Point & point, const model::Rectangle & rect) const
{
  model::Point topLeft = rect.GetTopLeft();
  model::Point bottomRight = rect.GetBottomRight();

  float left = std::min(topLeft.m_x, bottomRight.m_x);
  float right = std::max(topLeft.m_x, bottomRight.m_x);
  float top = std::min(topLeft.m_y, bottomRight.m_y);
  float bottom = std::max(topLeft.m_y, bottomRight.m_y);

  return (IsGreater(point.m_x, left) || IsEqual(point.m_x, left)) && (IsLess(point.m_x, right) ||
         IsEqual(point.m_x, right)) && (IsGreater(point.m_y, top) || IsEqual(point.m_y, top)) && (IsLess(point.m_y, bottom) ||
         IsEqual(point.m_y, bottom));
}
