#include "SelectedGroupTool.h"

#include <algorithm>
#include <vector>

#include "../Model/FigureGabaritGetter.h"

//-----------------------------------------------------------------------------
/**
  Создание на основе ссылки на контроллер и ссылки на контейнер.
  \param editor Ссылка на контроллер.
  \param selected Ссылка на контейнер.
*/
//---
controller::SelectedGroupTool::SelectedGroupTool(
  controller::Editor & editor, std::unordered_map<std::shared_ptr<model::IFigure>, std::shared_ptr<model::Rectangle>> & selected)
  : m_editor{editor}
  , m_fantomRect{nullptr}
  , m_selected{selected}
{
}


//-----------------------------------------------------------------------------
/**
  /// Деструктор. Удаляет из модели оставшиеся границы и фантом.
*/
//---
controller::SelectedGroupTool::~SelectedGroupTool()
{
  for (auto & figure : m_selected)
    m_editor.DeselectFigure(figure.first);
  if (m_fantomRect)
    m_editor.DeleteFigure(m_fantomRect);
  m_editor.EndMultiCommand();
}


//-----------------------------------------------------------------------------
/**
  Обработка события нажатия кнопки мыши. Очистка массивов границ и инициализация начальной точки.
  \param action Данные события.
*/
//---
bool controller::SelectedGroupTool::MousePressEvent(const UserMouseAction & action)
{
  if (action.m_mouseButton != MouseButton::Left)
    return false;

  m_editor.BeginMultiCommand();
  auto pointAction = model::Point{action.m_positionX, action.m_positionY};
  m_fantomRect = std::make_shared<model::Rectangle>(model::Rectangle::MakeByVertices(pointAction, pointAction));
  m_fantomRect->SetColor(options::c_frameColor);
  m_fantomRect->SetThickness(options::c_frameThickness);
  m_fantomRect->SetAvailableSnap(false);
  m_editor.AddFigure(m_fantomRect);
  return true;
}


//-----------------------------------------------------------------------------
/**
  Обработка события движения мыши. Изменение или добавление фантома в модель.
  \param action Данные события.
*/
//---
bool controller::SelectedGroupTool::MouseMoveEvent(const UserMouseAction & action)
{
  if (m_fantomRect)
  {
    m_fantomRect->SetBottomRight(model::Point{action.m_positionX, action.m_positionY});
    m_editor.NotifyModel();
  }
  return true;
}


//-----------------------------------------------------------------------------
/**
  Обработка события отпускания кнопки мыши. Удаление фантома и добавление границ фигур в модель.
  \param action Данные события.
*/
//---
bool controller::SelectedGroupTool::MouseReleaseEvent(const UserMouseAction & action)
{
  if (!m_fantomRect)
    return false;

  if (action.m_keyButton != KeyModifierButton::Ctrl)
  {
    for (auto & figure : m_selected)
      m_editor.DeselectFigure(figure.first);
    m_selected.clear();
  }

  if (m_fantomRect)
  {
    m_editor.DeleteFigure(m_fantomRect);
    InitialFigureGabarits({m_fantomRect->GetTopLeft(), m_fantomRect->GetBottomRight()});
    m_fantomRect.reset();
  }
  m_editor.EndMultiCommand();
  return true;
}


//-----------------------------------------------------------------------------
/**
  Вспомогательный метод заполнения массива границ выбранных фигур.
  Посетитель проходит по всем фигурам модели и те, которые пересекаются с выделенным прямоугольником
  добавляются в массив габаритов.
*/
//---
void controller::SelectedGroupTool::InitialFigureGabarits(model::Rect rect)
5{
  auto isGabarit = [this](const std::shared_ptr<model::IFigure> & figure)
  {
    return std::any_of(m_selected.begin(), m_selected.end(),
                       [&figure](auto & keyValuePair) { return keyValuePair.second == figure; });
  };

  /// Фильтрация фигур - отбрасываются рамки и невыделенные фигуры
  std::vector<std::shared_ptr<model::IFigure>> toSelect;
  for (auto & figure : m_editor.GetModelFigures())
  {
    model::FigureGabaritGetter visitor;
    figure->Accept(visitor);
    auto figureGabarits = visitor.GetGabarits();
    if (rect.IsIntersect(figureGabarits) && !isGabarit(figure) && !m_selected.contains(figure))
      toSelect.emplace_back(figure);
  }
  for (const auto & figure : toSelect)
  {
    m_editor.SelectFigure(figure);
  }
}
