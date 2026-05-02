#include "JsonSerializatorVisitor.h"

#include "UtilitiesJson.h"

//-----------------------------------------------------------------------------
/**
  Сериализует объект точка и добавляет в m_result
  \param dot объект точка
 */
//---
void JsonSerializerVisitor::Visit(const model::Dot & dot)
{
  QJsonObject obj;
  FigureToJson(obj, dot);
  obj[serializer::c_position] = SerializerPoint(model::Point{dot.GetX(), dot.GetY()});
  m_result = obj;
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект линия и добавляет в m_result
  \param line объект линия
 */
//---
void JsonSerializerVisitor::Visit(const model::Line & line)
{
  QJsonObject obj;
  FigureToJson(obj, line);
  obj[serializer::c_beginPointName] = SerializerPoint(line.GetBeginPoint());
  obj[serializer::c_endPointName] = SerializerPoint(line.GetEndPoint());
  m_result = obj;
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект прямоугольник и добавляет в m_result
  \param rect объект прямоугольника
 */
//---
void JsonSerializerVisitor::Visit(const model::Rectangle & rect)
{
  QJsonObject obj;
  FigureToJson(obj, rect);
  obj[serializer::c_topLeftPointName] = SerializerPoint(rect.GetTopLeft());
  obj[serializer::c_bottomRightPointName] = SerializerPoint(rect.GetBottomRight());
  m_result = obj;
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект ломаная и добавляет в m_result
  \param broken объект ломаной
 */
//---
void JsonSerializerVisitor::Visit(const model::BrokenLine & broken)
{
  QJsonObject obj;
  FigureToJson(obj, broken);
  QJsonArray vertices;
  for (const auto & point : broken.GetVertices())
    vertices.append(SerializerPoint(point));
  obj[serializer::c_vertices] = vertices;
  m_result = obj;
}

//-----------------------------------------------------------------------------
/**
  Сериализует объект точка
  \param dot объект точка
 */
//---
QJsonObject JsonSerializerVisitor::SerializerPoint(const model::Point & p)
{
  QJsonObject point;
  point[serializer::c_x] = p.m_x;
  point[serializer::c_y] = p.m_y;
  return point;
}


//-----------------------------------------------------------------------------
/**
  Сериализует цвет и возвращает json- объект
  \param dot объект точка
 */
//---
QJsonObject JsonSerializerVisitor::SerializerColor(const model::Color & color)
{
  QJsonObject colorObj;
  colorObj[serializer::c_red] = color.m_red;
  colorObj[serializer::c_green] = color.m_green;
  colorObj[serializer::c_blue] = color.m_blue;
  colorObj[serializer::c_alpha] = color.m_alpha;
  return colorObj;
}

//-----------------------------------------------------------------------------
/**
  Сериализует общие свойства фигуры
  \param obj ссылка на Json- объект
 */
//---
void JsonSerializerVisitor::FigureToJson(QJsonObject& obj, const model::IFigure& figure)
{
  if (auto type = serializer::TypeToString(figure.GetType()))
    obj[serializer::c_typeFigure] = type.value();
  obj[serializer::c_color] = SerializerColor(figure.GetColor());
  obj[serializer::c_thickness] = figure.GetThickness();
}
