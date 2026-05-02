#pragma once

#include <QString>
#include <QXmlStreamWriter>

#include "../Model/Dot.h"
#include "../Model/IFigureVisitor.h"
#include "../Model/Line.h"
#include "../Model/Rectangle.h"
#include "../Model/BrokenLine.h"
#include "UtilitiesXml.h"

////////////////////////////////////////////////////////////////////////////////
//
///  Класс реализует интерфейс посетителя (IFigureVisitor)
/**
   Реализован посетитель для сериализации фигур в XML-формат
	 сохраняет результат сериализации в виде json-массива
*/
////////////////////////////////////////////////////////////////////////////////
class XmlSerializatorVisitor : public model::IFigureVisitor
{
public:
  /// Конструктор по умолчанию
  XmlSerializatorVisitor(QXmlStreamWriter & writer)
    : m_writer{writer}
  {
  }
  /// Сериализация точки
  virtual void Visit(const model::Dot & dot) override;
  /// Сериализация объекта линия
  virtual void Visit(const model::Line & line) override;
  /// Сериализация объекта прямоугольник
  virtual void Visit(const model::Rectangle & rect) override;
  /// Сериализация объекта ломаная
  virtual void Visit(const model::BrokenLine & broken) override;

private:
  /// Сериализаци точки Point
  void SerializePoint(const model::Point & point, const QString & point_name);
  /// Сериализация цвета Color
  void SerializerColor(const model::Color & color);
  // Вспомогательный метод для работы сериализации
  void FigureToXml(const model::IFigure& figure, const QString & type_figure);
  QXmlStreamWriter & m_writer; ///< Поток для записи  
};
