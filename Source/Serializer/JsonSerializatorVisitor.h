#pragma once
#include <QJsonArray>
#include <QJsonObject>

#include "../Model/Dot.h"
#include "../Model/IFigureVisitor.h"
#include "../Model/Line.h"
#include "../Model/Rectangle.h"
#include "../Model/BrokenLine.h"

////////////////////////////////////////////////////////////////////////////////
//
///  Реализует интерфейс посетителя (IFigureVisitor)
/**
   Реализован посетитель для сериализации фигур в Json-формат
	 сохраняет результат сериализации в виде json-массива
*/
////////////////////////////////////////////////////////////////////////////////
class JsonSerializerVisitor : public model::IFigureVisitor
{
public:
  /// Конструктор по умолчанию
  JsonSerializerVisitor() = default;
  /// Сериализует объект точку и добавляет ее в массив
  virtual void Visit(const model::Dot & dot) override;
  /// Сериализует объект линию и добавляет ее в массив
  virtual void Visit(const model::Line & line) override;
  /// Сериализует объект прямоугольник и добавляет ее в массив
  virtual void Visit(const model::Rectangle & rect) override;
  /// Сериализует объект ломаную и добавляет ее в массив
  virtual void Visit(const model::BrokenLine & broken) override;

  /// Результат сериализации
  QJsonObject GetResult() const { return m_result; }

private:
  /// сохраняет сериализованные объекты
  QJsonObject m_result;
  /// Сериализует объект точки и добавляет ее в массив
  QJsonObject SerializerPoint(const model::Point & p);
  /// Сериализует цвет фигуры
  QJsonObject SerializerColor(const model::Color & color);
  /// Сериализация фигуры
  void FigureToJson(QJsonObject& obj, const model::IFigure& figure);
};
