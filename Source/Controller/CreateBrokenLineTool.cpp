#include "CreateBrokenLineTool.h"

#include "../DefaultProperties.h"


//-----------------------------------------------------------------------------
/**
  Создание на основе указателя на контроллер.
  \param editor Указатель на контроллер.
*/
//---
controller::CreateBrokenLineTool::CreateBrokenLineTool(std::shared_ptr<Editor> editor)
  : CreateToolBase{editor}
  , m_fantom{nullptr}
{
}

//-----------------------------------------------------------------------------
/**
  Деструктор. Требуется только для удаления из списка фигур ещё существующего фантома.
*/
//---
controller::CreateBrokenLineTool::~CreateBrokenLineTool()
{
  if (m_fantom)
    m_editor->DeleteFigure(m_fantom);
  m_editor->CancelMultiCommand();
}

//-----------------------------------------------------------------------------
/**
  Обработка события нажатия кнопки мыши. При первом нажатии мыши создаётся новый фантом ломаной,
  в который добавляется первая точка. Если фантом уже существует и нажата левая кнопка,
  добавляется новая точка к фантомной ломаной, после чего модель уведомляется об изменениях.
  Если нажата правая кнопка, завершается создание ломаной: фантом удаляется из модели, его
  параметры внешнего вида изменяются, и он добавляется как готовая фигура.
  \param action Данные события.
*/
//---
bool controller::CreateBrokenLineTool::MousePressEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  switch (action.m_mouseButton)
  {
    case MouseButton::Left:
      AddVertex(currentPosition);
      return true;
    case MouseButton::Right:
      RemoveVertex(currentPosition);
      return true;
    case MouseButton::Middle:
      СreateFigure();
      return true;
    default:
      return false;
  }
}

//-----------------------------------------------------------------------------
/**
  Обработка события перемещения мыши. Если фантом ломаной существует,
  обновляет его последнюю вершину текущей позицией курсор, затем уведомляет модель.
  \param action Данные события.
*/
//---
bool controller::CreateBrokenLineTool::MouseMoveEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  if (m_fantom)
  {
    m_fantom->SetVertex(m_fantom->GetVerticesCount() - 1, currentPosition);
    m_editor->NotifyModel();
  }
  return true;
}

//-----------------------------------------------------------------------------
/**
  Добавление новой вершины или если фантом еще не создан - создание фантома с начальными координатами,
  переданными в метод.
  \param currentPosition Текущая позиция.
*/
//---
void controller::CreateBrokenLineTool::AddVertex(const model::Point & currentPosition)
{
  if (!m_fantom)
  {
    m_editor->BeginMultiCommand();
    m_fantom = std::make_shared<model::BrokenLine>(std::vector<model::Point>{currentPosition, currentPosition});
    FantomAppearanceUpdate(m_editor->GetCurrentAppearanceOptions());
    m_fantom->SetAvailableSnap(false);
    m_editor->AddFigure(m_fantom);
  }
  else
  {
    m_fantom->PushVertex(currentPosition);
    m_editor->NotifyModel();
  }
}

//-----------------------------------------------------------------------------
/**
  Удаление последней вершины или, если осталось меньше одной вершины - удаление фантома.
  \param currentPosition Текущая позиция.
*/
//---
void controller::CreateBrokenLineTool::RemoveVertex(const model::Point & currentPosition)
{
  if (!m_fantom)
  {
    return;
  }
  const auto & vertices = m_fantom->GetVertices();
  if (vertices.size() > 1)
  {
    m_fantom->PopVertex();
    m_fantom->SetVertex(m_fantom->GetVerticesCount() - 1, currentPosition);
    m_editor->NotifyModel();
  }
  else
  {
    DeleteFantom();
    m_editor->NotifyModel();
  }
}

//-----------------------------------------------------------------------------
/**
  Создание новой фигуры из фантома. Сбросить фантом. Если количество вершин меньше
  двух, то в модель ничего не добавляется и сбрасывается фантом.
  \param currentPosition Текущая позиция.
*/
//---
void controller::CreateBrokenLineTool::СreateFigure()
{
  if (!m_fantom)
  {
    return;
  }
  if (m_fantom->GetVerticesCount() <= 2)
    DeleteFantom();
  if (m_fantom)
  {
    m_fantom->PopVertex();
    m_fantom->SetColor(m_editor->GetCurrentAppearanceOptions().m_color);
    m_fantom->SetAvailableSnap(true);
    m_fantom.reset();
    m_editor->NotifyModel();
    m_editor->EndMultiCommand();
  }
}


//-----------------------------------------------------------------------------
/**
  Удаление фантома из модели и сброс указателя на фантома.
*/
//---
void controller::CreateBrokenLineTool::DeleteFantom()
{
  m_editor->DeleteFigure(m_fantom);
  m_fantom.reset();
  m_editor->CancelMultiCommand();
}
