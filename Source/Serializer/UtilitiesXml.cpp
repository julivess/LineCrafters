#include "UtilitiesXml.h"

#include <vector>

#include "Utilities.h"

//------------------------------------------------------------------------------
/**
Дессериализует точку (Dot) из XML-представления
\param xml входной поток содержащий объект точки
*/
//---
std::shared_ptr<model::IFigure> DotFromXml(QXmlStreamReader & xml)
{
  auto dot = std::make_shared<model::Dot>(0., 0.);
  while (xml.readNextStartElement())
  {
    FigureFromXml(dot, xml);
    if (xml.tokenType() != QXmlStreamReader::StartElement)
      continue;
    if (xml.name().toUtf8() == serializer::c_position)
    {
      auto position = PointFromXml(xml);
      dot->SetX(position.m_x);
      dot->SetY(position.m_y);
    }
    else
      xml.skipCurrentElement();
  }
  return dot;
}

//------------------------------------------------------------------------------
/**
Дессериализует линию (Line) из XML-представления
\param xml входной поток содержащий объект линия
*/
//---
std::shared_ptr<model::IFigure> LineFromXml(QXmlStreamReader & xml)
{
  auto line = std::make_shared<model::Line>(model::Point{0., 0.}, model::Point{0., 0.});
  while (xml.readNextStartElement())
  {
    FigureFromXml(line, xml);
    if (xml.tokenType() != QXmlStreamReader::StartElement)
      continue;
    if (xml.name().toUtf8() == serializer::c_beginPointName)
      line->SetBeginPoint(PointFromXml(xml));
    else if (xml.name().toUtf8() == serializer::c_endPointName)
      line->SetEndPoint(PointFromXml(xml));
    else
      xml.skipCurrentElement();
  }
  return line;
}

//------------------------------------------------------------------------------
/**
Дессериализует прямоугольника (Rectangle) из XML-представления
\param xml входной поток содержащий объект прямоугольника
*/
//---
std::shared_ptr<model::IFigure> RectangleFromXml(QXmlStreamReader & xml)
{
  auto rect = std::make_shared<model::Rectangle>(model::Rectangle::MakeByVertices(model::Point{0., 0.}, model::Point{0., 0.}));
  while (xml.readNextStartElement())
  {
    FigureFromXml(rect, xml);
    if (xml.tokenType() != QXmlStreamReader::StartElement)
      continue;
    if (xml.name().toUtf8() == serializer::c_topLeftPointName)
      rect->SetTopLeft(PointFromXml(xml));
    else if (xml.name().toUtf8() == serializer::c_bottomRightPointName)
      rect->SetBottomRight(PointFromXml(xml));
    else
      xml.skipCurrentElement();
  }
  return rect;
}

//------------------------------------------------------------------------------
/**
Дессериализует ломаную (BrokenLine) из XML-представления
\param xml входной поток содержащий объект ломаная
*/
//---
std::shared_ptr<model::IFigure> BrokenLineFromXml(QXmlStreamReader & xml)
{
  std::vector<model::Point> vertices;
  auto broken = std::make_shared<model::BrokenLine>(vertices);
  FigureFromXml(broken, xml);
  while (xml.readNextStartElement())
  {
    FigureFromXml(broken, xml);
    if (xml.tokenType() != QXmlStreamReader::StartElement)
      continue;
    if (xml.name().toUtf8() == serializer::c_vertices)
    {
      BrokenVertexFromXml(broken, xml);
    }
    else
      xml.skipCurrentElement();
  }
  return broken;
}

//------------------------------------------------------------------------------
/**
Дессериализует точку (Point) из XML-представления
\param atts атрибуты переданного элемента
*/
//---
model::Point PointFromXml(QXmlStreamReader & xml)
{
  model::Point position;

  while (xml.readNextStartElement())
  {
    if (xml.name().toUtf8() == serializer::c_x)
    {
      position.m_x = xml.readElementText().toDouble();
    }
    else if (xml.name().toUtf8() == serializer::c_y)
    {
      position.m_y = xml.readElementText().toDouble();
    }
    else
    {
      xml.skipCurrentElement();
    }
  }
  return position;
}

//------------------------------------------------------------------------------
/**
Дессериализует цвет (Color) из XML-представления
\param color данные о цвете 
*/
//---
model::Color ColorFromXml(QXmlStreamReader & xml)
{
  model::Color color;

  while (xml.readNextStartElement())
  {
    if (xml.name().toUtf8() == serializer::c_red)
    {
      color.m_red = xml.readElementText().toInt();
    }
    else if (xml.name().toUtf8() == serializer::c_green)
    {
      color.m_green = xml.readElementText().toInt();
    }
    else if (xml.name().toUtf8() == serializer::c_blue)
    {
      color.m_blue = xml.readElementText().toInt();
    }
    else if (xml.name().toUtf8() == serializer::c_alpha)
    {
      color.m_alpha = xml.readElementText().toInt();
    }
    else
    {
      xml.skipCurrentElement();
    }
  }
  return color;
}

//------------------------------------------------------------------------------
/**
Дессериализует IFigure из XML-представления
\param xml входной поток
\figure указатель на фигуру
*/
//---
void FigureFromXml(std::shared_ptr<model::IFigure> figure, QXmlStreamReader & xml)
{
  if (xml.name().toUtf8() == serializer::c_color)
    figure->SetColor(ColorFromXml(xml));
  else if (xml.name().toUtf8() == serializer::c_thickness)
    figure->SetThickness(xml.readElementText().toDouble());
}


//------------------------------------------------------------------------------
/**
Дессериализует std::vector<Point> из XML-представления
\param xml входной поток
\figure указатель на фигуру
*/
//---
void BrokenVertexFromXml(std::shared_ptr<model::BrokenLine> broken, QXmlStreamReader & xml)
{
  while (xml.readNextStartElement())
  {
    if (xml.name().toUtf8() == serializer::c_vertex)
      broken->PushVertex(PointFromXml(xml));
    else
      xml.skipCurrentElement();
  }
}
