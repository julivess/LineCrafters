#include "CreateDotTool.h"

#include "../DefaultProperties.h"

//-----------------------------------------------------------------------------
/**
  Создание на основе указателя на контроллер.
  \param editor Указатель на контроллер.
*/
//---
controller::CreateDotTool::CreateDotTool(std::shared_ptr<controller::Editor> editor)
  : CreateToolBase{editor}
{
  CreateFantom({properties::c_defaultXDotCreation, properties::c_defaultYDotCreation});
}

//-----------------------------------------------------------------------------
/**
  Деструктор. Требуется только для удаления из списка фигур ещё существующего фантома.
*/
//---
controller::CreateDotTool::~CreateDotTool()
{
  if (m_fantom)
    m_editor->DeleteFigure(m_fantom);
  m_editor->CancelMultiCommand();
}

//-----------------------------------------------------------------------------
/**
  Обработка события нажатия кнопки мыши. Создание и добавление точки в модель по координатам фантома.
  \param action Данные события.
*/
//---
bool controller::CreateDotTool::MousePressEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  if (action.m_mouseButton != MouseButton::Left)
    return false;

  m_fantom->SetColor(m_editor->GetCurrentAppearanceOptions().m_color);
  m_fantom->SetAvailableSnap(true);
  m_fantom.reset();
  m_editor->EndMultiCommand();
  CreateFantom(currentPosition);
  return true;
}

//-----------------------------------------------------------------------------
/**
  Обработка события перемещения мыши. Замена координат фантома или добавление нового, если его не было.
  \param action Данные события.
*/
//---
bool controller::CreateDotTool::MouseMoveEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  if (m_fantom)
  {
    m_fantom->SetX(currentPosition.m_x);
    m_fantom->SetY(currentPosition.m_y);
    m_editor->NotifyModel();
  }
  return true;
}

//-----------------------------------------------------------------------------
/**
  Создание фантома на основе точки на плоскости.
  \param pos Точка, где нужно создать фантом.
*/
//---
void controller::CreateDotTool::CreateFantom(const model::Point & pos)
{
  m_fantom = std::make_shared<model::Dot>(pos.m_x, pos.m_y);
  FantomAppearanceUpdate(m_editor->GetCurrentAppearanceOptions());
  m_editor->BeginMultiCommand();
  m_editor->AddFigure(m_fantom);
  m_fantom->SetAvailableSnap(false);
}
