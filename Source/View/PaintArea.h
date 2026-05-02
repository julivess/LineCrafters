#pragma once

#include <QWidget>

#include "../Primitives/IPrimitive.h"
#include "IModelObserver.h"
#include "../Model/Point.h"

class LineCrafters;
namespace view
{

////////////////////////////////////////////////////////////////////////////////
//
/// Область для рисования.
/**
  Класс реализует возможность рисования графических элеметов с помощью QPainter.
 */
////////////////////////////////////////////////////////////////////////////////
class PaintArea : public QWidget,
                  public view::IModelObserver
{
  Q_OBJECT
private:
  std::vector<std::shared_ptr<model::IFigure>> m_figures; ///< Вектор фигур, которые нужно отрисовать.
  LineCrafters & m_lineCrafters;                          ///< ссылка на LineCrafters

  /// Приведение позиции по данным масштаба
  QPointF PositionTransform(QPointF);

public:
  /// Конструктор.
  PaintArea(LineCrafters & line_crafters, QWidget * parent = nullptr);

  /// Обновляет набор фигур для отрисовки.
  virtual void Update(const std::vector<std::shared_ptr<model::IFigure>> & otherFigures) override;

protected:
  /// Отрисовка виджета.
  virtual void paintEvent(QPaintEvent * event) override;
  /// Событие обработки нажатия мыши.
  virtual void mousePressEvent(QMouseEvent * event) override;
  /// Обработка движения курсора.
  virtual void mouseMoveEvent(QMouseEvent * event) override;
  /// Событие обработки отпускания мыши.
  virtual void mouseReleaseEvent(QMouseEvent * event) override;
  /// Обработка прокрутки колеса мыши.
  virtual void wheelEvent(QWheelEvent * event) override;
};

} // namespace view
