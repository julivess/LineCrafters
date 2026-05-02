#include "CreateRectangleByCenterRightUpTool.h"

#include "../DefaultProperties.h"

//-----------------------------------------------------------------------------
/**
  Создание на основе указателя на контроллер.
  \param editor Указатель на контроллер.
*/
//---
controller::CreateRectangleByCenterRightUpTool::CreateRectangleByCenterRightUpTool(std::shared_ptr<controller::Editor> editor)
  : CreateToolBase{editor}
  , m_fantom{nullptr}
{
}

//-----------------------------------------------------------------------------
/**
  Деструктор. Требуется только для удаления из списка фигур ещё существующего фантома.
*/
//---
controller::CreateRectangleByCenterRightUpTool::~CreateRectangleByCenterRightUpTool()
{
  if (m_fantom)
    m_editor->DeleteFigure(m_fantom);
  m_editor->CancelMultiCommand();
}

//-----------------------------------------------------------------------------
/**
  Обработка события нажатия кнопки мыши. Если центр уже задан, то считается, что операция завершена – 
  создаётся новый прямоугольник, используя фантом, и затем состояние центра сбрасывается.
  Если центр не задан, то сохраняется позиция нажатия как центр прямоугольника.
  \param action Данные события.
  \return true, если событие обработано.
*/
//---
bool controller::CreateRectangleByCenterRightUpTool::MousePressEvent(const UserMouseAction & action)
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
bool controller::CreateRectangleByCenterRightUpTool::MouseMoveEvent(const UserMouseAction & action)
{
  model::Point currentPosition(ProcessingSnapPoint(action));
  if (m_fantom)
  {
    model::Point bottomLeft(2 * m_fantom->GetCenter().m_x - currentPosition.m_x,
                            2 * m_fantom->GetCenter().m_y - currentPosition.m_y);
    double left = std::min(currentPosition.m_x, bottomLeft.m_x);
    double right = std::max(currentPosition.m_x, bottomLeft.m_x);
    double top = std::max(currentPosition.m_y, bottomLeft.m_y);
    double bottom = std::min(currentPosition.m_y, bottomLeft.m_y);

    m_fantom->SetBottomRight(model::Point{right, bottom});
    m_fantom->SetTopLeft(model::Point{left, top});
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
void controller::CreateRectangleByCenterRightUpTool::CreateFigure(const model::Point & currentPosition)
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
void controller::CreateRectangleByCenterRightUpTool::DeleteFantom(const model::Point & currentPosition)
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

