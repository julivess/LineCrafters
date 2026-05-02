#include "UtilitiesJson.h"
#include "Utilities.h"

//------------------------------------------------------------------------------
/**
Дессериализует точку (Dot) из JSON-представления
\param obj объект json содержащий точку
*/
//---
std::shared_ptr<model::IFigure> DotFromJson(const QJsonObject & obj)
{
  QJsonObject position_point = obj[serializer::c_position].toObject();
  model::Point point = PointFromJson(position_point);
  auto dot = std::make_shared<model::Dot>(point.m_x, point.m_y);
  FigureFromJson(dot, obj);
  return dot;
}

//------------------------------------------------------------------------------
/**
Дессериализует линию (LineSegment) из JSON-представления
\param obj объект json содержащий линию
*/
//---
std::shared_ptr<model::IFigure> LineFromJson(const QJsonObject & obj)
{
  const model::Point begin = PointFromJson(obj[serializer::c_beginPointName].toObject());
  const model::Point end = PointFromJson(obj[serializer::c_endPointName].toObject());

  auto line = std::make_shared<model::Line>(begin, end);
  FigureFromJson(line, obj);
  return line;
}

//------------------------------------------------------------------------------
/**
Дессериализует прямоугольник (Rectangle) из JSON-представления
\param obj объект json содержащий прямоугольник
*/
//---
std::shared_ptr<model::IFigure> RectangleFromJson(const QJsonObject & obj)
{
  const model::Point top_left = PointFromJson(obj[serializer::c_topLeftPointName].toObject());
  const model::Point bottom_right = PointFromJson(obj[serializer::c_bottomRightPointName].toObject());

  auto rect = std::make_shared<model::Rectangle>(model::Rectangle::MakeByVertices(top_left, bottom_right));
  FigureFromJson(rect, obj);
  return rect;
}

//------------------------------------------------------------------------------
/**
Дессериализует ломаную (BrokenLine) из JSON-представления
\param obj объект json содержащий ломаную
*/
//---
std::shared_ptr<model::IFigure> BrokenLineFromJson(const QJsonObject & obj)
{
  QJsonArray vertices = obj[serializer::c_vertices].toArray();

  std::vector<model::Point> brokenLineVertices;

  for (size_t i = 0; i < vertices.size(); ++i)
  {
    QJsonObject jsonPoint = vertices.at(i).toObject();
    model::Point point = PointFromJson(jsonPoint);
    brokenLineVertices.push_back(point);
  }

  auto brokenLine = std::make_shared<model::BrokenLine>(brokenLineVertices);
  FigureFromJson(brokenLine, obj);
  return brokenLine;
}

//------------------------------------------------------------------------------
/**
Дессериализует IFigure из JSON-представления
\param obj объект json содержащий фигуру
\figure указатель на фигуру
*/
//---
void FigureFromJson(std::shared_ptr<model::IFigure> figure, const QJsonObject& obj)
{
  QJsonObject colorObj = obj[serializer::c_color].toObject();
  model::Color color = ColorFromJson(colorObj);
  int thickness = obj[serializer::c_thickness].toInt();
  figure->SetColor(color);
  figure->SetThickness(thickness);
}

//------------------------------------------------------------------------------
/**
Дессериализует точку (Point) из JSON-представления
\param obj объект json содержащий точку
*/
//---
model::Point PointFromJson(const QJsonObject & obj)
{
  model::Point point;
  point.m_x = obj[serializer::c_x].toDouble();
  point.m_y = obj[serializer::c_y].toDouble();

  return point;
}

//------------------------------------------------------------------------------
/**
Дессериализует цвет (Color) из JSON-представления
\param obj объект json содержащий цвет 
*/
//---
model::Color ColorFromJson(const QJsonObject & obj)
{
  model::Color color;
  color.m_red = obj[serializer::c_red].toInt();
  color.m_green = obj[serializer::c_green].toInt();
  color.m_blue = obj[serializer::c_blue].toInt();
  color.m_alpha = obj[serializer::c_alpha].toInt();

  return color;
}
