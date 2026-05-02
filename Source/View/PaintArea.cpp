#include "PaintArea.h"

#include <QEnterEvent>
#include <QPainter>

#include "../AppearanceOptions.h"
#include "../DefaultProperties.h"
#include "../LineCrafters.h"
#include "QtPainter.h"
#include "Utils.h"

namespace impl
{

/// Метод определения кнопки мыши.
MouseButton InitMouseButton(Qt::MouseButtons mouseButton)
{
  if (mouseButton == Qt::LeftButton)
    return MouseButton::Left;
  else if (mouseButton == Qt::RightButton)
    return MouseButton::Right;
  else if (mouseButton == Qt::MiddleButton)
    return MouseButton::Middle;
  else
    return MouseButton::Unknown;
}

/// Метод определения кнопки клавиатуры.
KeyModifierButton InitKeyButton(Qt::KeyboardModifiers keyButton)
{
  if (keyButton == Qt::ControlModifier)
    return KeyModifierButton::Ctrl;
  if (keyButton == Qt::AltModifier)
    return KeyModifierButton::Alt;
  else
    return KeyModifierButton::None;
}

} // namespace impl

//-----------------------------------------------------------------------------
/**
  Инициализирует область для рисования, устанавливая автозаполнение фона.
  \param parent Родительский виджет, по умолчанию nullptr.
 */
//---
view::PaintArea::PaintArea(LineCrafters & line_crafters, QWidget * parent)
  : QWidget(parent)
  , m_lineCrafters(line_crafters)
{
  setMouseTracking(true);
  setAutoFillBackground(true);
  QPalette pal = palette();
  pal.setColor(QPalette::Window, Qt::white);
  setPalette(pal);
}

//-----------------------------------------------------------------------------
/**
  Вспомогательный метод преобразования координат 
  \param position позиция мыши.
*/
//---
QPointF view::PaintArea::PositionTransform(QPointF position)
{
  double camPositionX = m_lineCrafters.GetEditor()->GetZoom().m_camPosition.m_x;
  double camPositionY = m_lineCrafters.GetEditor()->GetZoom().m_camPosition.m_y;
  const QPointF camPos = {camPositionX, camPositionY};
  const double scale = m_lineCrafters.GetEditor()->GetZoom().m_scale;

  return QPointF{(position.x() - camPos.x()) / scale, (position.y() - camPos.y()) / scale};
}

//-----------------------------------------------------------------------------
/**
  Переопределяет метод paintEvent для реализации рисования.
  Cоздаётся QPainter, который используется для рисования. Виджет заливается белым цветом.
  \param event Событие перерисовки.
 */
//---
void view::PaintArea::paintEvent(QPaintEvent * event)
{
  Q_UNUSED(event);
  QPainter painter(this);
  double scale = m_lineCrafters.GetEditor()->GetZoom().m_scale;
  double positionX = m_lineCrafters.GetEditor()->GetZoom().m_camPosition.m_x;
  double positionY = m_lineCrafters.GetEditor()->GetZoom().m_camPosition.m_y;
  painter.translate(QPointF{positionX, positionY});
  painter.scale(scale, scale);
  painter.setBrush(QBrush(Qt::red, Qt::SolidPattern));
  view::QtPainter qtPainter(painter);
  for (const auto & figure : m_figures)
  {
    painter.setPen(view::CreateQPenByFigure(*figure));
    for (const auto & primitive : figure->GetPrimitives())
    {
      primitive->draw(qtPainter);
    }
  }
}

//-----------------------------------------------------------------------------
/**
  Метод принимает вектор фигур, полученных из модели, и заменяет им внутренний вектор
  фигур, используемых для отрисовки в виджете PaintArea. После обновления вызывается метод
  update(), который начинает перерисовку виджета.
  \param otherFigures Вектор умных указателей на объекты IFigure.
 */
//---
void view::PaintArea::Update(const std::vector<std::shared_ptr<model::IFigure>> & otherFigures)
{
  m_figures = otherFigures;
  update();
}

//-----------------------------------------------------------------------------
/**
  Обработка движения курсора. Посылает сигнал с координатами мыши.
  \param event Событие мыши.
 */
//---
void view::PaintArea::mouseMoveEvent(QMouseEvent * event)
{
  const QPointF widgetPos = event->position();
  double scale = m_lineCrafters.GetEditor()->GetZoom().m_scale;
  double positionX = m_lineCrafters.GetEditor()->GetZoom().m_camPosition.m_x;
  double positionY = m_lineCrafters.GetEditor()->GetZoom().m_camPosition.m_y;
  const QPointF modelPos = (widgetPos - QPointF{positionX, positionY}) / scale;
  UserMouseAction action(modelPos.x(), modelPos.y(), MouseButton::Unknown, impl::InitKeyButton(event->modifiers()));
  m_lineCrafters.MouseMoveEvent(action);
}

//-----------------------------------------------------------------------------
/**
  Обработка движения курсора. Посылает сигнал с координатами мыши.
  \param event Событие мыши.
 */
//---
void view::PaintArea::mousePressEvent(QMouseEvent * event)
{
  QPointF eventPosition = event->position();
  QPointF transform_pos = PositionTransform(eventPosition);
  UserMouseAction action(transform_pos.x(), transform_pos.y(), impl::InitMouseButton(event->button()),
                         impl::InitKeyButton(event->modifiers()));
  m_lineCrafters.MousePressEvent(action);
}

//-----------------------------------------------------------------------------
/**
  Обработка движения курсора. Посылает сигнал с координатами мыши.
  \param event Событие мыши.
 */
//---
void view::PaintArea::mouseReleaseEvent(QMouseEvent * event)
{
  UserMouseAction action(event->position().x(), event->position().y(), impl::InitMouseButton(event->button()),
                         impl::InitKeyButton(event->modifiers()));
  m_lineCrafters.MouseReleaseEvent(action);
}

//-----------------------------------------------------------------------------
/**
  Обработка движения курсора. Посылает сигнал с координатами мыши.
  \param event Событие мыши.
 */
//---
void view::PaintArea::wheelEvent(QWheelEvent * event)
{
  QPointF eventPosition = event->position();
  QPointF transform_pos = PositionTransform(eventPosition);
  UserWheelAction action(transform_pos.x(), transform_pos.y(), impl::InitMouseButton(event->button()),
                         impl::InitKeyButton(event->modifiers()), event->angleDelta().y());
  m_lineCrafters.MouseWheelEvent(action);
}
