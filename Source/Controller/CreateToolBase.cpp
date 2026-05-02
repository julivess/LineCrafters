#include "CreateToolBase.h"

#include "Snap.h"
#include "../Model/Dot.h"

//-----------------------------------------------------------------------------
/**
  Обновление параметры внешнего вида инструмента.
  \param options Новые параметры внешнего вида.
*/
//---
void controller::CreateToolBase::AppearanceOptionsChanged(const AppearanceOptions & options)
{
  if (auto fantom = GetFantom())
  {
    FantomAppearanceUpdate(options);
  }
}

//-----------------------------------------------------------------------------
/**
  Обновление внешнего вида фантома.
  \param fantom Фантом.
  \param options Новые параметры внешнего вида фантома.
*/
//---
void controller::CreateToolBase::FantomAppearanceUpdate(const AppearanceOptions & options)
{
  auto fantom = GetFantom();
  auto colorFantom = options.m_color;
  colorFantom.m_alpha = properties::c_phantomTransparency;
  fantom->SetColor(colorFantom);
  fantom->SetThickness(options.m_thickness);
}


//-----------------------------------------------------------------------------
/**
  Вспомогательный метод обработки ближайшей точки привязки. Помечает привязанную фигуру. 
  \param event Действие мыши пользователя.
  \return Точка привязки.
*/
//---
model::Point controller::CreateToolBase::ProcessingSnapPoint(const UserMouseAction & event)
{
  model::Point posCursor{event.m_positionX, event.m_positionY};
  auto result = event.m_keyButton != KeyModifierButton::Alt ? GetSnapPoint(posCursor) : std::nullopt;
  m_editor->SetMarkPoint(result);
  return result.value_or(posCursor);
}


//-----------------------------------------------------------------------------
/**
  Вспомогательный метод получения ближайшей точки привязки.
  \param pos Начальная точка.
  \return Точка привязки.
*/
//---
std::optional<model::Point> controller::CreateToolBase::GetSnapPoint(const model::Point & pos)
{
  auto scale = m_editor->GetZoom().m_scale;
  std::vector<model::Point> snapPoints = m_editor->GetSnapVertices();
  return snap::GetSnapPoint(pos, snapPoints, properties::c_defaultSnapRadius / scale);
}



//-----------------------------------------------------------------------------
/**
  Деструктор. Отправляет в метод SetMarkPoint nullopt, чтобы точка притяжения сбросилась.
*/
//---
controller::CreateToolBase::~CreateToolBase()
{
  m_editor->SetMarkPoint(std::nullopt);
}
