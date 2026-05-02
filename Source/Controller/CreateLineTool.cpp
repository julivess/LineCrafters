#include "CreateLineTool.h"

#include "../DefaultProperties.h"

//-----------------------------------------------------------------------------
/**
  Создание на основе указателя на контроллер.
  \param editor Указатель на контроллер.
*/
//---
controller::CreateLineTool::CreateLineTool(std::shared_ptr<Editor> editor)
  : CreateToolBase{editor}
  , m_fantom{nullptr}
{
}

//-----------------------------------------------------------------------------
/**
  Деструктор. Требуется только для удаления из списка фигур ещё существующего фантома.
*/
//---
controller::CreateLineTool::~CreateLineTool()
{
  if (m_fantom)
    m_editor->DeleteFigure(m_fantom);
  m_editor->CancelMultiCommand();
}

//-----------------------------------------------------------------------------
/**
  Обработка события нажатия кнопки мыши. Создание и добавление отрезка в модель, затем удаление
  фантома из модели и обнуление указателей.
  \param action Данные события.
*/
//---
bool controller::CreateLineTool::MousePressEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  switch (action.m_mouseButton)
  {
    case MouseButton::Left:
      CreateFigure(currentPosition);
      return true;
    case MouseButton::Right:
      DeleteFantom(currentPosition);
      return true;
    default:
      return false;
  }
}

//-----------------------------------------------------------------------------
/**
  Обработка события перемещения мыши. Удаление предыдущего фантома из модели и после создание нового.
  \param action Данные события.
*/
//---
bool controller::CreateLineTool::MouseMoveEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  if (m_fantom)
  {
    m_fantom->SetEndPoint(currentPosition);
    m_editor->NotifyModel();
  }
  return true;
}

//-----------------------------------------------------------------------------
/**
  Создание фантома или добавление новой фигуры, созданной от фантома.
  \param currentPosition Текущая позиция.
*/
//---
void controller::CreateLineTool::CreateFigure(const model::Point & currentPosition)
{
  if (!m_fantom)
  {
    m_editor->BeginMultiCommand();
    auto creationPoint = model::Point{currentPosition.m_x, currentPosition.m_y};
    m_fantom = std::make_shared<model::Line>(creationPoint, creationPoint);
    FantomAppearanceUpdate(m_editor->GetCurrentAppearanceOptions());
    m_fantom->SetAvailableSnap(false);
    m_editor->AddFigure(m_fantom);
  }
  else
  {
    m_fantom->SetColor(m_editor->GetCurrentAppearanceOptions().m_color);
    m_fantom->SetAvailableSnap(true);
    m_fantom.reset();
    m_editor->NotifyModel();
    m_editor->EndMultiCommand();
  }
}

//-----------------------------------------------------------------------------
/**
  Удаление фантома, если он есть.
  \param currentPosition Текущая позиция.
*/
//---
void controller::CreateLineTool::DeleteFantom(const model::Point & currentPosition)
{
  if (!m_fantom)
  {
    return;
  }
  else
  {
    m_editor->DeleteFigure(m_fantom);
    m_fantom.reset();
    m_editor->NotifyModel();
  }
}
