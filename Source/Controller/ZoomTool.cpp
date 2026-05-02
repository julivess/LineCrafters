#include "ZoomTool.h"

#include <algorithm>

#include "../Controller/Editor.h"


//-----------------------------------------------------------------------------
/**
  Обработка события нажатия кнопки мыши 
 */
//---
bool controller::ZoomTool::MousePressEvent(const UserMouseAction & event)
{
  if (event.m_mouseButton != MouseButton::Right)
    return false;
  m_currentPosition = {event.m_positionX, event.m_positionY};
  return true;
}


//-----------------------------------------------------------------------------
/**
  Обработка события движения мыши
 */
//---
bool controller::ZoomTool::MouseMoveEvent(const UserMouseAction & event)
{
  if (!m_currentPosition)
    return false;
  model::Point delta = m_currentPosition.value() - model::Point{event.m_positionX, event.m_positionY};
  controller::Zoom currentZoom = m_editor->GetZoom();
  model::Point currentCamPosition = currentZoom.m_camPosition;
  currentZoom.m_camPosition.m_x -= delta.m_x * currentZoom.m_scale;
  currentZoom.m_camPosition.m_y -= delta.m_y * currentZoom.m_scale;
  m_editor->SetZoom(currentZoom);
  m_currentPosition = model::Point{event.m_positionX, event.m_positionY};
  m_editor->NotifyModel();
  return true;
}


//-----------------------------------------------------------------------------
/**
  Обработка события прокрутки колесика мыши 
 */
//---
bool controller::ZoomTool::WheelEvent(const UserWheelAction & event)
{
  const double deltaFactor = (event.m_angleDeltaY > 0) ? 1.1 : 0.9;
  ZoomMain(deltaFactor, {event.m_positionX, event.m_positionY});
  return true;
}


//-----------------------------------------------------------------------------
/**
  Обработка события отпускания кнопки мыши
 */
//---
bool controller::ZoomTool::MouseReleaseEvent(const UserMouseAction & event)
{
  if (!m_currentPosition)
    return false;
  m_currentPosition = std::nullopt;
  return true;
}

//-----------------------------------------------------------------------------
/**
  Задает исходный масштаб 
 */
//---
void controller::ZoomTool::ZoomReset()
{
  double scale = scale::c_defaultScale;
  double camPositionX = scale::c_defaultCamPosition;
  double camPositionY = scale::c_defaultCamPosition;
  m_editor->SetZoom(Zoom{scale, camPositionX, camPositionY});
}

//-----------------------------------------------------------------------------
/**
  Масштабирует графическую область относительно заданной позиции
  \param scale коэфициент приближения
  \param mouse_pos позиция, относительно которой происходит смещение
 */
//---
void controller::ZoomTool::ZoomMain(double scale, const QPointF & mousePos)
{
  const double oldScale = m_editor->GetZoom().m_scale;
  const QPointF oldCamPos = {m_editor->GetZoom().m_camPosition.m_x, m_editor->GetZoom().m_camPosition.m_y};
  const QPointF modelPosition = (mousePos - oldCamPos) / oldScale;
  double newScale = std::clamp(oldScale * scale, scale::c_minScale, scale::c_maxScale);
  const QPointF newCentr = modelPosition * newScale;
  const QPointF newCamPos = mousePos - newCentr;
  m_editor->SetZoom(Zoom{newScale, newCamPos.x(), newCamPos.y()});
}
