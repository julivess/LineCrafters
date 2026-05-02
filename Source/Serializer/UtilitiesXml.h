#pragma once

/**
* Сериализация и десериализация геометрических фигур и примитивов в формате XML.
* 
* Этот файл содержит реализации функций для преобразования 
* XML -> объекты геометрических фигур (точка, отрезок, прямоугольник)
* вспомогательные функции для работы с типами фигур
*/

#include <optional>
#include <map>
#include <QXmlStreamReader>
#include <QString>
#include "../Model/Dot.h"
#include "../Model/Line.h"
#include "../Model/Rectangle.h"
#include "../Model/BrokenLine.h"
#include "Utilities.h"

/// Десериализация объекта точка
std::shared_ptr<model::IFigure> DotFromXml(QXmlStreamReader & xml);
/// Десериализация объекта линия
std::shared_ptr<model::IFigure> LineFromXml(QXmlStreamReader & xml);
/// Десериализация объекта прямоугольник
std::shared_ptr<model::IFigure> RectangleFromXml(QXmlStreamReader & xml);
/// Десериализация объекта ломаная
std::shared_ptr<model::IFigure> BrokenLineFromXml(QXmlStreamReader & xml);
/// Дессериализация структуры Point
model::Point PointFromXml(QXmlStreamReader & atts);
/// Дессериализация структуры Color
model::Color ColorFromXml(QXmlStreamReader & xml);
/// Фигура из xml
void FigureFromXml(std::shared_ptr<model::IFigure> figure, QXmlStreamReader & xml);
/// Вспомогательный метод, считывающий вершины ломанной из XML
void BrokenVertexFromXml(std::shared_ptr<model::BrokenLine> broken, QXmlStreamReader & xml);