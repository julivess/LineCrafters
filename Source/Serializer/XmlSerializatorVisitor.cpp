#include "XmlSerializatorVisitor.h"

#include "UtilitiesXml.h"

//-----------------------------------------------------------------------------
/**
  Сериализует объект точка и добавляет в m_writer
  \param dot объект точка
 */
//---
void XmlSerializatorVisitor::Visit(const model::Dot & dot)
{
  FigureToXml(dot, serializer::c_typeDot);
  SerializePoint(model::Point{dot.GetX(), dot.GetY()}, serializer::c_position);
  m_writer.writeEndElement();
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект линия и добавляет в m_writer
  \param line объект точка
 */
//---
void XmlSerializatorVisitor::Visit(const model::Line & line)
{
  FigureToXml(line, serializer::c_typeLine);
  SerializePoint(line.GetBeginPoint(), serializer::c_beginPointName);
  SerializePoint(line.GetEndPoint(), serializer::c_endPointName);
  m_writer.writeEndElement();
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект rect и добавляет в m_writer
  \param rect объект точка
 */
//---
void XmlSerializatorVisitor::Visit(const model::Rectangle & rect)
{
  FigureToXml(rect, serializer::c_typeRect);
  SerializePoint(rect.GetTopLeft(), serializer::c_topLeftPointName);
  SerializePoint(rect.GetBottomRight(), serializer::c_bottomRightPointName);
  m_writer.writeEndElement();
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект broken и добавляет в m_writer
  \param rect объект ломаная
 */
//---
void XmlSerializatorVisitor::Visit(const model::BrokenLine & broken)
{
  FigureToXml(broken, serializer::c_typeBroken);
  m_writer.writeStartElement(serializer::c_vertices);

  for (const auto & vertex : broken.GetVertices())
  {
    SerializePoint(vertex, serializer::c_vertex);
  }
  m_writer.writeEndElement();
  m_writer.writeEndElement();
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект точка и добавляет в m_writer
  \param point объект точка
 */
//---
void XmlSerializatorVisitor::SerializePoint(const model::Point & point, const QString & point_name)
{
  m_writer.writeStartElement(point_name);
  m_writer.writeTextElement(serializer::c_x, QString::number(point.m_x));
  m_writer.writeTextElement(serializer::c_y, QString::number(point.m_y));
  m_writer.writeEndElement();
}

//-----------------------------------------------------------------------------
/**
  Сериализует цвет и добавляет в m_writer
  \param point объект точка
 */
//---
void XmlSerializatorVisitor::SerializerColor(const model::Color & color)
{
  m_writer.writeStartElement(serializer::c_color);
  m_writer.writeTextElement(serializer::c_red, QString::number(color.m_red));
  m_writer.writeTextElement(serializer::c_green, QString::number(color.m_green));
  m_writer.writeTextElement(serializer::c_blue, QString::number(color.m_blue));
  m_writer.writeTextElement(serializer::c_alpha, QString::number(color.m_alpha));
  m_writer.writeEndElement();
}

//-----------------------------------------------------------------------------
/**
  Создает открывающий тег XML-элемента с именем figure,
	начинает новый уровень вложенности и добавляет новый вложенный атрибут с типом фиругы
  \param dot объект точка
 */
//---
void XmlSerializatorVisitor:: FigureToXml(const model::IFigure& figure, const QString & type_figure)
{
  m_writer.writeStartElement(serializer::c_figure);
  m_writer.writeAttribute(serializer::c_typeFigure, type_figure);
  SerializerColor(figure.GetColor());
  m_writer.writeTextElement(serializer::c_thickness, QString::number(figure.GetThickness()));
}
