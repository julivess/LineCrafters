#include "CreateRectangleByVerticesTool.h"

#include "../DefaultProperties.h"

//-----------------------------------------------------------------------------
/**
  Создание на основе указателя на контроллер.
  \param editor Указатель на контроллер.
*/
//---
controller::CreateRectangleByVerticesTool::CreateRectangleByVerticesTool(std::shared_ptr<controller::Editor> editor)
  : CreateToolBase{editor}
  , m_fantom{nullptr}
{
}

//-----------------------------------------------------------------------------
/**
  Деструктор. Требуется только для удаления из списка фигур ещё существующего фантома.
*/
//---
controller::CreateRectangleByVerticesTool::~CreateRectangleByVerticesTool()
{
  if (m_fantom)
    m_editor->DeleteFigure(m_fantom);
  m_editor->CancelMultiCommand();
}

//-----------------------------------------------------------------------------
/**
  Если уже задана начальная точка, то операция завершается – создаётся прямоугольник, 
  используя фантом и текущие координаты, после чего состояние начальной точки сбрасывается.
  Если начальная точка не задана, то сохраняется координата нажатия как начальная точка для построения диагонали.
  \param action Данные события.
  \return true, если событие обработано.
*/
//---
bool controller::CreateRectangleByVerticesTool::MousePressEvent(const UserMouseAction & action)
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
  Обработка события перемещения мыши. Замена координат фантома или добавление нового, если его не было.
  \param action Данные события.
*/
//---
bool controller::CreateRectangleByVerticesTool::MouseMoveEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  if (m_fantom)
  {
    m_fantom->SetTopLeft(currentPosition);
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
void controller::CreateRectangleByVerticesTool::CreateFigure(const model::Point & currentPosition)
{
  if (!m_fantom)
  {
    m_editor->BeginMultiCommand();
    auto creationPoint = model::Point{currentPosition.m_x, currentPosition.m_y};
    model::Rectangle rect = model::Rectangle::MakeByCenterAndRightUp(creationPoint, creationPoint);
    m_fantom = std::make_shared<model::Rectangle>(std::move(rect));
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
void controller::CreateRectangleByVerticesTool::DeleteFantom(const model::Point & currentPosition)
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
