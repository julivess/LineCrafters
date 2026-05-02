#pragma once

#include <map>
#include <optional>
#include <QString>

#include "../Model/IFigure.h"

namespace serializer
{
static const QString c_figure = "Figure";
static const QString c_root = "Figures";
static const QString c_typeDot = "Dot";
static const QString c_typeLine = "Line";
static const QString c_typeRect = "Rectangle";
inline const QString c_typeBroken = "BrokenLine";

static const QString c_typeFigure = "type";
static const QString c_beginPointName = "begin";
static const QString c_endPointName = "end";

static const QString c_red = "red";
static const QString c_green = "green";
static const QString c_blue = "blue";
static const QString c_alpha = "alpha";

static const QString c_topLeftPointName = "top_left";
static const QString c_bottomRightPointName = "bottom_right";
inline const QString c_vertices = "vertices";
inline const QString c_vertex = "vertex";

static const QString c_position = "position";

static const QString c_color = "color";
static const QString c_thickness = "thickness";

static const QString c_x = "x";
static const QString c_y = "y";

/// Получение типа фигуры
std::optional<model::FigureType> StringToType(const QString & str);
/// Получение строки с типом фигуры
std::optional<QString> TypeToString(const model::FigureType& type);
} // namespace serializer
