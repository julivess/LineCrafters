#pragma once

/**
* Сериализация и десериализация геометрических фигур и примитивов в формате JSON.
* 
* Этот файл содержит реализации функций для преобразования 
* JSON -> объекты геометрических фигур (точка, отрезок, прямоугольник)
* вспомогательные функции для работы с типами фигур
*/


#include <memory>
#include <QJsonArray>
#include <QJsonObject>

#include "../Model/BrokenLine.h"
#include "../Model/Dot.h"
#include "../Model/Line.h"
#include "../Model/Rectangle.h"
#include "Utilities.h"

/// Десериализация объекта точка
std::shared_ptr<model::IFigure> DotFromJson(const QJsonObject & obj);
/// Десериализация объекта линия
std::shared_ptr<model::IFigure> LineFromJson(const QJsonObject & obj);
/// Десериализация объекта прямоугольник
std::shared_ptr<model::IFigure> RectangleFromJson(const QJsonObject & obj);
/// Десериализация объекта ломаная
std::shared_ptr<model::IFigure> BrokenLineFromJson(const QJsonObject & obj);

/// Дессериализация фигуры 
void FigureFromJson(std::shared_ptr<model::IFigure> figure, const QJsonObject& obj);
/// Десериализация объекта точка (Point)
model::Point PointFromJson(const QJsonObject & obj);
/// Десериализация объекта цвета (Color)
model::Color ColorFromJson(const QJsonObject & obj);
